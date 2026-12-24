"""Random source mutations of one function for tools/permute.py, located with libclang.

Copied from saga-pc's tools/matching/mutate.py (GPL-3.0,
https://github.com/opensagadev/saga-pc); the rules are theirs. Changes for lb1:
the import of rewrite; Function takes `offset` (a byte offset inside the
wanted definition) so that one of several same-named methods can be chosen;
constructors and destructors count as functions.

Every mutation is a `Site`: a set of text edits on the current unit text plus
three labels:

- `kind`: the rule that made it;
- `safe`: the rewrite preserves C semantics (False: "probably equivalent", a
  human must check the result, e.g. float reassociation or a narrowed type);
- `natural`: the result is ordinary source a programmer would write. Unnatural
  mutations (dummy locals, `register`, dead initialisers, extra blocks, Yoda
  comparisons) exist only to measure what the compiler is sensitive to; their
  results are never committed.

The rules aim at the unexplained patterns of docs/compiler/idioms.md: declaration
order and local/parameter copies (register choice, U3), temporaries and
loads (stack slots, U7; known-register reuse, U8), operand order and
association (x87 order, U9), statement order, loop and guard forms (tail
merging, U13-U15), and integer widths/signedness (U17). The rule set of
rewrite.py is included as well.
"""
import collections
import re
import struct
import sys
from pathlib import Path

try:
    import clang.cindex as ci
except ImportError as error:  # Only the permuter needs libclang.
    raise SystemExit("tools/mutate.py needs libclang (python clang bindings): run it inside nix develop") from error

sys.path.insert(0, str(Path(__file__).resolve().parent))
import rewrite  # noqa: E402

K = ci.CursorKind
DEFINITIONS = (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR)
LOOPS = (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT)
INT_TYPES = ["i32", "u32", "i16", "u16", "i8", "u8", "int", "unsigned int", "short", "unsigned short",
             "char", "unsigned char", "signed char", "long", "unsigned long"]
SIGN_FLIP = {"i32": "u32", "u32": "i32", "i16": "u16", "u16": "i16", "i8": "u8", "u8": "i8",
             "int": "unsigned int", "unsigned int": "int", "short": "unsigned short",
             "unsigned short": "short", "char": "unsigned char", "unsigned char": "char",
             "long": "unsigned long", "unsigned long": "long", "signed char": "unsigned char"}
WIDTHS = {"i32": ["i16", "i8"], "u32": ["u16", "u8"], "i16": ["i32", "i8"], "u16": ["u32", "u8"],
          "i8": ["i32", "i16"], "u8": ["u32", "u16"], "int": ["short", "char"],
          "unsigned int": ["unsigned short", "unsigned char"], "short": ["int"],
          "unsigned short": ["unsigned int"], "char": ["int"], "unsigned char": ["unsigned int"]}
FLOATS = rewrite.FLOATS
INTEGERS = {ci.TypeKind.BOOL, ci.TypeKind.CHAR_U, ci.TypeKind.UCHAR, ci.TypeKind.USHORT, ci.TypeKind.UINT,
            ci.TypeKind.ULONG, ci.TypeKind.ULONGLONG, ci.TypeKind.CHAR_S, ci.TypeKind.SCHAR, ci.TypeKind.SHORT,
            ci.TypeKind.INT, ci.TypeKind.LONG, ci.TypeKind.LONGLONG, ci.TypeKind.ENUM}
# rewrite.py rules and their labels (natural, and whether their own `safe` flag is kept).
REWRITE_RULES = {
    "inline_local": True, "invert_if": True, "guard_to_else": True, "else_to_guard": True,
    "mirror_compare": True, "bound_compare": True, "range_compare": True, "merge_assign": True,
    "commute": True, "swap_statements": True, "compound_assign": True, "expand_assign": True,
    "index_deref": True, "ternary_to_if": True, "swap_decls": True, "sink_decl": True,
    "hoist_decl": True, "drop_cast": True, "result_variable": True, "forward_temp": True,
    "signedness": True, "chain_swap": True,
}
# Not natural, but allowed with a `// MATCH-EXCEPTION:` comment (searched by default).
EXCEPTION_KINDS = {"inline_cast"}


class Site:
    """One mutation: non-overlapping (start, end, replacement) edits on the unit text."""

    __slots__ = ("edits", "kind", "note", "safe", "natural")

    def __init__(self, edits, kind, note="", safe=True, natural=True):
        self.edits = tuple(sorted(edits, key=lambda e: (e[0], e[1])))
        self.kind, self.note, self.safe, self.natural = kind, note, safe, natural

    def __repr__(self):
        return f"Site({self.kind} {self.note} safe={self.safe} natural={self.natural})"

    def overlaps(self, other):
        for a, b, _ in self.edits:
            for c, d, _ in other.edits:
                if a < d and c < b or a == c or (a == b and c < a < d) or (c == d and a < c < b):
                    return True
        return False


def apply(text, sites):
    """Apply non-overlapping sites to text (byte offsets in latin-1)."""
    data = text.encode("latin-1")
    edits = sorted((e for s in sites for e in s.edits), key=lambda e: (-e[0], -e[1]))
    joined = []  # insertions at one offset (nested parentheses) are one edit
    for edit in edits:
        if joined and edit[0] == edit[1] == joined[-1][0] == joined[-1][1] and not (edit[2] + joined[-1][2]).strip("()"):
            joined[-1] = (edit[0], edit[1], edit[2] + joined[-1][2])
        else:
            joined.append(edit)
    edits = joined
    for left, right in zip(edits, edits[1:]):
        if right[1] > left[0] or (right[0] == left[0] and right[1] == left[1]):
            raise ValueError("overlapping edits")
    for a, b, replacement in edits:
        data = data[:a] + replacement.encode("latin-1") + data[b:]
    return data.decode("latin-1")


class Parser:
    """A libclang translation unit that is re-parsed in place (precompiled preamble)."""

    def __init__(self, path, args):
        self.path, self.args = str(path), list(args)
        self.index = ci.Index.create()
        self.tu = None

    def parse(self, text):
        unsaved = [(self.path, text)]
        if self.tu is None:
            try:
                self.tu = self.index.parse(self.path, args=self.args, unsaved_files=unsaved,
                                           options=ci.TranslationUnit.PARSE_PRECOMPILED_PREAMBLE)
            except ci.TranslationUnitLoadError:
                # A preamble file can collide with a concurrent parse of the same unit.
                self.tu = self.index.parse(self.path, args=self.args, unsaved_files=unsaved)
        else:
            self.tu.reparse(unsaved_files=unsaved)
        return self.tu


class Function(rewrite.Source):
    """rewrite.Source over an already parsed translation unit, plus parent links."""

    def __init__(self, tu, text, path, function, location=None, offset=None):  # pylint: disable=super-init-not-called
        self.text = text
        self.data = text.encode("latin-1")
        self.tu = tu
        self.name = str(path)
        self.c = self.name.endswith(".c")
        self._operators, self._children, self._walks, self._steps = {}, {}, {}, {}
        self._words = self._unseen = None
        self.function = None
        if location is not None:
            # Mutations never move the function's name: find it without walking the headers.
            cursor = ci.Cursor.from_location(tu, tu.get_location(self.name, location))
            if cursor is not None and cursor.kind in DEFINITIONS and \
                    cursor.spelling == function and cursor.is_definition():
                self.function = cursor
        pending = [] if self.function is not None else list(tu.cursor.get_children())
        while pending:
            cursor = pending.pop()
            if not self.mine(cursor):
                continue
            if cursor.kind in (K.LINKAGE_SPEC, K.NAMESPACE, K.UNEXPOSED_DECL):
                pending.extend(cursor.get_children())
            elif (cursor.kind in DEFINITIONS and cursor.spelling == function
                  and cursor.is_definition()
                  and (offset is None or cursor.extent.start.offset <= offset < cursor.extent.end.offset)):
                self.function = cursor
        if self.function is None:
            raise ValueError(f"{function}: definition not found")
        self.body = next(c for c in self.function.get_children() if c.kind == K.COMPOUND_STMT)
        self.location = (self.function.location.line, self.function.location.column)
        self.returns_void = self.function.result_type.kind == ci.TypeKind.VOID
        self.params = [c for c in self.function.get_children() if c.kind == K.PARM_DECL]
        self.parent = {}
        self._link(self.body)
        self.nodes = self.walk()
        self.refs = {}
        for node in self.nodes:
            if node.kind == K.DECL_REF_EXPR and node.referenced is not None:
                self.refs.setdefault(self.key(node.referenced), []).append(node)
        self.locals = [n for n in self.nodes if n.kind == K.VAR_DECL]
        self.names = {n.spelling for n in self.locals} | {p.spelling for p in self.params}
        self.has_goto = any(n.kind in (K.GOTO_STMT, K.LABEL_STMT) for n in self.nodes)

    def _link(self, cursor):
        for child in self.children(cursor):
            if self.key(child) != self.key(cursor):
                self.parent[self.key(child)] = cursor
            self._link(child)

    def up(self, cursor):
        return self.parent.get(self.key(cursor))

    def uses(self, decl):
        return self.refs.get(self.key(decl), [])

    def fresh(self, base):
        name, n = base, 2
        if self._words is None:
            self._words = set(re.findall(r"\w+", self.text))
        while name in self.names or name in self._words and name != base:
            name = f"{base}{n}"
            n += 1
        if name in self.names:
            name = f"{base}{n}"
        self.names.add(name)
        return name

    def full(self, stmt):
        """Span of a statement including a trailing semicolon."""
        a, b = self.span(stmt)
        tail = self.data[b:b + 40]
        match = re.match(rb"[ \t]*;", tail)
        if match and not self.data[a:b].rstrip().endswith(b";") and not self.data[a:b].rstrip().endswith(b"}"):
            b += match.end()
        return a, b

    def full_src(self, stmt):
        a, b = self.full(stmt)
        return self.data[a:b].decode("latin-1")

    def decl_run(self, compound):
        stmts = self.children(compound)
        run = []
        for s in stmts:
            if s.kind != K.DECL_STMT:
                break
            run.append(s)
        return run, stmts[len(run):]

    def decl_insert_point(self, compound):
        """Offset where a new declaration goes: after the last leading declaration."""
        run, _ = self.decl_run(compound)
        if run:
            return self.full(run[-1])[1]
        return self.span(compound)[0] + 1

    def assigned(self, ref):
        return rewrite._assigned(self, ref)

    def address_taken(self, decl):
        for ref in self.uses(decl):
            a = ref.extent.start.offset
            before = self.data[max(0, a - 3):a].decode("latin-1").rstrip()
            if before.endswith("&") and not before.endswith("&&"):
                return True
        return False

    def top_index(self, node, stmts):
        """Index of the statement in `stmts` that contains `node`, or None."""
        a = node.extent.start.offset
        for i, s in enumerate(stmts):
            sa, sb = self.full(s)
            if sa <= a < sb:
                return i
        return None

    def enclosing(self, node, kinds):
        cursor = self.up(node)
        while cursor is not None:
            if cursor.kind in kinds:
                return cursor
            cursor = self.up(cursor)
        return None

    def type_text(self, cursor):
        spelling = cursor.type.spelling
        if "(" in spelling or "[" in spelling or "<" in spelling:
            return None
        return spelling


def _decl_text(func, decl_stmt):
    return func.full_src(decl_stmt).strip()


# --------------------------------------------------------------------------- rules

def rule_decl_order(func):
    """Move a declaration to another position among its block's leading declarations."""
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        run, _ = func.decl_run(compound)
        if len(run) < 2:
            continue
        names = [[d.spelling for d in s.get_children() if d.kind == K.VAR_DECL] for s in run]
        reads = []
        for s in run:
            reads.append({n.spelling for n in func.walk(s) if n.kind == K.DECL_REF_EXPR})
        texts = [_decl_text(func, s) for s in run]
        a, b = func.full(run[0])[0], func.full(run[-1])[1]
        for i in range(len(run)):
            for j in range(len(run)):
                if i == j:
                    continue
                order = list(range(len(run)))
                order.insert(j, order.pop(i))
                declared, ok = set(), True
                for k in order:
                    if reads[k] & (set(sum(names, [])) - declared - set(names[k])):
                        ok = False
                        break
                    declared |= set(names[k])
                if not ok:
                    continue
                indent = _indent(func, run[0])
                replacement = ("\n" + indent).join(texts[k] for k in order)
                yield Site([(a, b, replacement)], "decl_order", f"{names[i][0]}->{j}")


def _indent(func, node):
    a = node.extent.start.offset
    line_start = func.data.rfind(b"\n", 0, a) + 1
    prefix = func.data[line_start:a].decode("latin-1")
    return prefix if not prefix.strip() else "    "


def rule_split_multi_decl(func):
    """int a, b;  ->  int a; int b;"""
    for stmt in func.nodes:
        if stmt.kind != K.DECL_STMT:
            continue
        decls = [d for d in func.children(stmt) if d.kind == K.VAR_DECL]
        if len(decls) < 2:
            continue
        parts = []
        for d in decls:
            t = func.type_text(d)
            if t is None:
                parts = None
                break
            inits = [c for c in func.children(d) if c.kind not in (K.TYPE_REF,)]
            init = f" = {func.src(inits[-1])}" if inits else ""
            parts.append(f"{_declare(t, d.spelling)}{init};")
        if parts:
            a, b = func.full(stmt)
            yield Site([(a, b, ("\n" + _indent(func, stmt)).join(parts))], "split_multi_decl",
                       decls[0].spelling)


def _declare(type_text, name):
    if type_text.endswith("*"):
        return f"{type_text}{name}"
    return f"{type_text} {name}"


def rule_copy_param(func):
    """Copy a parameter into a local at the top and use the local (U3 lever)."""
    if func.has_goto:
        return
    run, _ = func.decl_run(func.body)
    for p in func.params:
        uses = func.uses(p)
        t = func.type_text(p)
        if not uses or t is None or func.address_taken(p):
            continue
        name = func.fresh(p.spelling + "_local" if len(p.spelling) > 2 else p.spelling + "2")
        edits = [(*func.span(r), name) for r in uses]
        indent = _indent(func, run[0]) if run else "    "
        decl = f"{_declare(t, name)} = {p.spelling};"
        points = [func.span(func.body)[0] + 1] + [func.full(s)[1] for s in run]
        for k, at in enumerate(points):
            yield Site(edits + [(at, at, "\n" + indent + decl)], "copy_param", f"{p.spelling}@{k}")


def _top_partition(func, first, second, stmts):
    """Index i such that all uses of `first` lie in stmts[:i] (or the RHS of stmts[i]) and all
    uses of `second` in stmts[i:], with stmts[i] = `second = E;` fully assigning `second`."""
    f_idx = [func.top_index(r, stmts) for r in func.uses(first)]
    s_idx = [func.top_index(r, stmts) for r in func.uses(second)]
    if not s_idx or None in f_idx or None in s_idx:
        return None
    i = min(s_idx)
    stmt = rewrite.strip(stmts[i])
    if stmt.kind != K.BINARY_OPERATOR or func.operator(stmt) != "=":
        return None
    lhs, rhs = func.children(stmt)
    lhs = rewrite.strip(lhs)
    if lhs.kind != K.DECL_REF_EXPR or func.key(lhs.referenced) != func.key(second):
        return None
    if any(func.key(n.referenced) == func.key(second) for n in func.walk(rhs) if n.kind == K.DECL_REF_EXPR):
        return None
    rhs_span = func.span(rhs)
    for r, k in zip(func.uses(first), f_idx):
        if k > i or (k == i and not rhs_span[0] <= r.extent.start.offset < rhs_span[1]):
            return None
    return i


def _plain_local(func, decl, top_run):
    """A top-level local without initializer, address not taken."""
    stmt = func.up(decl)
    if stmt is None or stmt not in top_run or func.address_taken(decl):
        return False
    if [c for c in func.children(decl) if c.kind != K.TYPE_REF]:
        return False
    return len([d for d in func.children(stmt) if d.kind == K.VAR_DECL]) == 1


def rule_reuse_variable(func):
    """Reuse a dead parameter or local for a later local of the same type (and remove it)."""
    if func.has_goto:
        return
    run, stmts = func.decl_run(func.body)
    candidates = [d for d in func.locals if _plain_local(func, d, run)]
    sources = [p for p in func.params if not func.address_taken(p)] + candidates
    for second in candidates:
        for first in sources:
            if first == second or first.type.get_canonical().spelling != second.type.get_canonical().spelling:
                continue
            if not func.uses(first):
                continue
            i = _top_partition(func, first, second, stmts)
            if i is None:
                continue
            edits = [(*func.span(r), first.spelling) for r in func.uses(second)]
            a, b = func.full(func.up(second))
            edits.append((a, b, ""))
            kind = "reuse_param" if first.kind == K.PARM_DECL else "merge_locals"
            yield Site(edits, kind, f"{second.spelling}->{first.spelling}")


def rule_split_local(func):
    """v = E1; ...v...; v = E2; ...v...  ->  a second local for the later live range."""
    if func.has_goto:
        return
    run, stmts = func.decl_run(func.body)
    for v in func.locals:
        if not _plain_local(func, v, run):
            continue
        t = func.type_text(v)
        if t is None:
            continue
        uses = func.uses(v)
        idx = [func.top_index(r, stmts) for r in uses]
        if None in idx:
            continue
        for i in sorted(set(idx)):
            if i == min(idx):
                continue
            stmt = rewrite.strip(stmts[i])
            if stmt.kind != K.BINARY_OPERATOR or func.operator(stmt) != "=":
                continue
            lhs, rhs = func.children(stmt)
            lhs = rewrite.strip(lhs)
            if lhs.kind != K.DECL_REF_EXPR or func.key(lhs.referenced) != func.key(v):
                continue
            # Uses at statement i other than the LHS would read the old value.
            if any(k == i and r.extent.start.offset != lhs.extent.start.offset for r, k in zip(uses, idx)):
                continue
            name = func.fresh(v.spelling + "2")
            edits = [(*func.span(r), name) for r, k in zip(uses, idx) if k >= i]
            at = func.full(func.up(v))[1]
            edits.append((at, at, "\n" + _indent(func, func.up(v)) + _declare(t, name) + ";"))
            yield Site(edits, "split_local", f"{v.spelling}@{i}")


def _evaluated_once(func, node, stmt):
    """True when `node` is evaluated exactly once, unconditionally, when `stmt` runs."""
    child, cursor = node, func.up(node)
    while cursor is not None and func.key(child) != func.key(stmt):
        if cursor.kind in LOOPS or cursor.kind == K.COMPOUND_STMT:
            return False
        if cursor.kind == K.IF_STMT or cursor.kind == K.SWITCH_STMT:
            if func.key(func.children(cursor)[0]) != func.key(child):
                return False
        if cursor.kind == K.CONDITIONAL_OPERATOR and func.key(func.children(cursor)[0]) != func.key(child):
            return False
        if cursor.kind == K.BINARY_OPERATOR and func.operator(cursor) in ("&&", "||"):
            if func.key(func.children(cursor)[0]) != func.key(child):
                return False
        child, cursor = cursor, func.up(cursor)
    return cursor is not None or func.key(child) == func.key(stmt)


def _statement_of(func, node):
    """(statement, compound) where the statement is a direct child of a compound."""
    child, cursor = node, func.up(node)
    while cursor is not None:
        if cursor.kind == K.COMPOUND_STMT:
            return child, cursor
        child, cursor = cursor, func.up(cursor)
    return None, None


def _rvalue(func, node):
    parent = func.up(node)
    if parent is None:
        return False
    if parent.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
        op = func.operator(parent)
        if op and op.endswith("=") and op not in ("==", "!=", "<=", ">=") and \
                func.key(func.children(parent)[0]) == func.key(node):
            return False
    if parent.kind == K.UNARY_OPERATOR:
        text = func.src(parent)
        if text.startswith(("&", "++", "--")) or text.endswith(("++", "--")):
            return False
    if parent.kind == K.MEMBER_REF_EXPR and not func.src(parent)[len(func.src(node)):].lstrip().startswith("->"):
        return False  # x.f: x itself is an object, not a loaded value
    if parent.kind == K.ARRAY_SUBSCRIPT_EXPR and func.key(func.children(parent)[0]) == func.key(node) \
            and node.type.get_canonical().kind == ci.TypeKind.CONSTANTARRAY:
        return False
    return True


TEMP_KINDS = (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.BINARY_OPERATOR, K.CSTYLE_CAST_EXPR,
              K.DECL_REF_EXPR, K.CALL_EXPR)


def _temp_type(func, node):
    t = node.type
    canon = t.get_canonical()
    if canon.kind in (ci.TypeKind.VOID, ci.TypeKind.RECORD, ci.TypeKind.CONSTANTARRAY,
                      ci.TypeKind.INCOMPLETEARRAY, ci.TypeKind.FUNCTIONPROTO, ci.TypeKind.ELABORATED):
        return None
    spelling = t.spelling
    if "(" in spelling or "[" in spelling or "<" in spelling or not spelling:
        return None
    if spelling.startswith("const ") and canon.kind != ci.TypeKind.POINTER:
        spelling = spelling[6:]
    return spelling


def rule_temp_expr(func):
    """Introduce a temporary for a subexpression: `t = E;` before its statement."""
    for node in func.nodes:
        if node.kind not in TEMP_KINDS:
            continue
        if node.kind == K.DECL_REF_EXPR and (node.referenced is None or node.referenced.kind != K.VAR_DECL
                                             or node.referenced.semantic_parent is None
                                             or node.referenced.semantic_parent.kind != K.TRANSLATION_UNIT):
            continue  # only globals: locals are already temporaries
        if node.kind == K.BINARY_OPERATOR and func.operator(node) not in ("+", "-", "*", "/", "&", "|", "^",
                                                                         "<<", ">>"):
            continue
        t = _temp_type(func, node)
        if t is None or not _rvalue(func, node):
            continue
        stmt, compound = _statement_of(func, node)
        if stmt is None or stmt.kind in (K.DECL_STMT, K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT) or \
                stmt.kind in LOOPS or not _evaluated_once(func, node, stmt):
            continue
        if node.kind == K.CALL_EXPR and stmt.kind == K.CALL_EXPR:
            continue
        calls = [n for n in func.walk(stmt) if n.kind == K.CALL_EXPR]
        inner = func.span(node)
        others = [c for c in calls if not inner[0] <= c.extent.start.offset < inner[1]
                  and not func.span(c)[0] <= inner[0] < func.span(c)[1]]
        safe = rewrite.pure(func, node) and not others or node.kind == K.CALL_EXPR and not others
        name = func.fresh("temp")
        at = func.decl_insert_point(compound)
        indent = _indent(func, stmt)
        decl = f"\n{indent}{_declare(t, name)};"
        a = func.full(stmt)[0]
        edits = [(at, at, decl), (a, a, f"{name} = {func.src(node)};\n{indent}"), (*inner, name)]
        if at == a:
            edits = [(a, a, decl.lstrip("\n") + f"\n{indent}{name} = {func.src(node)};\n{indent}"),
                     (*inner, name)]
        try:
            yield Site(edits, "temp_expr", f"line {node.location.line} {func.src(node)[:30]}", safe)
        except ValueError:
            continue


def rule_hoist_load(func):
    """Load a repeated field/global/subscript once into a local for a run of statements."""
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        _, stmts = func.decl_run(compound)
        groups = {}
        for i, stmt in enumerate(stmts):
            for node in [stmt, *func.walk(stmt)]:
                if node.kind not in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR, K.DECL_REF_EXPR):
                    continue
                if node.kind == K.DECL_REF_EXPR and (node.referenced is None
                                                     or node.referenced.kind != K.VAR_DECL
                                                     or node.referenced.semantic_parent.kind != K.TRANSLATION_UNIT):
                    continue
                if _temp_type(func, node) is None or not _rvalue(func, node) or not rewrite.pure(func, node):
                    continue
                text = re.sub(r"\s+", "", func.src(node))
                groups.setdefault(text, []).append((i, node))
        for text, occurrences in groups.items():
            if len(occurrences) < 2:
                continue
            first = min(i for i, _ in occurrences)
            last = max(i for i, _ in occurrences)
            # The value must not be stored to inside the range.
            stored = calls = False
            for stmt in stmts[first:last + 1]:
                for n in [stmt, *func.walk(stmt)]:
                    if n.kind == K.CALL_EXPR:
                        calls = True
                    if n.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and \
                            (func.operator(n) or "").endswith("=") and func.operator(n) not in ("==", "!=", "<=", ">="):
                        lhs = re.sub(r"\s+", "", func.src(func.children(n)[0]))
                        if lhs == text or text.startswith(lhs):
                            stored = True
                    if n.kind == K.UNARY_OPERATOR and re.sub(r"\s+", "", func.src(n)).strip("+-") == text:
                        stored = True
            if stored or stmts[first].kind in LOOPS and False:
                continue
            node = occurrences[0][1]
            # Nested occurrences (a->b inside a->b->c) would overlap: keep outermost.
            spans = sorted({func.span(n) for _, n in occurrences})
            spans = [s for s in spans if not any(o != s and o[0] <= s[0] and s[1] <= o[1] for o in spans)]
            name = func.fresh("value")
            t = _temp_type(func, node)
            indent = _indent(func, stmts[first])
            at = func.decl_insert_point(compound)
            a = func.full(stmts[first])[0]
            edits = [(*s, name) for s in spans]
            if at == a:
                edits.append((a, a, f"{_declare(t, name)};\n{indent}{name} = {func.src(node)};\n{indent}"))
            else:
                edits += [(at, at, f"\n{indent}{_declare(t, name)};"), (a, a, f"{name} = {func.src(node)};\n{indent}")]
            try:
                yield Site(edits, "hoist_load", f"{text[:30]} x{len(spans)}", not calls)
            except ValueError:
                continue


def rule_reassociate(func):
    """(a op b) op c <-> a op (b op c), and redundant parentheses around products."""
    for node in func.nodes:
        if node.kind != K.BINARY_OPERATOR:
            continue
        op = func.operator(node)
        if op not in ("+", "*", "-"):
            continue
        floating = rewrite.is_float(node)
        left, right = func.children(node)
        sl, sr = rewrite.strip(left), rewrite.strip(right)
        if op in ("+", "*") and sl.kind == K.BINARY_OPERATOR and func.operator(sl) == op:
            a, b = func.children(sl)
            text = f"{func.src(a)} {op} ({func.src(b)} {op} {func.src(right)})"
            yield Site([(*func.span(node), text)], "reassociate", f"line {node.location.line}",
                       safe=not floating)
        if op in ("+", "*") and sr.kind == K.BINARY_OPERATOR and func.operator(sr) == op and \
                right.kind == K.PAREN_EXPR:
            b, c = func.children(sr)
            text = f"{func.src(left)} {op} {func.src(b)} {op} {func.src(c)}"
            yield Site([(*func.span(node), text)], "reassociate", f"line {node.location.line}",
                       safe=not floating)
        if floating and op in ("+", "-"):
            for child in (left, right):
                if child.kind == K.BINARY_OPERATOR and func.operator(child) in ("*", "/"):
                    yield Site([(*func.span(child), f"({func.src(child)})")], "parenthesize",
                               f"line {node.location.line}")
                if child.kind == K.PAREN_EXPR:
                    inner = rewrite.strip(child)
                    if inner.kind == K.BINARY_OPERATOR and func.operator(inner) in ("*", "/"):
                        yield Site([(*func.span(child), func.src(inner))], "unparenthesize",
                                   f"line {node.location.line}")


def rule_incdec(func):
    """i++ / ++i / i += 1 / i = i + 1 as statements or loop increments."""
    for node in func.nodes:
        parent = func.up(node)
        if parent is None or parent.kind not in (K.COMPOUND_STMT, K.FOR_STMT):
            continue
        if parent.kind == K.FOR_STMT and func.children(parent)[-1] == node:
            continue
        text = func.src(node).strip()
        match = (re.fullmatch(r"(\+\+|--)\s*([\w.\->\[\]]+)", text) or
                 re.fullmatch(r"([\w.\->\[\]]+)\s*(\+\+|--)", text))
        compound = re.fullmatch(r"([\w.\->\[\]]+)\s*([+-])=\s*1", text)
        explicit = re.fullmatch(r"([\w.\->\[\]]+)\s*=\s*([\w.\->\[\]]+)\s*([+-])\s*1", text)
        if match:
            groups = match.groups()
            target, op = (groups[1], groups[0]) if groups[0] in ("++", "--") else groups
            sign = op[0]
        elif compound:
            target, sign = compound.groups()
        elif explicit and explicit.group(1) == explicit.group(2):
            target, sign = explicit.group(1), explicit.group(3)
        else:
            continue
        forms = [f"{target}{sign}{sign}", f"{sign}{sign}{target}", f"{target} {sign}= 1",
                 f"{target} = {target} {sign} 1"]
        for form in forms:
            if form != text:
                yield Site([(*func.span(node), form)], "incdec", f"line {node.location.line}")


def _for_parts(func, node):
    """(init, cond, inc, body) texts of a for statement, or None."""
    text = func.src(node)
    match = re.match(r"for\s*\(", text)
    if not match:
        return None
    depth, parts, start = 0, [], match.end()
    i = start
    while i < len(text):
        ch = text[i]
        if ch == "(":
            depth += 1
        elif ch == ")":
            if depth == 0:
                parts.append(text[start:i])
                break
            depth -= 1
        elif ch == ";" and depth == 0:
            parts.append(text[start:i])
            start = i + 1
        i += 1
    if len(parts) != 3:
        return None
    body = func.children(node)[-1]
    return [p.strip() for p in parts] + [body]


def _has_continue(func, body):
    """A `continue` that belongs to this loop (not to a nested loop)."""
    for n in func.walk(body):
        if n.kind == K.CONTINUE_STMT:
            loop = func.enclosing(n, LOOPS)
            if loop is not None and func.key(func.up(body) or body) == func.key(loop):
                return True
    return False


def _body_inner(func, body):
    text = func.full_src(body).strip()
    if body.kind == K.COMPOUND_STMT:
        return text[1:-1].strip()
    return text


def rule_loop_form(func):
    """for <-> while, while -> if + do-while (loop rotation by hand)."""
    for node in func.nodes:
        if node.kind == K.FOR_STMT:
            parts = _for_parts(func, node)
            if parts is None:
                continue
            init, cond, inc, body = parts
            if not cond or _has_continue(func, body) or re.match(r"(int|i32|u32|unsigned)\b", init):
                continue
            inner = _body_inner(func, body)
            pre = f"{init};\n" if init else ""
            step = f"\n{inc};" if inc else ""
            a, b = func.full(node)
            yield Site([(a, b, f"{pre}while ({cond}) {{\n{inner}{step}\n}}")], "for_to_while",
                       f"line {node.location.line}")
            yield Site([(a, b, f"{pre}if ({cond}) {{\ndo {{\n{inner}{step}\n}} while ({cond});\n}}")],
                       "for_to_do", f"line {node.location.line}")
        elif node.kind == K.WHILE_STMT:
            cond, body = func.children(node)[0], func.children(node)[-1]
            inner = _body_inner(func, body)
            a, b = func.full(node)
            c = func.src(cond)
            yield Site([(a, b, f"if ({c}) {{\ndo {{\n{inner}\n}} while ({c});\n}}")], "while_to_do",
                       f"line {node.location.line}")
            yield Site([(a, b, f"for (; {c};) {{\n{inner}\n}}")], "while_to_for",
                       f"line {node.location.line}", natural=False)


def rule_guard_tail(func):
    """Void function tails: `if (c) { B }` <-> `if (!c) return; B`."""
    if not func.returns_void:
        return
    stmts = func.children(func.body)
    if not stmts:
        return
    last = stmts[-1]
    if last.kind == K.IF_STMT and len(func.children(last)) == 2:
        cond, then = func.children(last)
        inner = _body_inner(func, then)
        a, b = func.full(last)
        yield Site([(a, b, f"if ({rewrite.negate(func, cond)})\nreturn;\n{inner}")], "wrap_to_guard",
                   f"line {last.location.line}")
    for i, stmt in enumerate(stmts[:-1]):
        if stmt.kind != K.IF_STMT or len(func.children(stmt)) != 2:
            continue
        cond, then = func.children(stmt)
        if not (then.kind == K.RETURN_STMT or then.kind == K.COMPOUND_STMT and
                [c.kind for c in func.children(then)] == [K.RETURN_STMT]):
            continue
        if func.children(rewrite.strip(then) if then.kind == K.RETURN_STMT else func.children(then)[0]):
            continue
        rest_a = func.full(stmts[i + 1])[0]
        rest_b = func.full(stmts[-1])[1]
        rest = func.data[rest_a:rest_b].decode("latin-1")
        if any(s.kind == K.DECL_STMT for s in stmts[i + 1:]) and func.c is False:
            pass
        a = func.full(stmt)[0]
        yield Site([(a, rest_b, f"if ({rewrite.negate(func, cond)}) {{\n{rest}\n}}")], "guard_to_wrap",
                   f"line {stmt.location.line}")


def rule_ternary(func):
    """return c ? a : b <-> if (c) return a; return b;  and  if/else assignment -> ternary."""
    for node in func.nodes:
        if node.kind == K.RETURN_STMT and func.children(node):
            value = rewrite.strip(func.children(node)[0])
            if value.kind == K.CONDITIONAL_OPERATOR:
                c, x, y = func.children(value)
                a, b = func.full(node)
                yield Site([(a, b, f"if ({func.src(c)})\nreturn {func.src(x)};\nreturn {func.src(y)};")],
                           "ternary_return_to_if", f"line {node.location.line}")
        if node.kind == K.IF_STMT and len(func.children(node)) == 3:
            c, then, other = func.children(node)
            pair = []
            for branch in (then, other):
                stmt = branch
                if branch.kind == K.COMPOUND_STMT:
                    inner = func.children(branch)
                    if len(inner) != 1:
                        break
                    stmt = inner[0]
                expr = rewrite.strip(stmt)
                if stmt.kind == K.RETURN_STMT and func.children(stmt):
                    pair.append(("return", None, func.src(func.children(stmt)[0])))
                elif expr.kind == K.BINARY_OPERATOR and func.operator(expr) == "=":
                    lhs, rhs = func.children(expr)
                    pair.append(("assign", re.sub(r"\s+", "", func.src(lhs)), func.src(rhs), func.src(lhs)))
                else:
                    break
            if len(pair) != 2 or pair[0][:2] != pair[1][:2]:
                continue
            a, b = func.full(node)
            if pair[0][0] == "return":
                text = f"return {func.src(c)} ? {pair[0][2]} : {pair[1][2]};"
            else:
                lhs = pair[0][3]
                text = f"{lhs} = {func.src(c)} ? {pair[0][2]} : {pair[1][2]};"
            yield Site([(a, b, text)], "if_to_ternary", f"line {node.location.line}")


def rule_element_pointer(func):
    """Inside a loop body: `T *e = &a[i];` and e->f for repeated a[i].f (I36 / pointer walk)."""
    for loop in func.nodes:
        if loop.kind not in LOOPS:
            continue
        body = func.children(loop)[-1] if loop.kind != K.DO_STMT else func.children(loop)[0]
        if body.kind != K.COMPOUND_STMT:
            continue
        groups = {}
        for node in func.walk(body):
            if node.kind != K.ARRAY_SUBSCRIPT_EXPR:
                continue
            base, index = func.children(node)
            if not rewrite.pure(func, node):
                continue
            canon = node.type.get_canonical()
            if canon.kind != ci.TypeKind.RECORD:
                continue
            groups.setdefault(re.sub(r"\s+", "", func.src(node)), []).append(node)
        for text, nodes in groups.items():
            node = nodes[0]
            names = {n.spelling for n in [node, *func.walk(node)] if n.kind == K.DECL_REF_EXPR}
            changed = any(func.assigned(n) for n in func.walk(body) if n.kind == K.DECL_REF_EXPR
                          and n.spelling in names)
            t = node.type.spelling
            if "(" in t or "[" in t:
                continue
            name = func.fresh("entry")
            edits = []
            for n in nodes:
                a, b = func.span(n)
                after = func.data[b:b + 2]
                if after[:1] == b".":
                    edits.append((a, b + 1, name + "->"))
                else:
                    edits.append((a, b, f"(*{name})"))
            at = func.decl_insert_point(body)
            edits.append((at, at, f"\n{_indent(func, func.children(body)[0])}{t} *{name} = &{func.src(node)};"))
            try:
                yield Site(edits, "element_pointer", text[:30], not changed)
            except ValueError:
                continue


def rule_inline_pointer(func):
    """T *e = &X; e->f  ->  X.f (undo a local object pointer)."""
    for decl in func.locals:
        inits = [c for c in func.children(decl) if c.kind != K.TYPE_REF]
        if not inits:
            continue
        init = rewrite.strip(inits[-1])
        text = func.src(init)
        if init.kind != K.UNARY_OPERATOR or not text.startswith("&") or not rewrite.pure(func, init):
            continue
        target = text[1:].strip()
        uses = func.uses(decl)
        if not uses or any(func.assigned(r) for r in uses):
            continue
        edits = []
        for r in uses:
            a, b = func.span(r)
            after = func.data[b:b + 2]
            before = func.data[a - 1:a]
            if after == b"->":
                edits.append((a, b + 2, f"{rewrite.paren(target)}."))
            elif before == b"*":
                edits.append((a - 1, b, rewrite.paren(target)))
            else:
                edits.append((a, b, f"(&{rewrite.paren(target)})"))
        stmt = func.up(decl)
        if len([d for d in func.children(stmt) if d.kind == K.VAR_DECL]) != 1:
            continue
        edits.append((*func.full(stmt), ""))
        try:
            yield Site(edits, "inline_pointer", decl.spelling, False)
        except ValueError:
            continue


def rule_inline_cast(func):
    """T *v = (T *)param; v->f  ->  ((T *)param)->f (cast at each use, I45). VC8 allocates
    registers differently for the copy; a repeated cast is a MATCH-EXCEPTION form."""
    params = {p.spelling for p in func.params}
    for decl in func.locals:
        inits = [c for c in func.children(decl) if c.kind != K.TYPE_REF]
        if not inits:
            continue
        init = inits[-1]
        while init.kind == K.UNEXPOSED_EXPR and func.children(init):
            init = func.children(init)[0]
        if init.kind != K.CSTYLE_CAST_EXPR:
            continue
        refs = [n for n in func.walk(init) if n.kind == K.DECL_REF_EXPR]
        if len(refs) != 1 or refs[0].spelling not in params:
            continue
        param = refs[0].spelling
        uses = func.uses(decl)
        if not uses or any(func.assigned(r) for r in uses) or func.address_taken(decl):
            continue
        stmt = func.up(decl)
        if stmt is None or len([d for d in func.children(stmt) if d.kind == K.VAR_DECL]) != 1:
            continue
        cast = f"({func.src(init)})"
        edits = [(*func.span(r), cast) for r in uses] + [(*func.full(stmt), "")]
        param_assigned = any(n.spelling == param and func.assigned(n) for n in func.nodes
                             if n.kind == K.DECL_REF_EXPR)
        try:
            yield Site(edits, "inline_cast", decl.spelling, not param_assigned, False)
        except ValueError:
            continue


def _int_type_token(func, stmt):
    """(start, end, spelling) of the integer type at the start of a declaration statement."""
    text = func.src(stmt)
    for t in sorted(INT_TYPES, key=len, reverse=True):
        if re.match(rf"{re.escape(t)}\b", text):
            a = func.span(stmt)[0]
            return a, a + len(t), t
    return None


def rule_int_type(func):
    """Change a local's integer type: signedness (same size) or width."""
    for stmt in func.nodes:
        if stmt.kind != K.DECL_STMT:
            continue
        token = _int_type_token(func, stmt)
        if token is None:
            continue
        a, b, t = token
        decls = [d for d in func.children(stmt) if d.kind == K.VAR_DECL]
        if any("*" in d.type.spelling or "[" in d.type.spelling for d in decls):
            continue
        for new in [SIGN_FLIP.get(t)] + WIDTHS.get(t, []):
            if new:
                yield Site([(a, b, new)], "int_type", f"{decls[0].spelling if decls else ''} {t}->{new}",
                           safe=False)


NARROW = {ci.TypeKind.UCHAR: ("i8", 0xff), ci.TypeKind.CHAR_U: ("i8", 0xff), ci.TypeKind.SCHAR: ("u8", 0xff),
          ci.TypeKind.CHAR_S: ("u8", 0xff), ci.TypeKind.USHORT: ("i16", 0xffff), ci.TypeKind.SHORT: ("u16", 0xffff)}
LITERAL = re.compile(r"(-?)\s*(0x[0-9a-fA-F]+|\d+)[uU]?")


def rule_signs(func):
    """A byte or word compared with all ones: `u8 == 0xff` <-> `i8 == -1`, in every use at once.
    The compare has the same bytes, but -1 is then the constant of the function's other -1s and can
    share their register (0x0063a750)."""
    fields = {}
    for node in func.nodes:
        if node.kind != K.BINARY_OPERATOR or func.operator(node) not in ("==", "!=", "="):
            continue
        value, constant = func.children(node)
        if func.operator(node) != "=" and LITERAL.fullmatch(func.src(value).strip()):
            value, constant = constant, value
        literal = LITERAL.fullmatch(func.src(constant).strip())
        value = rewrite.strip(value)
        narrow = NARROW.get(value.type.get_canonical().kind)
        if not literal or not narrow:
            continue
        referenced = value.referenced if value.kind in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR) else None
        if referenced is not None and referenced.is_bitfield():
            continue
        key = func.key(referenced) if referenced is not None else func.src(value)
        new, mask = narrow
        number = int(literal[2], 0) * (-1 if literal[1] else 1) & mask
        written = str(number - mask - 1 if new[0] == "i" and number > mask >> 1 else number)
        if new[0] == "u" and number == mask:
            written = hex(number)
        fields.setdefault(key, []).append((func.operator(node), value, constant, new, written, number == mask))
    for uses in fields.values():
        if not any(use[5] for use in uses):
            continue
        compares, stores = [], []
        for operator, value, constant, new, written, _ in uses:
            text = func.src(value)
            if operator == "=":
                stores += [(*func.span(value), f"*({new} *)&{rewrite.paren(text)}"), (*func.span(constant), written)]
            else:
                compares += [(*func.span(value), f"({new}){rewrite.paren(text)}"), (*func.span(constant), written)]
        name = func.src(uses[0][1])
        for edits in filter(None, ([*compares, *stores], compares if stores else None)):
            yield Site(edits, "signs", f"{name} as {uses[0][3]}", safe=False)


def rule_struct_copy(func):
    """a = b; for a struct  <->  member-by-member copies."""
    for node in func.nodes:
        if node.kind != K.BINARY_OPERATOR or func.operator(node) != "=":
            continue
        parent = func.up(node)
        if parent is None or parent.kind != K.COMPOUND_STMT:
            continue
        lhs, rhs = func.children(node)
        canon = lhs.type.get_canonical()
        if canon.kind != ci.TypeKind.RECORD:
            continue
        fields = list(canon.get_fields())
        if not fields or any(f.type.get_canonical().kind in (ci.TypeKind.CONSTANTARRAY, ci.TypeKind.RECORD)
                             or f.is_bitfield() for f in fields):
            continue
        if not rewrite.pure(func, lhs) or not rewrite.pure(func, rhs):
            continue
        l, r = rewrite.paren(func.src(lhs)), rewrite.paren(func.src(rhs))
        indent = _indent(func, node)
        text = ("\n" + indent).join(f"{l}.{f.spelling} = {r}.{f.spelling};" for f in fields)
        a, b = func.full(node)
        yield Site([(a, b, text)], "struct_to_members", f"line {node.location.line}")
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(compound)
        i = 0
        while i < len(stmts):
            expr = rewrite.strip(stmts[i])
            parsed = _member_copy(func, expr)
            if parsed is None:
                i += 1
                continue
            lbase, rbase, record = parsed[0], parsed[1], parsed[3]
            fields = [f.spelling for f in record.get_fields()]
            j, seen = i, []
            while j < len(stmts):
                p = _member_copy(func, rewrite.strip(stmts[j]))
                if p is None or p[0] != lbase or p[1] != rbase:
                    break
                seen.append(p[2])
                j += 1
            if sorted(seen) == sorted(fields) and len(seen) == len(fields):
                a, b = func.full(stmts[i])[0], func.full(stmts[j - 1])[1]
                yield Site([(a, b, f"{lbase} = {rbase};")], "members_to_struct", lbase)
            i = max(j, i + 1)


def _member_copy(func, expr):
    if expr.kind != K.BINARY_OPERATOR or func.operator(expr) != "=":
        return None
    lhs, rhs = [rewrite.strip(c) for c in func.children(expr)]
    if lhs.kind != K.MEMBER_REF_EXPR or rhs.kind != K.MEMBER_REF_EXPR or lhs.spelling != rhs.spelling:
        return None
    lt, rt = func.src(lhs), func.src(rhs)
    lb, rb = lt[:lt.rfind(".")], rt[:rt.rfind(".")]
    if not lb or not rb or lt[len(lb):] != "." + lhs.spelling or rt[len(rb):] != "." + rhs.spelling:
        return None
    base = func.children(lhs)
    if not base:
        return None
    record = base[0].type.get_canonical()
    if record.kind != ci.TypeKind.RECORD:
        return None
    return lb.strip(), rb.strip(), lhs.spelling, record


def rule_decl_init(func):
    """T x = E;  <->  T x; ... x = E; as the first statement after the declarations."""
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        run, stmts = func.decl_run(compound)
        if not run:
            continue
        first_stmt = stmts[0] if stmts else None
        insert = func.full(run[-1])[1]
        for stmt in run:
            decls = [d for d in func.children(stmt) if d.kind == K.VAR_DECL]
            if len(decls) != 1:
                continue
            d = decls[0]
            inits = [c for c in func.children(d) if c.kind != K.TYPE_REF]
            t = func.type_text(d)
            if not inits or t is None or inits[-1].kind == K.INIT_LIST_EXPR:
                continue
            a, b = func.full(stmt)
            indent = _indent(func, stmt)
            safe = rewrite.pure(func, inits[-1])
            yield Site([(a, b, f"{_declare(t, d.spelling)};"),
                        (insert, insert, f"\n{indent}{d.spelling} = {func.src(inits[-1])};")],
                       "split_init", d.spelling, safe)
        if first_stmt is None:
            continue
        expr = rewrite.strip(first_stmt)
        if expr.kind != K.BINARY_OPERATOR or func.operator(expr) != "=":
            continue
        lhs, rhs = func.children(expr)
        lhs = rewrite.strip(lhs)
        if lhs.kind != K.DECL_REF_EXPR:
            continue
        target = lhs.referenced
        for k, stmt in enumerate(run):
            decls = [d for d in func.children(stmt) if d.kind == K.VAR_DECL]
            if len(decls) != 1 or func.key(decls[0]) != func.key(target):
                continue
            if [c for c in func.children(target) if c.kind != K.TYPE_REF]:
                break
            later = {d.spelling for s in run[k:] for d in func.children(s) if d.kind == K.VAR_DECL}
            if any(n.kind == K.DECL_REF_EXPR and n.spelling in later for n in [rhs, *func.walk(rhs)]):
                break
            t = func.type_text(target)
            if t is None:
                break
            safe = rewrite.pure(func, rhs) and all(
                not [c for c in func.children(d) if c.kind != K.TYPE_REF]
                for s in run[k + 1:] for d in func.children(s) if d.kind == K.VAR_DECL)
            yield Site([(*func.full(stmt), f"{_declare(t, target.spelling)} = {func.src(rhs)};"),
                        (*func.full(first_stmt), "")], "join_init", target.spelling, safe)


# Unnatural probes: never committed; they show what VC8's allocator reacts to.

def rule_unnatural(func):
    run, stmts = func.decl_run(func.body)
    points = [func.span(func.body)[0] + 1] + [func.full(s)[1] for s in run]
    for k, at in enumerate(points):
        yield Site([(at, at, f"\n    int unused{k};")], "dummy_local", f"@{k}", True, False)
    for d in func.locals:
        stmt = func.up(d)
        if stmt is None or stmt.kind != K.DECL_STMT:
            continue
        a = func.span(stmt)[0]
        yield Site([(a, a, "register ")], "register_local", d.spelling, True, False)
        if not [c for c in func.children(d) if c.kind != K.TYPE_REF] and \
                d.type.get_canonical().kind not in (ci.TypeKind.RECORD, ci.TypeKind.CONSTANTARRAY):
            e = d.extent.end.offset
            yield Site([(e, e, " = 0")], "dead_init", d.spelling, True, False)
    for s in stmts:
        if s.kind in (K.DECL_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
            continue
        a, b = func.full(s)
        yield Site([(a, a, "{ "), (b, b, " }")], "extra_block", f"line {s.location.line}", True, False)


def rule_rewrite(func):
    """The rules of tools/matching/rewrite.py, relabelled."""
    for rule in rewrite.RULES:
        try:
            for candidate in rule(func):
                source, edits = candidate._edit
                kind = candidate.kind
                natural = REWRITE_RULES.get(kind, True)
                if kind == "mirror_compare":
                    # A constant moved to the left is a Yoda comparison.
                    left = func.data[edits[0][0]:edits[0][1]].decode("latin-1")
                    if re.match(r"\s*(-?\d|0x|NULL|'|\")", edits[0][2]):
                        kind, natural = "yoda_compare", False
                yield Site(list(edits), kind, candidate.note, candidate.safe, natural)
        except (ValueError, StopIteration, AttributeError, IndexError, KeyError):
            continue


def _assignment(func, stmt):
    """(lhs, rhs) sources of a plain `lhs = rhs;` statement on scalars, or None."""
    expr = rewrite.strip(stmt)
    if expr.kind != K.BINARY_OPERATOR or func.operator(expr) != "=" or _temp_type(func, func.children(expr)[0]) is None:
        return None
    return func.children(expr)


def _runs(func):
    """The statements after the declarations of every block."""
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        yield compound, func.decl_run(compound)[1]


def _same(text):
    return re.sub(r"\s+", "", text)


def rule_stored_value(func):
    """`p->f = e; use(p->f);` against a local holding e, and `p->f = v; use(v);` against reading p->f back.

    lb1's own rule: both shift the numbers x87 operand order depends on (0x0071f370, 0x0064b1f0)."""
    for compound, stmts in _runs(func):
        for stmt, after in zip(stmts, stmts[1:]):
            pair = _assignment(func, stmt)
            if pair is None:
                continue
            lhs, rhs = pair
            target, value = _same(func.src(lhs)), _same(func.src(rhs))
            line = f"line {stmt.location.line}"
            for node in [after, *func.walk(after)]:
                if _same(func.src(node)) == value and _rvalue(func, node) and node.kind in TEMP_KINDS:
                    yield Site([(*func.span(node), func.src(lhs))], "read_back", line, False)
            if rewrite.strip(lhs).kind == K.DECL_REF_EXPR and rewrite.strip(lhs).referenced.semantic_parent.kind != K.TRANSLATION_UNIT:
                continue
            reads = []
            for later in stmts[stmts.index(stmt) + 1:]:
                reads += [n for n in [later, *func.walk(later)]
                          if n.kind in (K.MEMBER_REF_EXPR, K.DECL_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR)
                          and _same(func.src(n)) == target and _rvalue(func, n)]
            if not reads:
                continue
            name, at = func.fresh("value"), func.decl_insert_point(compound)
            func.names.discard(name)
            a, b = func.full(stmt)
            decl = f"\n{_declare(_temp_type(func, lhs), name)};\n"
            for count in {1, len(reads)}:
                edits = [(a, b, f"{name} = {func.src(rhs)};\n{func.src(lhs)} = {name};")]
                edits = [(a, b, decl + edits[0][2])] if at == a else [(at, at, decl), *edits]
                yield Site(edits + [(*func.span(n), name) for n in reads[:count]], "keep_value", f"{line} x{count}", False)


def rule_two_steps(func):
    """`x = a + b;` against `x = a; x += b;`, for any lvalue and for `T x = a + b;`."""
    blocks = [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]
    for stmt in (s for block in blocks for s in func.children(block) if s.kind == K.DECL_STMT):
        decls = func.children(stmt)
        inits = [c for c in func.children(decls[0]) if c.kind != K.TYPE_REF] if len(decls) == 1 else []
        rhs = rewrite.strip(inits[-1]) if inits else None
        t = func.type_text(decls[0]) if rhs is not None and decls[0].kind == K.VAR_DECL else None
        if t is None or t.startswith("const ") or decls[0].storage_class == ci.StorageClass.STATIC or \
                rhs.kind != K.BINARY_OPERATOR or func.operator(rhs) not in ("+", "-", "*"):
            continue
        name, (left, right) = decls[0].spelling, func.children(rhs)
        yield Site([(*func.full(stmt), f"{_declare(t, name)} = {func.src(left)};\n{name} {func.operator(rhs)}= {func.src(right)};")],
                   "two_steps", f"line {stmt.location.line}", False)
    for _, stmts in _runs(func):
        for i, stmt in enumerate(stmts):
            pair = _assignment(func, stmt)
            if pair is None:
                continue
            lhs, rhs = func.src(pair[0]), rewrite.strip(pair[1])
            if rhs.kind == K.BINARY_OPERATOR and func.operator(rhs) in ("+", "-", "*", "/", "&", "|"):
                op, (left, right) = func.operator(rhs), func.children(rhs)
                if _same(func.src(left)) != _same(lhs):
                    yield Site([(*func.full(stmt), f"{lhs} = {func.src(left)};\n{lhs} {op}= {func.src(right)};")],
                               "two_steps", f"line {stmt.location.line}", False)
            if i + 1 < len(stmts) and rewrite.strip(stmts[i + 1]).kind == K.COMPOUND_ASSIGNMENT_OPERATOR:
                step = rewrite.strip(stmts[i + 1])
                left, right = func.children(step)
                op = func.src(step)[len(func.src(left)):].lstrip()[:1]
                if _same(func.src(left)) == _same(lhs) and op in "+-*/&|":
                    yield Site([(func.full(stmt)[0], func.full(stmts[i + 1])[1],
                                 f"{lhs} = ({func.src(pair[1])}) {op} ({func.src(right)});")],
                               "one_step", f"line {stmt.location.line}", False)


def rule_override(func):
    """`x = c ? a : b;` or if/else -> `x = b; if (c) x = a;`, and both ways round."""
    for _, stmts in _runs(func):
        for stmt in stmts:
            pair = _assignment(func, stmt)
            if pair is not None and rewrite.strip(pair[1]).kind == K.CONDITIONAL_OPERATOR:
                cond, yes, no = [func.src(c) for c in func.children(rewrite.strip(pair[1]))]
                x = func.src(pair[0])
            elif stmt.kind == K.IF_STMT and len(func.children(stmt)) == 3:
                test, *arms = func.children(stmt)
                arms = [func.children(a)[0] if a.kind == K.COMPOUND_STMT and len(func.children(a)) == 1 else a for a in arms]
                pairs = [_assignment(func, a) for a in arms]
                if None in pairs or _same(func.src(pairs[0][0])) != _same(func.src(pairs[1][0])):
                    continue
                cond, yes, no, x = func.src(test), func.src(pairs[0][1]), func.src(pairs[1][1]), func.src(pairs[0][0])
            else:
                continue
            for first, second, c in ((no, yes, cond), (yes, no, f"!({cond})")):
                if _same(first) == _same(x):
                    yield Site([(*func.full(stmt), f"if ({c}) {{\n{x} = {second};\n}}")], "override", f"line {stmt.location.line}", False)
                else:
                    yield Site([(*func.full(stmt), f"{x} = {first};\nif ({c}) {{\n{x} = {second};\n}}")],
                               "override", f"line {stmt.location.line}", False)


def rule_switch(func):
    """An if / else-if chain comparing one value with constants <-> a switch (if the bodies hold no break)."""
    for node in func.nodes:
        if node.kind != K.IF_STMT or (func.up(node) is not None and func.up(node).kind == K.IF_STMT):
            continue
        arms, tail, subject = [], node, None
        while tail is not None and tail.kind == K.IF_STMT:
            test, body, *rest = func.children(tail)
            test = rewrite.strip(test)
            if test.kind != K.BINARY_OPERATOR or func.operator(test) != "==":
                break
            left, right = [func.src(c) for c in func.children(test)]
            if subject not in (None, left) or not re.fullmatch(r"-?\w+|'.'", right.strip()):
                break
            subject = left
            arms.append((right, _body_inner(func, body)))
            tail = rest[0] if rest else None
        else:
            if any(n.kind in (K.BREAK_STMT, K.CONTINUE_STMT) for n in func.walk(node)):
                continue
            text = "".join(f"case {value}: {{\n{body}\nbreak;\n}}\n" for value, body in arms)
            if tail is not None:
                text += f"default: {{\n{_body_inner(func, tail)}\n}}\n"
            yield Site([(*func.full(node), f"switch ({subject}) {{\n{text}}}")], "to_switch", f"line {node.location.line}", False)


def rule_nest_test(func):
    """`if (a && b) S` <-> `if (a) { if (b) S }`, without an else."""
    for node in func.nodes:
        if node.kind != K.IF_STMT or len(func.children(node)) != 2:
            continue
        test, body = func.children(node)
        test = rewrite.strip(test)
        if test.kind == K.BINARY_OPERATOR and func.operator(test) == "&&":
            left, right = [func.src(c) for c in func.children(test)]
            yield Site([(*func.full(node), f"if ({left}) {{\nif ({right}) {{\n{_body_inner(func, body)}\n}}\n}}")],
                       "nest_test", f"line {node.location.line}")
        inner = func.children(body)[0] if body.kind == K.COMPOUND_STMT and len(func.children(body)) == 1 else body
        if inner.kind == K.IF_STMT and len(func.children(inner)) == 2:
            second, last = func.children(inner)
            yield Site([(*func.full(node), f"if (({func.src(test)}) && ({func.src(second)})) {{\n{_body_inner(func, last)}\n}}")],
                       "join_test", f"line {node.location.line}")


def rule_guard_loop(func):
    """`for (i = 0; i < n; ...)` <-> the same inside `if (n > 0)`: the original loads n before
    the loop when it was tested first (0x45e190, 0x4641d0, 0x46eee0, 0x473510)."""
    for node in func.nodes:
        if node.kind == K.FOR_STMT:
            m = re.match(r"for\s*\(\s*(?:\w+\s+)?(\w+)\s*=\s*0\s*;\s*\1\s*<\s*([^;&|]+);", func.src(node))
            if m:
                yield Site([(*func.full(node), f"if ({m[2].strip()} > 0) {{\n{func.full_src(node)}\n}}")],
                           "guard_loop", f"line {node.location.line}")
        elif node.kind == K.IF_STMT and len(func.children(node)) == 2:
            test, body = func.children(node)
            inner = func.children(body) if body.kind == K.COMPOUND_STMT else [body]
            if len(inner) == 1 and inner[0].kind == K.FOR_STMT and re.fullmatch(r"\S+ > 0", func.src(test)):
                yield Site([(*func.full(node), func.full_src(inner[0]))], "unguard_loop", f"line {node.location.line}")


def rule_move_statement(func):
    """Move an expression statement up or down past two to four others."""
    for _, stmts in _runs(func):
        for i, stmt in enumerate(stmts):
            if stmt.kind in LOOPS or stmt.kind in (K.IF_STMT, K.SWITCH_STMT, K.RETURN_STMT, K.LABEL_STMT, K.CASE_STMT,
                                                   K.DEFAULT_STMT, K.BREAK_STMT, K.CONTINUE_STMT, K.GOTO_STMT, K.DECL_STMT):
                continue
            a, b = func.full(stmt)
            for by in (-4, -3, -2, 2, 3, 4):
                if not 0 <= i + by < len(stmts) or stmts[i + by].kind in (K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT, K.RETURN_STMT):
                    continue
                at = func.full(stmts[i + by])[by > 0]
                yield Site([(a, b, ""), (at, at, f"\n{func.full_src(stmt)}\n")], "move_statement",
                           f"line {stmt.location.line} by {by}", False)


def rule_float_type(func):
    """f32 <-> f64 for a local."""
    for stmt in func.nodes:
        match = re.match(r"(?:const\s+)?(f32|f64|float|double)\b(?!\s*\*)", func.src(stmt)) if stmt.kind == K.DECL_STMT else None
        if match and "[" not in func.src(stmt).split("=")[0]:
            a = func.span(stmt)[0]
            new = {"f32": "f64", "f64": "f32", "float": "double", "double": "float"}[match[1]]
            yield Site([(a + match.start(1), a + match.end(1), new)], "float_type", f"line {stmt.location.line}", False)


def rule_copy_tail(func):
    """`if (c) { A } S` -> `if (c) { A S } else { S }`: the same statement at the end of both arms.

    c2 merges the two copies again but counts both in its register priorities."""
    jumps = (K.RETURN_STMT, K.CONTINUE_STMT, K.BREAK_STMT, K.GOTO_STMT)
    for _, stmts in _runs(func):
        for stmt, tail in zip(stmts, stmts[1:]):
            if stmt.kind != K.IF_STMT or tail.kind in (K.DECL_STMT, K.LABEL_STMT, K.CASE_STMT, K.DEFAULT_STMT):
                continue
            copy = func.full_src(tail)
            if len(copy) > 300:
                continue
            arms = []
            for arm in [*func.children(stmt)[1:], None][:2]:
                inner = func.children(arm) if arm is not None and arm.kind == K.COMPOUND_STMT else [arm] if arm else []
                if inner and inner[-1].kind in jumps:
                    arms.append(func.full_src(arm))
                elif arm is None:
                    arms.append(f"{{\n{copy}\n}}")
                else:
                    arms.append(f"{{\n{func.full_src(arm)}\n{copy}\n}}")
            cond = func.src(func.children(stmt)[0])
            yield Site([(func.full(stmt)[0], func.full(tail)[1], f"if ({cond}) {arms[0]} else {arms[1]}")],
                       "copy_tail", f"line {stmt.location.line}")


def rule_reload(func):
    """`t = p->f; ... if (t)` -> `if (p->f)`: one later read of a local spelled as the load it came from."""
    if func.has_goto:
        return
    for _, stmts in _runs(func):
        for i, stmt in enumerate(stmts):
            pair = _assignment(func, stmt)
            if pair is None:
                continue
            target = rewrite.strip(pair[0])
            if target.kind == K.DECL_REF_EXPR:
                yield from _reload(func, target.referenced, pair[1], stmts[i + 1:i + 4])
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(compound)
        for i, stmt in enumerate(stmts):
            if stmt.kind != K.DECL_STMT:
                continue
            for decl in func.children(stmt):
                parts = func.children(decl) if decl.kind == K.VAR_DECL else []
                if parts and "=" in func.src(stmt):
                    yield from _reload(func, decl, parts[-1], stmts[i + 1:i + 4])


def _reload(func, decl, value, later_stmts):
    """Sites for the reads of `decl` in `later_stmts` that still see what `value` would load."""
    load = rewrite.strip(value)
    nodes = [load, *func.walk(load)]
    if not _is_local(decl) or _bare_type(decl) != _bare_type(load) or not rewrite.pure(func, value) \
            or not any(n.kind in (K.MEMBER_REF_EXPR, K.ARRAY_SUBSCRIPT_EXPR)
                       or n.kind == K.UNARY_OPERATOR and func.src(n).startswith("*") for n in nodes):
        return
    inputs = {func.key(n.referenced): n.spelling for n in nodes
              if n.kind == K.DECL_REF_EXPR and n.referenced is not None}
    if func.key(decl) in inputs:
        return  # p = p->next: the same text now loads something else
    start = func.span(value)[1]
    for later in later_stmts:
        if later.kind in (K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
            return  # reachable without passing the load
        for node in [later, *func.walk(later)]:
            if node.kind == K.DECL_REF_EXPR and node.referenced is not None \
                    and func.key(node.referenced) == func.key(decl) and _rvalue(func, node) \
                    and not _bound_to_reference(func, node) \
                    and _still_loads(func, decl, inputs, start, node, later):
                yield Site([(*func.span(node), f"({func.src(value)})")], "reload", f"line {node.location.line}", False)


def _is_local(decl):
    """An automatic variable or a parameter, held by value."""
    return decl.kind in (K.VAR_DECL, K.PARM_DECL) and decl.storage_class != ci.StorageClass.STATIC \
        and decl.semantic_parent.kind != K.TRANSLATION_UNIT \
        and decl.type.get_canonical().kind not in (ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.RECORD)


def _bare_type(cursor):
    return re.sub(r"\s*\b(?:const|volatile)\b\s*", "", cursor.type.get_canonical().spelling)


def _bound_to_reference(func, node):
    """Is this read an argument for a reference parameter (the callee gets the object itself)?"""
    child, call = node, func.up(node)
    while call is not None and call.kind.is_expression():
        if call.kind == K.CALL_EXPR:
            callee = call.referenced.type if call.referenced is not None else None
            if callee is not None and callee.get_canonical().kind == ci.TypeKind.POINTER:
                callee = callee.get_canonical().get_pointee()
            for i, argument in enumerate(call.get_arguments()):
                if func.key(argument) == func.key(child):
                    types = list(callee.argument_types()) if callee is not None \
                        and callee.kind == ci.TypeKind.FUNCTIONPROTO else []
                    return i < len(types) and types[i].get_canonical().kind == ci.TypeKind.LVALUEREFERENCE
        child, call = call, func.up(call)
    return False


def _still_loads(func, decl, inputs, start, use, later):
    """Can nothing that runs between the load (ending at `start`) and `use`, inside the statement
    `later`, change `decl`, a variable the load reads, or the memory it reads?"""
    loop, ancestors, child = None, set(), use
    while func.key(child) != func.key(later):
        child = func.up(child)
        ancestors.add(func.key(child))
        if child.kind in LOOPS:
            loop = child
    if use.kind.is_expression():
        expression = use
        while func.up(expression) is not None and func.up(expression).kind.is_expression():
            expression = func.up(expression)
    end = func.span(loop if loop is not None else expression)[1]
    if func.hides([(start, end, "")]):
        return False
    if loop is not None:  # the next pass runs everything in the loop, whatever encloses the use
        ancestors = {k for k in ancestors if not func.span(loop)[0] <= k[2] < end}
        ancestors.discard(func.key(loop))
    for node in func.nodes:
        if not start <= func.span(node)[0] < end or func.key(node) in ancestors:
            continue  # an assignment or call around the use happens after it has read
        if node.kind == K.VAR_DECL and node.spelling in {decl.spelling, *inputs.values()}:
            return False  # shadows a name the load uses
        target = _written(func, node)
        if target is None:
            continue
        if target is MEMORY or func.key(target) == func.key(decl) or func.key(target) in inputs \
                or func.address_taken(target):
            return False
    return True


MEMORY = object()  # a store or call that may reach any memory


def _written(func, node):
    """What running `node` itself may change: None, a local variable, or MEMORY."""
    if node.kind in (K.CALL_EXPR, K.CXX_NEW_EXPR, K.CXX_DELETE_EXPR, K.ASM_STMT, K.MS_ASM_STMT):
        return MEMORY
    address = False
    if node.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
        op = func.operator(node)
        if op is None:  # spelled inside a macro: it may be an assignment
            return MEMORY
        if node.kind == K.BINARY_OPERATOR and op != "=":
            return None
    elif node.kind == K.UNARY_OPERATOR:
        text = func.src(node)
        address = text.startswith("&")
        if not (address or text.startswith(("++", "--")) or text.endswith(("++", "--"))):
            return None if text.startswith(("!", "-", "~", "*", "+")) else MEMORY
    else:
        return None
    operand = rewrite.strip(func.children(node)[0])
    if operand.kind == K.DECL_REF_EXPR and operand.referenced is not None and _is_local(operand.referenced):
        return operand.referenced
    return None if address else MEMORY  # an address alone writes nothing


def rule_entries(func):
    """Other spellings of the same test or copy, which make another number of expression entries.

    c2 orders the operands of an operation by the entry numbers of the expressions in them
    (brain/vc8/x87.md), so code that computes the same thing on an earlier line can still swap them."""
    conditions = []
    for node in func.nodes:
        if node.kind in (K.IF_STMT, K.WHILE_STMT, K.CONDITIONAL_OPERATOR):
            conditions.append(func.children(node)[0])
        elif node.kind == K.DO_STMT:
            conditions.append(func.children(node)[-1])
        elif node.kind == K.UNARY_OPERATOR and func.src(node).startswith("!"):
            conditions.extend(func.children(node))
        elif node.kind == K.BINARY_OPERATOR and func.operator(node) in ("&&", "||"):
            conditions.extend(func.children(node))
    for cond in conditions:
        node = rewrite.strip(cond)
        a, b = func.span(cond)
        for text in _truth_spellings(func, node):
            yield Site([(a, b, text)], "entries", f"line {cond.location.line}")
    yield from _partial_copies(func)


def _truth_spellings(func, node):
    """Other ways to write `node` where only whether it is zero matters."""
    scalar = node.type.get_canonical()
    pointer = scalar.kind == ci.TypeKind.POINTER
    zero = "NULL" if pointer else "0"
    if node.kind == K.UNARY_OPERATOR and func.src(node).startswith("!"):
        inner = rewrite.strip(func.children(node)[0])
        kind = inner.type.get_canonical().kind
        if kind == ci.TypeKind.POINTER or kind in INTEGERS:
            yield f"{rewrite.paren(func.src(inner))} == {'NULL' if kind == ci.TypeKind.POINTER else '0'}"
            bit = _bit_test(func, inner)
            if bit:
                yield f"!({bit})"
        return
    if node.kind == K.BINARY_OPERATOR and func.operator(node) in ("==", "!="):
        left, right = func.children(node)
        inner = rewrite.strip(left)
        if func.src(right).strip() not in ("0", "NULL") or rewrite.is_float(inner):
            return
        negated = "!" if func.operator(node) == "==" else ""
        for text in (func.src(inner), _bit_test(func, inner)):
            if text:
                yield f"!({text})" if negated else text
        return
    if node.kind == K.BINARY_OPERATOR and func.operator(node) in ("&&", "||", "<", "<=", ">", ">="):
        return
    if pointer or scalar.kind in INTEGERS:
        yield f"{rewrite.paren(func.src(node))} != {zero}"
        bit = _bit_test(func, node)
        if bit:
            yield bit


def _bit_test(func, node):
    """`x & 0x20` <-> `(x >> 5) & 1`, or None."""
    if node.kind != K.BINARY_OPERATOR or func.operator(node) != "&":
        return None
    left, right = func.children(node)
    mask, value = func.src(right).strip(), rewrite.strip(left)
    if not re.fullmatch(r"0x[0-9a-fA-F]+|\d+", mask):
        return None
    bits = int(mask, 0)
    if bits == 1 and value.kind == K.BINARY_OPERATOR and func.operator(value) == ">>":
        value, count = func.children(value)
        count = func.src(count).strip()
        if not count.isdigit():
            return None
        return f"{rewrite.paren(func.src(value))} & {1 << int(count):#x}"
    if bits < 2 or bits & (bits - 1):
        return None
    return f"({rewrite.paren(func.src(value))} >> {bits.bit_length() - 1}) & 1"


def _partial_copies(func):
    """`T a; a.y = b.y;` <-> `a = b;` or a copy of every member, while `a` still holds nothing."""
    for compound in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(compound)
        # by the text: clang gives a struct declared without one an implicit constructor call
        declared = [d for s in stmts if s.kind == K.DECL_STMT for d in func.children(s)
                    if d.kind == K.VAR_DECL and not re.search(r"[=({]", func.src(d))]
        for decl in declared:
            uses = func.uses(decl)
            if not uses:
                continue
            first = min(uses, key=lambda n: n.extent.start.offset)
            i = func.top_index(first, stmts)
            parsed = None if i is None else _member_copy(func, rewrite.strip(stmts[i]))
            if parsed is None or parsed[0] != decl.spelling:
                continue
            target, source, _, record = parsed
            fields = list(record.get_fields())
            if any(f.type.get_canonical().kind in (ci.TypeKind.RECORD, ci.TypeKind.CONSTANTARRAY) for f in fields):
                continue
            j = i + 1
            while j < len(stmts) and (p := _member_copy(func, rewrite.strip(stmts[j]))) and p[:2] == (target, source):
                j += 1
            if j - i == len(fields):
                continue  # the whole struct: members_to_struct
            a, b = func.full(stmts[i])[0], func.full(stmts[j - 1])[1]
            indent = _indent(func, stmts[i])
            yield Site([(a, b, f"{target} = {source};")], "entries", f"{target} = {source}")
            members = ("\n" + indent).join(f"{target}.{f.spelling} = {source}.{f.spelling};" for f in fields)
            yield Site([(a, b, members)], "entries", f"{target} members")


def rule_own_counter(func):
    """`i32 i; ... for (i = 0; ...)` -> `for (i32 i = 0; ...)` in every loop, a counter each."""
    if func.c:
        return
    loops = [n for n in func.nodes if n.kind == K.FOR_STMT]
    for stmt in (n for n in func.nodes if n.kind == K.DECL_STMT):
        decls = func.children(stmt)
        if len(decls) != 1 or decls[0].kind != K.VAR_DECL or decls[0].storage_class == ci.StorageClass.STATIC \
                or any(c.kind != K.TYPE_REF for c in func.children(decls[0])):
            continue
        name, type_text = decls[0].spelling, func.type_text(decls[0])
        inits, spans = [], []
        for loop in loops:
            init = func.children(loop)[0]
            if init.kind == K.BINARY_OPERATOR and func.operator(init) == "=" \
                    and func.src(func.children(init)[0]) == name:
                inits.append(init)
                spans.append(func.span(loop))
        if len(inits) < 2 or any(not any(a <= func.span(use)[0] < b for a, b in spans) for use in func.uses(decls[0])):
            continue
        edits = [(*func.full(stmt), "")]
        edits += [(*func.span(init), f"{_declare(type_text, name)} = {func.src(func.children(init)[1])}") for init in inits]
        yield Site(edits, "own_counter", name)


def _bare(func, node):
    while node.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        node = func.children(node)[0]
    return node


def flag(func, node):
    """(f, bits) of `f & N` or `(f & N) != 0`, f free of calls; else None."""
    node = _bare(func, node)
    if node.kind == K.BINARY_OPERATOR and func.operator(node) == "!=" and func.src(func.children(node)[1]) == "0":
        node = _bare(func, func.children(node)[0])
    if node.kind != K.BINARY_OPERATOR or func.operator(node) != "&":
        return None
    value, mask = func.children(node)
    literal = re.fullmatch(r"(0[xX][0-9a-fA-F]+|[1-9]\d*)[uU]?", func.src(mask))
    if not literal or any(n.kind == K.CALL_EXPR for n in func.walk(value)):
        return None
    return func.src(value), int(literal[1], 0)


def truth_only(func, node):
    """Does only the truth of `node` count where it stands?"""
    up = func.up(node)
    while up is not None and up.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
        node, up = up, func.up(up)
    if up is None:
        return False
    if up.kind in (K.IF_STMT, K.WHILE_STMT):
        return func.key(func.children(up)[0]) == func.key(node)
    if up.kind == K.BINARY_OPERATOR:
        op = func.operator(up)
        return op in ("&&", "||") or op == "!=" and func.src(func.children(up)[1]) == "0"
    return up.kind == K.UNARY_OPERATOR and func.src(up).startswith("!")


def rule_flag_tests(func):
    """`(f & 1) || (f & 2)` <-> `f & 3` where only the truth of it counts."""
    for node in func.nodes:
        if node.kind != K.BINARY_OPERATOR:
            continue
        op = func.operator(node)
        if op == "||":
            a, b = (flag(func, c) for c in func.children(node))
            if a and b and a[0] == b[0]:
                yield Site([(*func.span(node), f"(({a[0]} & {a[1] | b[1]:#x}) != 0)")], "flag_tests", "join")
        elif op == "&" and (found := flag(func, node)) and truth_only(func, node):
            value, bits = found
            low = bits & -bits
            if bits != low:
                yield Site([(*func.span(node), f"(({value} & {low:#x}) || ({value} & {bits - low:#x}))")],
                           "flag_tests", "split")


def rule_join_tail(func):
    """The last k statements every arm of an `if` chain or a `switch` ends in, written once after it.

    VC8 copies them into the arms again itself, and the copy that was written out counts twice in its
    register priorities (0x0061e550). `copy_tail` is the other direction."""
    jumps = (K.RETURN_STMT, K.CONTINUE_STMT, K.BREAK_STMT, K.GOTO_STMT)

    def inner(arm):
        return func.children(arm) if arm.kind == K.COMPOUND_STMT else [arm]

    def text(stmt):
        return _same(func.full_src(stmt))

    def common(arms):
        k = 0
        while all(len(a) > k for a in arms) and len({text(a[-k - 1]) for a in arms}) == 1 \
                and arms[0][-k - 1].kind not in (K.DECL_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
            k += 1
        return k

    def cut(stmts, k):
        """Edit that drops the last k of `stmts`."""
        return func.full(stmts[-k])[0], func.full(stmts[-1])[1], ""

    for node in func.nodes:
        up = func.up(node)
        braced = up is not None and up.kind == K.COMPOUND_STMT
        line = f"line {node.location.line}"
        if node.kind == K.IF_STMT and not (up is not None and up.kind == K.IF_STMT):
            arms, last = [], node
            while last is not None and last.kind == K.IF_STMT:
                parts = func.children(last)
                arms.append(inner(parts[1]))
                last = parts[2] if len(parts) > 2 else None
            if last is not None:
                arms.append(inner(last))
                for k in range(common(arms), 0, -1):
                    if all(len(a) == k for a in arms):  # the condition would guard nothing
                        continue
                    tail = "\n".join(func.full_src(s) for s in arms[0][-k:])
                    edits = [cut(a, k) for a in arms]
                    end = func.full(node)[1]
                    edits.append((end, end, f"\n{tail}" + ("" if braced else "\n}")))
                    if not braced:
                        start = func.span(node)[0]
                        edits.append((start, start, "{\n"))
                    yield Site(edits, "join_tail", f"{line}, {k} from each arm")
            elif braced:
                # `if (c) { A S; return; } S; return;`: the arm runs into what follows
                siblings = func.children(up)
                at = next(i for i, s in enumerate(siblings) if func.key(s) == func.key(node))
                after, arm = siblings[at + 1:], arms[0]
                if len(arms) == 1 and arm and arm[-1].kind in jumps:
                    for k in range(min(len(arm), len(after)), 0, -1):
                        if [text(s) for s in arm[-k:]] == [text(s) for s in after[:k]]:
                            yield Site([cut(arm, k)], "join_tail", f"{line}, {k} into what follows")
                            break
        elif node.kind == K.SWITCH_STMT and braced:
            body = func.children(node)[-1]
            if body.kind != K.COMPOUND_STMT:
                continue
            arms, run, labelled = [], [], False
            for stmt in func.children(body):
                label = stmt
                while label.kind in (K.CASE_STMT, K.DEFAULT_STMT):
                    labelled |= label.kind == K.DEFAULT_STMT
                    label = func.children(label)[-1]
                    if label.kind not in (K.CASE_STMT, K.DEFAULT_STMT):
                        run.append(label)
                if stmt.kind not in (K.CASE_STMT, K.DEFAULT_STMT):
                    run.append(stmt)
                if run and run[-1].kind in (K.BREAK_STMT, K.RETURN_STMT, K.CONTINUE_STMT, K.GOTO_STMT):
                    arms.append(run)
                    run = []
                elif run and run[-1].kind == K.COMPOUND_STMT and (block := func.children(run[-1])) \
                        and block[-1].kind in jumps:
                    arms.append(run[:-1] + block)
                    run = []
            if run:  # the last arm falls out
                arms.append(run + [None])
            broke = [a[:-1] for a in arms if a[-1] is None or a[-1].kind == K.BREAK_STMT]
            # a `break` anywhere else would leave without the statements
            breaks = sum(n.kind == K.BREAK_STMT for n in func.walk(body))
            if not labelled or len(broke) < 2 or breaks != sum(a[-1] is not None and a[-1].kind == K.BREAK_STMT for a in arms):
                continue
            for k in range(common(broke), 0, -1):
                tail = "\n".join(func.full_src(s) for s in broke[0][-k:])
                end = func.full(node)[1]
                yield Site([cut(a, k) for a in broke] + [(end, end, f"\n{tail}")], "join_tail",
                           f"{line}, {k} from each case")


def rule_parens(func):
    """A pair of parentheses around a float product, sum, cast or negation, added or taken away.

    Each pair in the source is one entry more (0x00716bc0 matches by parentheses alone), and it computes
    the same. The note is the shape and the statement's line: `+product at 12`."""
    floats = (ci.TypeKind.FLOAT, ci.TypeKind.DOUBLE)
    wrappers = (K.PAREN_EXPR, K.UNEXPOSED_EXPR)

    def shape(node):
        if node.kind == K.BINARY_OPERATOR:
            return {"*": "product", "/": "product", "+": "sum", "-": "sum"}.get(func.operator(node))
        if node.kind == K.CSTYLE_CAST_EXPR:
            return "cast"
        if node.kind == K.UNARY_OPERATOR and func.src(node).startswith("-"):
            return "neg"
        return None

    def context(node):
        """The first ancestor that is no parenthesis, and whether `node` hangs under its first child."""
        up = func.up(node)
        while up is not None and up.kind in wrappers:
            node, up = up, func.up(up)
        if up is None:
            return None, False
        return up, func.key(func.children(up)[0]) == func.key(node)

    def whole(up, first):
        """Is what hangs there the whole right-hand side, initializer or returned value?"""
        return up.kind in (K.VAR_DECL, K.RETURN_STMT) or not first \
            and up.kind in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR) and func.operator(up).endswith("=") \
            and func.operator(up) not in ("==", "!=", "<=", ">=")

    def statement(node):
        """The line where the statement around `node` begins."""
        while (up := func.up(node)) is not None and (up.kind.is_expression() or up.kind == K.VAR_DECL):
            node = up
        return node.extent.start.line

    for node in func.nodes:
        if node.type.get_canonical().kind not in floats:
            continue
        if node.kind == K.PAREN_EXPR:
            inner = _bare(func, node)
            kind = shape(inner)
            up, first = context(node)
            if kind is None or up is None:
                continue
            outer = shape(up)
            # without the pair the expression must still parse as before
            if not (whole(up, first) or kind in ("cast", "neg") or up.kind == K.CALL_EXPR
                    or kind == "product" and (outer == "sum" or outer == "product" and first)
                    or kind == "sum" and outer == "sum" and first):
                continue
            a, b = func.span(node)
            yield Site([(a, a + 1, ""), (b - 1, b, "")], "parens", f"-{kind} at {statement(node)}")
            continue
        kind = shape(node)
        if kind is None or func.up(node) is None or func.up(node).kind == K.PAREN_EXPR:
            continue
        up, first = context(node)
        if up is None:
            continue
        if whole(up, first):
            kind = "rhs"
        elif shape(up) == kind:
            kind = "sub" + kind
        a, b = func.span(node)
        yield Site([(a, a, "("), (b, b, ")")], "parens", f"+{kind} at {statement(node)}")


def rule_early_return(func):
    """A tail written twice: an arm of an `if` leaves early with its own copy of the closing statements.

    `if (c) { A } M; T` <-> `if (!c) { M; T; return; } A; M; T`, or with the copy in the `if` arm, and
    the merged form of each. VC8 merges the copies after it has handed out registers, so the deleted
    one has used its turns in the EAX, ECX, EDX rotation: every scratch register after it is one or two
    steps on (0x0073a5e0, `c2trace.py registers --scratch`)."""
    loops = (K.FOR_STMT, K.WHILE_STMT, K.DO_STMT)
    fixed = (K.DECL_STMT, K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT)

    def inner(arm):
        return func.children(arm) if arm.kind == K.COMPOUND_STMT else [arm]

    def span_src(stmts):
        return func.data[func.full(stmts[0])[0]:func.full(stmts[-1])[1]].decode("latin-1") if stmts else ""

    def lines(*parts):
        return "\n".join(p for p in parts if p)

    for block in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(block)
        if len(stmts) < 2:
            continue
        up = func.up(block)
        if stmts[-1].kind == K.RETURN_STMT:
            jump = ""
        elif block == func.body and func.returns_void:
            jump = "return;"
        elif up is not None and up.kind in loops:
            jump = "continue;"
        else:
            continue
        for at, stmt in enumerate(stmts[:-1]):
            if stmt.kind != K.IF_STMT:
                continue
            cond, then, *other = func.children(stmt)
            after = stmts[at + 1:]
            arm = inner(then)
            a, b = func.full(stmt)[0], func.full(stmts[-1])[1]
            line = f"line {stmt.location.line}"
            yes, no = func.src(cond), rewrite.negate(func, cond)
            then_src = func.full_src(then)
            else_src = func.full_src(other[0]) if other else ""
            if arm and arm[-1].kind in (K.RETURN_STMT, K.CONTINUE_STMT):
                # merge: the arm's copy of the tail goes
                own = arm if jump == "" else arm[:-1]
                if jump and (arm[-1].kind != (K.CONTINUE_STMT if jump == "continue;" else K.RETURN_STMT)
                             or func.children(arm[-1])):
                    continue
                for k in range(min(len(own), len(after)), 0, -1):
                    if [_same(func.full_src(s)) for s in own[-k:]] != [_same(func.full_src(s)) for s in after[-k:]]:
                        continue
                    kept, mid, tail = own[:-k], after[:-k], after[-k:]
                    rest = lines(else_src, span_src(mid))
                    if kept:
                        said = f"if ({yes}) {{\n{span_src(kept)}\n}}" + (f" else {{\n{rest}\n}}" if rest else "")
                    else:
                        said = f"if ({no}) {{\n{rest}\n}}" if rest else ""
                    yield Site([(a, b, lines(said, span_src(tail)))], "early_return", f"{line}, {k} merged")
                    break
                continue
            for k in range(1, min(3, len(after)) + 1):
                mid, tail = after[:-k], after[-k:]
                if any(s.kind in fixed for s in tail):
                    break
                early = lines(span_src(mid), span_src(tail), jump)
                rest = lines(span_src(mid), span_src(tail))
                if other:
                    # the arms keep their own middle: only the tail is written twice
                    forms = [("else leaves", no, lines(else_src, early), lines(then_src, rest)),
                             ("if leaves", yes, lines(then_src, early), lines(else_src, rest))]
                else:
                    forms = [("else leaves", no, early, lines(then_src, rest)),
                             ("if leaves", yes, lines(then_src, early), rest)]
                for what, test, leaving, staying in forms:
                    yield Site([(a, b, f"if ({test}) {{\n{leaving}\n}}\n{staying}")], "early_return",
                               f"{line}, {what}, {k} twice")


# --- habits (tools/permute.py --each habits only: edits that have closed functions, FINDINGS.md) ---

JUMPS = (K.RETURN_STMT, K.CONTINUE_STMT, K.BREAK_STMT, K.GOTO_STMT)


def _jumps(func, arm):
    inner = func.children(arm) if arm.kind == K.COMPOUND_STMT else [arm]
    return bool(inner) and inner[-1].kind in JUMPS


def rule_else_chain(func):
    """`if (a) {A} if (b) {B}` <-> `if (a) {A} else if (b) {B}`. Safe when the arms of the first leave."""
    for compound, stmts in _runs(func):
        for first, second in zip(stmts, stmts[1:]):
            if first.kind != K.IF_STMT or second.kind != K.IF_STMT:
                continue
            arms, last = [], first
            while True:
                parts = func.children(last)
                arms.append(parts[1])
                if len(parts) != 3 or parts[2].kind != K.IF_STMT:
                    break
                last = parts[2]
            if len(parts) == 2:
                at = func.span(second)[0]
                yield Site([(at, at, "else ")], "else_chain", f"else before line {second.location.line}",
                           all(_jumps(func, a) for a in arms))
        for stmt in stmts:
            head, arms = stmt, []
            while head.kind == K.IF_STMT:
                parts = func.children(head)
                if len(parts) != 3 or parts[2].kind != K.IF_STMT:
                    break
                arms.append(parts[1])
                yield Site([(func.full(parts[1])[1], func.span(parts[2])[0], "\n")], "else_chain",
                           f"separate if at line {parts[2].location.line}", all(_jumps(func, a) for a in arms))
                head = parts[2]


def rule_drop_return(func):
    """No `return 0;` at the end of the function or of an arm: the value is then whatever eax holds."""
    for block in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(block)
        if not stmts or stmts[-1].kind != K.RETURN_STMT:
            continue
        up = func.up(block)
        value = func.children(stmts[-1])
        if value and func.src(value[0]) in ("0", "NULL", "false") and \
                (func.key(block) == func.key(func.body) or up is not None and up.kind == K.IF_STMT):
            yield Site([(*func.full(stmts[-1]), "")], "drop_return", f"line {stmts[-1].location.line}", False)


def rule_bool_flag(func):
    """A flag that only ever holds 0 or 1: `i32` <-> `bool`."""
    values = ("0", "1", "true", "false")
    for stmt in (n for n in func.nodes if n.kind == K.DECL_STMT):
        decls = func.children(stmt)
        if len(decls) != 1 or decls[0].kind != K.VAR_DECL:
            continue
        text, decl = func.src(stmt), decls[0]
        old = re.match(r"(i32|int|bool)\b(?!\s*[*&])", text)
        if not old or "[" in decl.type.spelling or func.address_taken(decl):
            continue
        inits = [c for c in func.children(decl) if c.kind != K.TYPE_REF]
        stored = [func.src(c) for c in inits]
        ok = True
        for use in func.uses(decl):
            up = func.up(use)
            if up.kind == K.BINARY_OPERATOR and func.operator(up) == "=" \
                    and func.key(func.children(up)[0]) == func.key(use):
                stored.append(func.src(func.children(up)[1]))
            elif up.kind in (K.COMPOUND_ASSIGNMENT_OPERATOR, K.UNARY_OPERATOR) and func.src(up).lstrip()[:1] != "!":
                ok = False
        if ok and stored and all(v in values for v in stored):
            at = func.span(stmt)[0]
            new = "i32" if old[1] == "bool" else "bool"
            yield Site([(at, at + len(old[1]), new)], "bool_flag", f"{decl.spelling} {old[1]}->{new}")


def rule_shared_counter(func):
    """`for (i32 i = ..)` .. `for (i32 j = ..)` -> one `i32 i;` that both loops count with."""
    if func.c:
        return
    loops = []
    for loop in (n for n in func.nodes if n.kind == K.FOR_STMT):
        parts = func.children(loop)
        decls = func.children(parts[0]) if parts and parts[0].kind == K.DECL_STMT else []
        if len(decls) != 1 or decls[0].kind != K.VAR_DECL:
            continue
        inits = [c for c in func.children(decls[0]) if c.kind != K.TYPE_REF]
        type_text = func.type_text(decls[0])
        if inits and type_text:
            loops.append((loop, parts[0], decls[0], inits[-1], type_text))
    taken = {d.spelling for s in func.decl_run(func.body)[0] for d in func.children(s)} | \
        {p.spelling for p in func.params}
    for i, first in enumerate(loops):
        name, type_text = first[2].spelling, first[4]
        for second in loops[i + 1:]:
            other = second[2].spelling
            if second[4] != type_text or func.span(second[0])[0] < func.span(first[0])[1]:
                continue
            if name != other and any(n.kind == K.VAR_DECL and n.spelling == name for n in func.walk(second[0])):
                continue
            if name in taken:  # the new declaration would be a second one of its scope
                continue
            at = func.decl_insert_point(func.body)
            edits = [(at, at, f"\n  {_declare(type_text, name)};")]
            edits += [(*func.full(loop[1]), f"{name} = {func.src(loop[3])};") for loop in (first, second)]
            if name != other:
                inside = func.span(second[1])
                edits += [(*func.span(use), name) for use in func.uses(second[2])
                          if not inside[0] <= func.span(use)[0] < inside[1]]
            yield Site(edits, "shared_counter", f"{name} also for the loop at line {second[0].location.line}")


def rule_move_decl(func):
    """A declaration further down, at most to its first use, or back up: `i32 r = 0; if (x) return 0;`
    <-> `if (x) return 0; i32 r = 0;`. Safe when the initialiser is a literal."""
    for block in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        stmts = func.children(block)
        for i, stmt in enumerate(stmts):
            decls = func.children(stmt) if stmt.kind == K.DECL_STMT else []
            if len(decls) != 1 or decls[0].kind != K.VAR_DECL or decls[0].storage_class == ci.StorageClass.STATIC:
                continue
            inits = [c for c in func.children(decls[0]) if c.kind != K.TYPE_REF]
            safe = not inits or bool(LITERAL.fullmatch(func.src(inits[-1]).strip()))
            uses = [func.span(use)[0] for use in func.uses(decls[0])]
            first = next((j for j in range(i + 1, len(stmts))
                          if any(func.span(stmts[j])[0] <= u < func.span(stmts[j])[1] for u in uses)), None)
            if first is None:
                continue
            a, b = func.full(stmt)
            text = func.full_src(stmt)
            for k in [*range(i + 2, first + 1), *range(i - 1, -1, -1)][:8]:
                if stmts[k].kind in (K.CASE_STMT, K.DEFAULT_STMT, K.LABEL_STMT):
                    continue
                at = func.span(stmts[k])[0]
                yield Site([(a, b, ""), (at, at, f"{text}\n")], "move_decl",
                           f"{decls[0].spelling} to line {stmts[k].location.line}", safe)


def rule_static(func):
    """`static` on the function itself, or off it: VC8 then picks its own calling convention. The caller
    of this rule has to know that no other file names the function."""
    node = func.function
    if node.semantic_parent.kind != K.TRANSLATION_UNIT:
        return
    at = func.span(node)[0]
    head = func.data[at:func.span(func.body)[0]].decode("latin-1")
    word = re.search(r"\bstatic\s+", head)
    if word:
        yield Site([(at + word.start(), at + word.end(), "")], "static", "off the function")
    elif func.mine(node.canonical):  # not declared in a header
        linkage = re.match(r'extern\s*"C"\s*', head)
        at += linkage.end() if linkage else 0
        yield Site([(at, at, "static ")], "static", "on the function")


def rule_reread(func):
    """A local that is never assigned again, written out in full at every use: the value is read again
    by its whole path. Only right when nothing on the way writes what it reads."""
    for _, stmt, decl in _declared(func):
        inits = [c for c in func.children(decl) if c.kind != K.TYPE_REF]
        if not inits or "=" not in func.src(stmt) or "[" in decl.type.spelling:
            continue
        uses = func.uses(decl)
        nodes = [inits[-1], *func.walk(inits[-1])]
        if not uses or len(uses) > 8 or any(rewrite._assigned(func, use) for use in uses) \
                or any(n.kind in (K.CALL_EXPR, K.INIT_LIST_EXPR) for n in nodes):
            continue
        value = rewrite.paren(func.src(inits[-1]))
        if _bare_type(decl) != _bare_type(inits[-1]):
            value = f"(({func.type_text(decl)}){value})"
        a, b = func.full(stmt)
        yield Site([(a, b, ""), *((*func.span(use), value) for use in uses)], "reread", decl.spelling, False)


def rule_hoist_top(func):
    """A declaration made at the top of the function, its value still assigned where it was."""
    if func.has_goto:
        return
    at = func.span(func.body)[0] + 1
    names = [d.spelling for d in func.locals] + [p.spelling for p in func.params]
    top = {func.key(s) for s in func.decl_run(func.body)[0]}
    for _, stmt, decl in _declared(func):
        type_text = func.type_text(decl)
        kind = decl.type.get_canonical()
        if func.key(stmt) in top or not type_text or names.count(decl.spelling) != 1 or kind.is_const_qualified() \
                or kind.kind in (ci.TypeKind.LVALUEREFERENCE, ci.TypeKind.CONSTANTARRAY):
            continue
        inits = [c for c in func.children(decl) if c.kind != K.TYPE_REF]
        assigned = f"{decl.spelling} = {func.src(inits[-1])};" if inits and "=" in func.src(stmt) else ""
        if (inits and not assigned) or (func.c and at == func.span(stmt)[0]):
            continue
        yield Site([(at, at, f"\n  {_declare(type_text, decl.spelling)};"), (*func.full(stmt), assigned)],
                   "hoist_top", decl.spelling)


def _declared(func):
    """(block, statement, declaration) of every automatic variable declared alone."""
    for block in [func.body, *(n for n in func.nodes if n.kind == K.COMPOUND_STMT)]:
        for stmt in func.children(block):
            decls = func.children(stmt) if stmt.kind == K.DECL_STMT else []
            if len(decls) == 1 and decls[0].kind == K.VAR_DECL and decls[0].storage_class != ci.StorageClass.STATIC:
                yield block, stmt, decls[0]


def rule_cast(func):
    """A redundant cast dropped or added: `(i64)` on a float-to-int conversion, `(f64)0.01f`, and the
    double literal against the float one."""
    for node in func.nodes:
        if node.kind == K.CSTYLE_CAST_EXPR:
            inner = [c for c in func.children(node) if c.kind != K.TYPE_REF]
            if len(inner) != 1 or node.type.get_canonical().kind in (ci.TypeKind.POINTER, ci.TypeKind.RECORD):
                continue
            a, b = func.span(node)
            yield Site([(a, b, rewrite.paren(func.src(inner[0])))], "cast", f"dropped, line {node.location.line}",
                       False)
            if rewrite.is_float(inner[0]) and not rewrite.is_float(node) and node.type.get_size() == 4:
                at = func.span(inner[0])[0]
                yield Site([(at, at, "(i64)")], "cast", f"(i64) added, line {node.location.line}")
        elif node.kind == K.FLOATING_LITERAL:
            a, b = func.span(node)
            text = func.src(node)
            line = node.location.line
            if text.endswith(("f", "F")):
                value = float(text[:-1])
                exact = struct.unpack("f", struct.pack("f", value))[0] == value
                yield Site([(a, b, f"(f64){text}")], "cast", f"(f64){text}, line {line}")
                yield Site([(a, b, text[:-1])], "cast", f"{text[:-1]}, line {line}", exact)
            else:
                yield Site([(a, b, f"{text}f")], "cast", f"{text}f, line {line}", False)


def rule_mirror_literal(func):
    """`x > 0.0f` <-> `0.0f < x`."""
    mirror = {"<": ">", ">": "<", "<=": ">=", ">=": "<=", "==": "==", "!=": "!="}
    for node in func.nodes:
        if node.kind != K.BINARY_OPERATOR or func.operator(node) not in mirror:
            continue
        left, right = func.children(node)
        if not any(re.fullmatch(r"-?\d+(\.\d*)?f?", func.src(side).strip()) for side in (left, right)):
            continue
        a, b = func.span(node)
        yield Site([(a, b, f"{func.src(right)} {mirror[func.operator(node)]} {func.src(left)}")], "mirror_literal",
                   f"line {node.location.line}")


# #522: these often only work two or three at once
TOGETHER_RULES = [rule_static, rule_reread, rule_hoist_top, rule_cast, rule_mirror_literal]
HABIT_RULES = [*TOGETHER_RULES, rule_else_chain, rule_drop_return, rule_bool_flag, rule_shared_counter,
               rule_move_decl]


# What `permute.py --each entries` tries: the rule above and the ones that add or drop an entry, or
# change which symbol the function mentions first.
ENTRY_KINDS = frozenset({
    "entries", "members_to_struct", "struct_to_members", "temp_expr", "inline_local", "forward_temp",
    "hoist_load", "reload", "keep_value", "read_back", "two_steps", "one_step", "merge_assign",
    "compound_assign", "expand_assign", "swap_decls", "sink_decl", "hoist_decl", "decl_order",
    "split_init", "join_init", "element_pointer", "inline_pointer", "nest_test", "join_test", "own_counter",
    "flag_tests", "join_tail", "parens",
})




RULES = [rule_entries, rule_decl_order, rule_split_multi_decl, rule_copy_param, rule_reuse_variable, rule_split_local,
         rule_temp_expr, rule_hoist_load, rule_reassociate, rule_incdec, rule_loop_form, rule_guard_tail,
         rule_ternary, rule_element_pointer, rule_inline_pointer, rule_inline_cast, rule_int_type, rule_signs, rule_struct_copy,
         rule_decl_init, rule_stored_value, rule_two_steps, rule_override, rule_switch, rule_nest_test, rule_guard_loop,
         rule_move_statement, rule_float_type, rule_copy_tail, rule_reload, rule_own_counter, rule_flag_tests,
         rule_join_tail, rule_parens, rule_early_return,
         rule_rewrite, rule_unnatural]


YODA = re.compile(r"^[\s(]*(-?\d[\w.]*|0x\w+|NULL|'[^']*')[\s)]*(==|!=|<=|>=|<|>)[^=]")


def sites(func, unnatural=False, rules=RULES):
    """All mutation sites of the parsed function (natural ones only unless asked)."""
    out, seen = [], set()
    for rule in rules:
        try:
            for site in rule(func):
                if site.natural and site.kind != "mirror_literal" and any(YODA.match(e[2]) for e in site.edits):
                    site.kind, site.natural = "yoda_compare", False
                if not site.natural and not unnatural and site.kind not in EXCEPTION_KINDS:
                    continue
                if not site.edits or site.edits in seen or func.hides(site.edits):
                    continue
                if len({e[:2] for e in site.edits}) < len(site.edits):
                    continue  # a node from a macro has an empty span: apply() cannot order its edits
                seen.add(site.edits)
                out.append(site)
        except (ValueError, StopIteration, AttributeError, IndexError, KeyError):
            continue
    return out


def combine(rng, available, count):
    """Choose up to `count` non-overlapping sites."""
    chosen = []
    kinds = collections.Counter(site.kind for site in available)  # a kind with hundreds of sites must not crowd out the rest
    order = rng.choices(available, [kinds[site.kind] ** -0.5 for site in available], k=count * 4)
    for site in order:
        if any(site.overlaps(c) for c in chosen):
            continue
        chosen.append(site)
        if len(chosen) == count:
            break
    return chosen

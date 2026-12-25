"""Reduced translation units: compile one function of a file quickly with VC8.

The file is preprocessed once with `cl /E`. Every declaration stays; the bodies
of functions that cannot influence the target's code become prototypes (free
functions) or go away (member functions, declared in their class). Kept are:

- the target and every function defined in the file that it names, transitively
  (VC8 may inline any of them, static or not);
- every function that names a kept static or member function (a static nothing
  references is not emitted, and is inlined differently with fewer callers);
- static functions named outside function bodies (initialisers);
- constructors and destructors (their calls are not visible in the text).

A candidate is spliced in as source text between `#define`s and `#undef`s of
the macros the function uses, so it is compiled without preprocessing anything.

A reduced compile is a filter, never a verdict: symbol ids shift when bodies go
(ref/saga-pc/docs/compiler/symbol-ids.md), and that can change registers.
Unit.fit() wants the full file's bytes and relocations for the unchanged
function, and keeps more bodies until it has them; the caller compiles the full
file when it raises, and again for every result it keeps.

Ported from saga-pc's tools/matching/reduced.py (GPL-3.0,
https://github.com/opensagadev/saga-pc): what is kept and the verify-or-fall-back
rule are theirs. Here functions are found in the preprocessed text by marker
names put around them before `cl /E` instead of by aligning lines, references
are read from the text instead of the syntax tree, and there is no precompiled
header (docstring of saga-pc's Reducer.compile: it can change VC8's code).
"""
import re
import subprocess
import sys
from pathlib import Path

import clang.cindex as ci

sys.path.insert(0, str(Path(__file__).resolve().parent / "loop"))
import attempt  # noqa: E402
import match  # noqa: E402

K = ci.CursorKind
FUNCTIONS = (K.FUNCTION_DECL, K.CXX_METHOD, K.CONSTRUCTOR, K.DESTRUCTOR, K.CONVERSION_FUNCTION)
IDENT = re.compile(r"[A-Za-z_]\w*")
MARK = re.compile(r"\bLB1MARK_([a-z]+)_(\d+)\b")
EXTRA = {"i8", "u8", "i16", "u16", "i32", "u32"}  # type names tools/mutate.py brings in
BEFORE = (0, 10, 1 << 30)  # Unit.fit(): definitions kept in front of the target


def functions(tu, path):
    """Cursors of the function definitions written in the file itself."""
    pending = list(tu.cursor.get_children())
    while pending:
        c = pending.pop()
        start, end = c.extent.start, c.extent.end
        if start.file is None or start.file.name != str(path) or end.file is None or end.file.name != str(path):
            continue
        if c.kind in (K.LINKAGE_SPEC, K.NAMESPACE, K.UNEXPOSED_DECL):
            pending.extend(c.get_children())
        elif c.kind in FUNCTIONS and c.is_definition():
            yield c


class Definition:
    def __init__(self, cursor):
        self.start, self.end = cursor.extent.start.offset, cursor.extent.end.offset
        self.open = next(c.extent.start.offset for c in cursor.get_children() if c.kind == K.COMPOUND_STMT)
        self.name = cursor.spelling
        self.special = cursor.kind in (K.CONSTRUCTOR, K.DESTRUCTOR)
        self.static = cursor.linkage == ci.LinkageKind.INTERNAL
        self.member = cursor.semantic_parent.kind in (K.CLASS_DECL, K.STRUCT_DECL, K.UNION_DECL, K.CLASS_TEMPLATE)
        # A qualified name is declared elsewhere already and cannot be declared again.
        self.outside = cursor.semantic_parent != cursor.lexical_parent


def hollow(tu, path, text, start, end):
    """`text` around the function at start:end, (before, after), with the insides of the other
    functions blanked: same offsets and lines, much less for libclang to parse again."""
    out, at = [], 0
    for d in sorted((Definition(c) for c in functions(tu, path)), key=lambda d: d.start):
        if not start <= d.start < end:
            out += [text[at:d.open + 1], re.sub(r"[^\n]", " ", text[d.open + 1:d.end - 1])]
            at = d.end - 1
    whole = "".join(out) + text[at:]
    return whole[:start], whole[end:]


def names(text):
    """Identifiers in `text` outside comments and literals."""
    return set(IDENT.findall("".join(c for _, c in attempt.code_chars(text))))


def keep_set(roots, defs, text, uses=frozenset()):
    """Definitions whose bodies stay when those of `roots` do (module docstring), and of the functions
    named in `uses`."""
    by_name = {}
    for d in defs:
        by_name.setdefault(d.name, []).append(d)
    for d in defs:
        d.refs = {n for n in IDENT.findall(text[d.open:d.end]) if n in by_name}
    outside, at = [], 0
    for d in sorted(defs, key=lambda d: d.start):
        outside.append(text[at:d.start])
        at = d.end
    named = names("".join(outside) + text[at:])
    pending = list(roots) + [d for d in defs if d.special or d.static and d.name in named]
    pending += [d for n in uses & by_name.keys() for d in by_name[n]]
    keep = set()
    while pending:
        d = pending.pop()
        if d in keep:
            continue
        keep.add(d)
        for n in d.refs:
            pending.extend(by_name[n])
        if d.static or d.member:
            pending.extend(c for c in defs if d.name in c.refs)
    return keep


def macro_block(used, values, files):
    """(#defines, #undefs) for the macros named in `used`: `values` has what the plain ones expand to,
    the text of `files` has the ones with parameters, closed over macros their bodies use."""
    found = {}
    for f in files:
        text = f.read_text(encoding="latin-1") if isinstance(f, Path) else f
        for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)((?:[^\n\\]|\\\r?\n|\\.)*)", text, re.M):
            found[m[1]] = m[2].rstrip()  # the last definition wins; a wrong guess fails verify()
    found.update((n, " " + v) for n, v in values.items())
    todo, block = list(used), {}
    while todo:
        n = todo.pop()
        if n in found and n not in block:
            block[n] = found[n]
            todo.extend(IDENT.findall(found[n]))
    return ("".join(f"#define {n}{b}\n" for n, b in block.items()), "".join(f"#undef {n}\n" for n in block))


class Unit:
    """The reduced unit of one function: `text` is the file, `start:end` the function in it, `uses`
    what the candidates may name besides it."""

    def __init__(self, src, text, start, end, tu, work, uses=frozenset()):
        self.suffix, self.text, self.work, self.uses = src.suffix, text, work, uses
        self.flags = [f for f in match.cflags(src) if f != "/Z7"]  # debug info is not code
        self.cl = str(match.vc8_bin(src) / "cl.exe")
        work.mkdir(parents=True, exist_ok=True)
        self.defs = sorted((Definition(c) for c in functions(tu, src)), key=lambda d: d.start)
        self.target = next((k for k, d in enumerate(self.defs) if start <= d.start and d.end <= end), None)
        if self.target is None:
            raise LookupError("the function's definition is not where its annotation is")
        # Every name the function uses, each after a mark: what comes back changed is a macro.
        wanted = sorted(names(text[start:end]) | uses | EXTRA)
        marks = [(start, "".join(f" LB1MARK_probe_{k} {n}" for k, n in enumerate(wanted)) + " LB1MARK_target_0 "),
                 (end, " LB1MARK_end_0 ")]
        for k, d in enumerate(self.defs):
            if k != self.target:
                marks += [(d.start, f" LB1MARK_from_{k} "), (d.open, f" LB1MARK_body_{k} "), (d.end, f" LB1MARK_past_{k} ")]
        out, at = [], 0
        for offset, mark in sorted(marks):
            out += [text[at:offset], mark]
            at = offset
        copy = work / src.name
        copy.write_text("".join(out) + text[at:], encoding="latin-1")
        r = attempt.cl(src, copy, "/E")
        if r.returncode:
            raise LookupError("the file does not preprocess")
        self.parts = MARK.split(r.stdout)
        expanded = {int(k): " ".join(after.split()) for kind, k, after in self._marks() if kind == "probe"}
        values = {n: expanded[k] for k, n in enumerate(wanted) if expanded.get(k, n) != n}
        own = next((after for kind, _, after in self._marks() if kind == "target"), "")
        used = (names(text[start:end]) | uses) - set(IDENT.findall(own)) | set(values)
        files = dict.fromkeys(m.replace("\\\\", "/")[2:] for m in re.findall(r'^#line \d+ "(\w:.*)"', r.stdout, re.M))
        files = [match.on_disk(f) for f in files if not f.lower().endswith("/" + src.name.lower())] if used else []
        self.defines, self.undefs = macro_block(used, values, [Path(f) for f in files if f] + [text[:start]])
        self.defines += f"#line {text.count(chr(10), 0, start) + 1}\n"
        self.reduce(0)

    def _marks(self):
        return zip(self.parts[1::3], self.parts[2::3], self.parts[3::3])

    def reduce(self, before):
        """Drop every body that may go, but none of the `before` definitions in front of the target."""
        roots = self.defs[max(0, self.target - before):self.target + 1]
        keep = keep_set(roots, self.defs, self.text, self.uses)
        self.kept = len(keep)
        out, side, skip = [[self.parts[0]], [], []], 0, None
        for kind, k, after in self._marks():
            if kind in ("target", "end"):
                side += 1
            elif kind == "probe":
                continue
            elif kind == "past":
                skip = None
            elif self.defs[int(k)] not in keep:
                d = self.defs[int(k)]
                whole = d.member or d.outside
                if kind == "body" and not whole:
                    out[side].append(";")
                if kind == "body" or whole:
                    skip = k
            if skip is None:
                out[side].append(after)
        if side != 2 or skip is not None:
            raise LookupError("the function is not in the preprocessed file")
        head, _, tail = ("\n".join(l for l in "".join(part).splitlines() if l.strip() and not l.startswith("#line"))
                         for part in out)
        self.head, self.tail = f"{head}\n{self.defines}", f"\n{self.undefs}{tail}\n"

    def fit(self, code, symbol, want):
        """Reduce as far as gives `want`, the full file's attempt.read_function(), for the unchanged `code`.
        Bodies before the function matter most: they decide how many symbol ids went before its own."""
        for before in BEFORE:
            self.reduce(before)
            if self.compile([code], symbol)[0] == want:
                return
        raise LookupError("no reduced unit gives the full file's code")

    def compile(self, codes, symbol):
        """[(bytes, relocations) or None when it does not compile] for each text of the function.
        One cl run takes them all: starting it costs as much as compiling a small unit."""
        args = []
        for k, code in enumerate(codes):
            one = self.work / f"r{k}{self.suffix}"
            one.write_text(self.head + code + self.tail, encoding="latin-1")
            one.with_suffix(".obj").unlink(missing_ok=True)
            args.append(f"Z:{one}")
        subprocess.run(["wibo", self.cl, *self.flags, f"/FoZ:{self.work}/", *args],
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, env=attempt.bare_env(self.work))
        out = []
        for k in range(len(codes)):
            obj = self.work / f"r{k}.obj"
            try:
                out.append(attempt.read_function(obj, symbol))
            except (OSError, LookupError):
                out.append(None)
        return out

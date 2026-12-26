"""What src/ compiles that no comparison with the original looks at (used by
tools/manifest.py verify). It is refused unless tools/unchecked.tsv pins it by
content; docs/manifest.md, "What src/ may not carry".

A pin is (kind, digest):
  fn    a function no // FUNCTION or // SYNTHETIC covers and the linker would
        not fold (not inline, not a template), dynamic initializers included
  data  a variable with a value that no matched function's operand led to
  sec   a section of a kind the game's code has no need for (.CRT$XCU, ...)
  pp    a preprocessor branch that neither the Steam nor the GOG build takes
  path  a statement that, once preprocessed, holds the path of the checkout
"""
import hashlib
import os
import re
import shutil
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

import coff  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
ALLOW = ROOT / "tools/unchecked.tsv"

SECTIONS = {".text", ".text$x", ".xdata$x", ".rdata", ".rdata$r", ".data", ".bss", ".drectve", ".sxdata"}
DIRECTIVES = {'/DEFAULTLIB:"LIBCMT"', '/DEFAULTLIB:"OLDNAMES"', '/DEFAULTLIB:"uuid.lib"', '/DEFAULTLIB:"libcpmt"'}
PRAGMAS = {"once", "pack", "optimize", "inline_depth", "auto_inline", "intrinsic", "strict_gs_check", "warning"}
# the compiler's own tables and strings: data that follows from the code
GENERATED = ("??_", "__real@", "__TI", "__CT", "__sehtable$", "__unwindtable$", "__ehfuncinfo$", "__tryblocktable$",
             "__catchsym$", "$T", "$SG", "$L", "$unwindtable$")
# functions only the compiler can write (no source spells these names): the
# deleting destructors and the array constructor/destructor helpers
COMPILER_MADE = ("??_G", "??_E", "??_H", "??_I")
# macros whose expansion depends on when the build runs
CLOCK = re.compile(r"\b__(?:DATE|TIME|TIMESTAMP)__\b")
PASTE = re.compile(r"##|%:%:")
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\w+|[^\s\w]')
NO_CALL = {"if", "while", "for", "switch", "return", "sizeof", "catch", "defined"}
STATEMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[;{}]|[^"\';{}]+|.', re.S)
SOURCES = (".c", ".cpp", ".h")
# what __DATE__, __TIME__ and __TIMESTAMP__ expand to, however they were spelled
DATED = re.compile(r'"(?:[A-Z][a-z]{2} )?[A-Z][a-z]{2} [ \d]\d (?:\d\d:\d\d:\d\d )?\d{4}"|"\d\d:\d\d:\d\d"')


def digest(*parts):
    return hashlib.sha256(repr(parts).encode()).hexdigest()[:32]


def stable(name):
    """A symbol name without what differs from build to build: the hash of the
    path in an anonymous namespace, and the numbers of the compiler's labels."""
    name = re.sub(r"\?A0x[0-9a-f]{8}", "?A0x", name)
    return re.sub(r"\$(SG|LN|L|T)\d+", r"$\1", name)


def pins():
    lines = ALLOW.read_text().splitlines() if ALLOW.exists() else ()
    return {(f[0], f[1]) for f in (line.split("\t") for line in lines if not line.startswith("#")) if len(f) > 1}


# --- the source text --------------------------------------------------------------
COMMENT_OR_STRING = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
DIRECTIVE = re.compile(r"^[ \t]*(?:#|%:)[ \t]*(\w+)(.*)$")
GOG = re.compile(r"(?:ifn?def LB1_GOG|if !?defined ?\(? ?LB1_GOG ?\)?)")
CPLUSPLUS = {"ifdef __cplusplus", "if defined(__cplusplus)"}  # one of the two builds of a header


def uncommented(text):
    return COMMENT_OR_STRING.sub(lambda m: m[0] if m[0][0] in "\"'" else " " + "\n" * m[0].count("\n"), text)


def pragma(line):
    """Why a directive or keyword on this line isn't allowed, or None."""
    if "__pragma" in line:
        return "__pragma isn't allowed in src/"
    if re.search(r"\b__if_(?:not_)?exists\b", line):
        return "__if_exists isn't allowed in src/: it hides code from the compiler"
    if CLOCK.search(line):
        return "__DATE__, __TIME__ and __TIMESTAMP__ aren't allowed in src/: the build would differ from day to day"
    if "__FUNCDNAME__" in line:  # an unnamed namespace's name is a hash of the file's path
        return "__FUNCDNAME__ isn't allowed in src/: it can differ from machine to machine"
    m = DIRECTIVE.match(line)
    if not m:
        return None
    word, rest = m[1], m[2].strip()
    if word == "pragma" and not (name := re.match(r"\w*", rest)[0]) in PRAGMAS:
        return f"#pragma {name} isn't allowed in src/ (allowed: {', '.join(sorted(PRAGMAS))})"
    if word in ("import", "using"):
        return f"#{word} isn't allowed in src/"
    if word in ("define", "undef") and re.match(r"LB1_GOG\b", rest):
        return "only the build defines LB1_GOG"
    return None


def branches(text, cpp):
    """[(line number, digest, directive)] of the conditional branches of text
    (comments gone) that are neither an include guard, one side of an LB1_GOG
    switch nor what C++ (in a header or .c file: or C) sees under __cplusplus.
    cpp: the file is only ever compiled as C++."""
    groups, stack, directives = [], [], []  # a group: [[line number, directive, [body lines]]]
    for n, line in enumerate(text.split("\n"), 1):
        m = DIRECTIVE.match(line)
        word = m[1] if m else None
        if m:
            directives.append(n)
        if word in ("if", "ifdef", "ifndef"):
            stack.append([[n, " ".join(f"{word} {m[2]}".split()), []]])
            groups.append(stack[-1])
            opened = stack[:-1]
        elif word in ("elif", "else") and stack:
            stack[-1].append([n, " ".join(f"{word} {m[2]}".split()), []])
            opened = stack[:-1]
        elif word == "endif" and stack:
            stack.pop().append([n, "endif", []])
            opened = stack
        else:
            opened = stack
        for group in opened:  # an inner conditional is part of the outer body
            group[-1][2].append(line.strip())
    lines = text.split("\n")
    out = []
    for group in groups:
        first_line, head, body = group[0]
        closed = group[-1][1] == "endif"
        parts = group[:-1] if closed else group
        if GOG.fullmatch(head) and all(p[1] == "else" for p in parts[1:]):
            continue
        guard = re.fullmatch(r"ifndef (\w+)", head)
        if guard and closed and len(parts) == 1 and directives[0] == first_line and directives[-1] == group[-1][0] \
                and re.match(rf"\s*#\s*define\s+{guard[1]}\b", lines[directives[1] - 1]):
            continue
        if head in CPLUSPLUS and all(p[1] == "else" for p in parts[1:]):
            parts = parts[1:] if cpp else []
        for n, directive, body in parts:
            if any(body):
                out.append((n, digest(head, directive, [" ".join(x.split()) for x in body if x]), directive))
    return out


def stray(path):
    """Why a file has no place where it is, or None: src/ holds C and C++ under
    the names every check looks for, brain/ notes, neither a tool's settings."""
    rel = path.relative_to(ROOT)
    kinds = SOURCES if rel.parts[0] == "src" else (".md",)
    if path.is_symlink():
        return f"{rel.as_posix()}: no symlinks in {rel.parts[0]}/"
    if any(p.startswith(".") for p in rel.parts) or not path.is_dir() and path.suffix not in kinds:
        return f"{rel.as_posix()}: {rel.parts[0]}/ only holds {', '.join(kinds)} files"
    return None


def pasted(text):
    """[(line number, digest, line)] of the token pastes in text (comments
    gone): a paste can spell what every other check looks for."""
    return [(n, digest("paste", " ".join(line.split())), " ".join(line.split()))
            for n, line in enumerate(text.split("\n"), 1)
            if PASTE.search(re.sub(r'"(?:\\.|[^"\\])*"', '""', line))]


def callees(statement):
    """The names of the functions statement passes "__FILE__" to; None among
    them for one that is passed to nothing with a plain name."""
    out, calls, last = set(), [], ""
    for t in TOKEN.findall(statement):
        if t == "(":
            calls.append(last if re.match(r"[A-Za-z_]", last) and last not in NO_CALL else None)
        elif t == ")" and calls:
            calls.pop()
        elif t[0] == '"' and "__FILE__" in t:
            out.add(calls[-1] if calls else None)
        last = t
    return out


def path_uses(text, root):
    """[(digest, statement)] of the statements in text, what the preprocessor
    made of the src/ part of a TU, with a string that holds root, the checkout's
    path. However src/ spells __FILE__, this is what it becomes, and a size or a
    character of it can steer the code from machine to machine. The digest also
    covers how text declares the function the string is passed to, but for the
    names of parameters: a new inline overload could do the steering. It is None
    where that function can't be told, which no pin allows."""
    if root.name.lower() not in text.lower():
        return []
    flat = lambda s: re.sub(r"[\\/]+", "/", s)
    path = re.compile(r"(?:z:)?" + re.escape(flat(f"{root}/")) + r'[^"]*', re.I)
    statements, statement, uses = [], [], []
    for token in STATEMENT.finditer(text):
        t = token[0]
        if t[0] == '"' and (bare := path.sub("__FILE__", flat(t))) != flat(t):
            t = bare
            uses.append(len(statements))
        statement.append(t)
        if t in (";", "{", "}"):
            statements.append(" ".join("".join(statement).split()))
            statement = []
    statements.append(" ".join("".join(statement).split()))

    @lru_cache(None)
    def declared(name):
        """The statements that say what name is, not those that only call it."""
        says = re.compile(rf"(?:(?<![\w>*&])(?!(?:return|else)\b)\w+|(?<!-)>|[*&])\s*\b{name}\b|\b{name}\b(?!\s*\()")
        return sorted({re.sub(r"(?<=[\s*&])\w+(?=\s*[,)])", "", s) for s in statements
                       if name in s and says.search(s)})

    out = []
    for i in dict.fromkeys(uses):
        to = callees(statements[i])
        out.append((None if None in to else digest("path", statements[i], *(d for c in sorted(to) for d in declared(c))),
                    statements[i]))
    return out


# --- the objects --------------------------------------------------------------------
def names_path(content, root):
    return str(root).encode() in content.replace(b"\\", b"/")


def target(secs, sym, root):
    """What a relocation names, the same on every machine: a string by what it
    holds, and one that holds a path under root (__FILE__) as just that."""
    name = sym.name
    if name.startswith(("??_C@", "$SG")) and sym.section_idx > 0:
        content = secs[sym.section_idx - 1].content[sym.value:]
        if names_path(content, root):
            return "__FILE__"
        if name.startswith("$SG"):
            return "$SG " + content.split(b"\0")[0].hex()
    return stable(name)


def section_digest(secs, sec, start, end, name, root):
    """The content of sec[start:end] and what its relocations there name."""
    content, targets = bytearray(sec.content[start:end]), []
    for r in sec.relocations:
        at = r.address - start
        if 0 <= at <= len(content) - 4:
            targets.append((at, r.type, target(secs, r.symbol, root)))
    return digest(stable(name), bytes(content), targets)


def functions(tu):
    """[(symbol, digest)] of the functions an object holds."""
    for s in tu.obj.symbols:
        if s.type == 32 and s.section_idx > 0:
            sec = tu.secs[s.section_idx - 1]
            if sec.name.startswith(".text") and sec.name != ".text$x":
                yield s, section_digest(tu.secs, sec, s.value, len(sec.content), s.name, match.ROOT)


def defined(tu):
    """The names a link would refuse a second definition of."""
    return {s.name for s in tu.obj.symbols
            if s.storage_class == coff.EXTERNAL and s.section_idx > 0 and tu.secs[s.section_idx - 1].selection != 2}


def shape(obj, root):
    """Every section of an object that goes into a link, as digests."""
    secs = coff.parse(obj).sections
    return [section_digest(secs, sec, 0, len(sec.content), sec.name, root) for sec in secs
            if not sec.name.startswith(".debug") and sec.name != ".drectve" and not names_path(sec.content, root)]


def moved(tus):
    """The sources among tus that use __FILE__ and compile to something else
    from another directory: a size or a character of the path got into the
    code, which then differs from machine to machine. What passed is noted
    beside the object, for as long as that and this check stay the same. The
    pins of path_uses() are the first line of defence: this can only tell two
    directories apart."""
    rules = hashlib.sha256(Path(__file__).read_bytes()).hexdigest()

    def note(tu):
        return tu.path.with_suffix(".moved")

    def state(tu):
        key = match.obj_key(tu.path)
        return key and f"{key} {rules}"

    def passed(tu):
        now = state(tu)
        return now and note(tu).exists() and note(tu).read_text() == now

    users = [tu for tu in tus
             if any(b"__FILE" in Path(p).read_bytes() for p in [str(tu.src), *match.obj_deps(tu.path)]
                    if Path(p).is_relative_to(match.SRC)) and not passed(tu)]
    if not users:
        return []
    away = Path(tempfile.mkdtemp(prefix="lb1-"))  # differs from ROOT early in the path, and in length
    try:
        shutil.copytree(match.SRC, away / "src")

        def differs(tu):
            src = away / "src" / tu.src.relative_to(match.SRC)
            obj = away / tu.path.name
            cmd = match.cl_command(tu.src, f"/FoZ:{obj}")[:-1] + [f"Z:{src}"]
            r = subprocess.run(cmd, capture_output=True, text=True,
                               env={**os.environ, "TMPDIR": str(match.ROOT / "build/tmp")})
            if r.returncode != 0 or not obj.exists():
                raise LookupError(f"{tu.src.name} doesn't compile from another directory: {r.stdout[-300:]}")
            if shape(obj, away) != shape(tu.path, match.ROOT):
                return True
            if now := state(tu):
                note(tu).write_text(now)
            return False

        with ThreadPoolExecutor(os.cpu_count()) as ex:
            return [tu.src for tu, bad in zip(users, ex.map(differs, users)) if bad]
    finally:
        shutil.rmtree(away)


def unchecked(tu, annotated, compared, same):
    """(problems, [(kind, digest, name)]) of one object. annotated: the mangled
    names of its // FUNCTION and // SYNTHETIC; compared: the variables whose
    initial value was (reloccheck.Checker.compared); same: the digests of every
    file's annotated functions, a copy of one being checked there."""
    bad, found = [], []
    for sec in tu.secs:
        if sec.name == ".drectve":
            bad += [f"linker directive {d} isn't allowed" for d in sec.content.decode(errors="replace").split()
                    if d not in DIRECTIVES]
        elif sec.name not in SECTIONS and not sec.name.startswith((".debug$", ".text$yc", ".text$yd")):
            found.append(("sec", section_digest(tu.secs, sec, 0, len(sec.content), sec.name, match.ROOT), sec.name))
    for s, pin in functions(tu):
        if s.name not in annotated and pin not in same and not s.name.startswith(COMPILER_MADE):
            found.append(("fn", pin, s.name))
    # what runs or catches when something is thrown: no operand of a matched
    # function names it but the first table
    for index, sec in enumerate(tu.secs, 1):
        if sec.name not in (".xdata$x", ".text$x"):
            continue
        symbols = {s.value: s for s in tu.obj.symbols if s.section_idx == index and s.name != sec.name}
        starts = sorted(symbols)
        for start, end in zip(starts, [*starts[1:], len(sec.content)]):
            name = symbols[start].name
            found.append(("eh", section_digest(tu.secs, sec, start, end, name, match.ROOT), name))
    variables = {}  # section index -> [symbol]
    for s in tu.obj.symbols:
        if s.section_idx <= 0:  # undefined, or a C tentative definition: zeros
            continue
        sec = tu.secs[s.section_idx - 1]
        if s.type != 32 and sec.name in (".data", ".rdata", ".rdata$r", ".bss") and s.name != sec.name:
            variables.setdefault(s.section_idx, []).append(s)
    for index, symbols in variables.items():
        sec = tu.secs[index - 1]
        ends = sorted({s.value for s in symbols} | {len(sec.content)})
        for s in symbols:
            end = next((e for e in ends if e > s.value), len(sec.content))
            # the compiler's tables have no debug type; a variable src/ named like one does
            if s.name.startswith(GENERATED) and s not in tu.types:
                # a string is compared up to its first NUL
                if s.name.startswith(("??_C@", "$SG")):
                    text = sec.content[s.value:end]
                    if any(text[len(reloccheck.literal(tu.secs, s, 0)):]):
                        found.append(("data", section_digest(tu.secs, sec, s.value, end, s.name, match.ROOT), s.name))
                continue
            start = s.value
            if (tu.path, s.name) in compared:  # its type's size was; a flexible array lies past that
                start += tu.types[s][0] if s in tu.types else end - s.value
            if any(sec.content[start:end]) or any(start <= r.address < end for r in sec.relocations):
                found.append(("data", section_digest(tu.secs, sec, s.value, end, s.name, match.ROOT), s.name))
    return bad, found

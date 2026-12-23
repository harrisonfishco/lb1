#!/usr/bin/env python3
"""Stubs that match once the globals they use are what the original had.

    tools/statics.py [-j N] [-o OUT.jsonl] [FILE...]
    tools/statics.py --apply OUT.jsonl [FILE...]     write the hits into src/

VC8 orders loads and stores around a global by what it knows of it: an
`extern` may be anywhere, a global defined in the file or a `static` may not.
The original defined its globals in the file that used them; src/ mostly says
`extern`. For every stub this compiles copies of its file (in build/statics/,
src/ is only read) in which the globals the stub names are defined, first
plainly (`T g;`), then as `static T g;`, and tests every function of the file
with manifest.check(), the test CI runs. A hit is cut down to the globals it
needs. No tokens, about a second of CPU a compile.

A float `extern` that lies in .rdata was a literal in the original, and VC8
sorts a literal after every variable when it orders the operands of + and *.
So the forms `literal` and `literal+static` write its value in the code.

One JSON line per stub that got exact or closer: addr, name, file, form,
globals (a literal as name=value), before and after (score in %), exact, lost
(matched functions of the file the change breaks) and gained (other stubs it
closes).

--apply tests each hit again on top of the ones before it and keeps it only if
nothing matched breaks. Statics get their start value from the exe; one that
another file uses is made static only when that closes a stub. Closed stubs are
flipped and their notes deleted. Run `lb.py end` on each file it names, and
`manifest.py verify -s`, afterwards.
"""
import argparse
import collections
import json
import re
import struct
import subprocess
import sys
import threading
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fuzzy  # noqa: E402
import manifest  # noqa: E402
import match  # noqa: E402

DECL = re.compile(r'^extern[ \t\n]+(?:"C"[ \t\n]+)?(?P<type>[^;(){}"=]*?[\s*&])(?P<name>\w+)\s*(?P<dim>(?:\[[^\]]*\])*)\s*;', re.M)
WORK = match.ROOT / "build/statics"
lock = threading.Lock()


def blank(text):
    """The text with comments blanked, offsets kept."""
    return re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)


def literal(raw):
    """The shortest C literal that is these 4 or 8 bytes, None if no plain number."""
    f, suffix = ("<f", "f") if len(raw) == 4 else ("<d", "")
    x = struct.unpack(f, raw)[0]
    if x != x or abs(x) > 1e15 or 0 < abs(x) < 1e-12:
        return None
    s = next(s for d in range(1, 18) if struct.pack(f, float(s := f"{x:.{d}g}")) == raw)
    if "e" in s and abs(x) >= 1:
        s = f"{x:.0f}"
    s += ("" if "." in s or "e" in s else ".0") + suffix
    return f"({s})" if x < 0 else s


def rewrite(text, names, form, lits={}, starts={}):
    """The file with the first declaration of each name a definition, the others
    gone, and the globals of `lits` replaced by their values."""
    if lits:
        gone = [m.span() for m in DECL.finditer(blank(text)) if m["name"] in lits]
        for a, b in reversed(gone):
            above = re.search(r"(?:// GLOBAL: [^\n]*\n)?\Z", text[:a])
            text = text[:above.start()] + text[b:].removeprefix("\n")
        text = re.sub(rf"(?<!&)\b(?:{'|'.join(lits)})\b", lambda m: lits[m[0]], text)
    out, at, seen = [], 0, set()
    for m in DECL.finditer(blank(text)):
        n = m["name"]
        if n not in names:
            continue
        out.append(text[at:m.start()])
        at = m.end()
        if n not in seen:
            seen.add(n)
            dim = re.sub(r"^\[\s*\]", "[0x1000]", m["dim"])
            start = f" = {starts[n]}" if starts.get(n) else ""
            out.append(f"{'static ' if form == 'static' else ''}{m['type'].strip()} {n}{dim}{start};")
    return "".join(out) + text[at:]


class File:
    def __init__(self, src, man, pe, sizes):
        self.src, self.man, self.pe, self.sizes = src, man, pe, sizes
        self.text = src.read_text()
        self.ann = [(a, n, s) for s in (False, True) for a, n in match.annotations(src, stubs=s)]
        self.work = WORK / match.obj_path(src).stem
        self.work.mkdir(parents=True, exist_ok=True)
        self.copy = self.work / src.name
        self.obj = self.work / "out.obj"
        self.base = self.test(self.text)
        self.lits = {}
        self.starts = {}  # name: start value from the exe, None if it can't be written down
        base, lines = pe.OPTIONAL_HEADER.ImageBase, self.text.splitlines()
        rd, data = (next(s for s in pe.sections if s.Name.startswith(n)) for n in (b".rdata", b".data"))
        within = lambda s, off: s.VirtualAddress <= off < s.VirtualAddress + s.SizeOfRawData
        for m in DECL.finditer(blank(self.text)):
            kind = m["type"].replace("const", "").strip()
            size = {"f32": 4, "float": 4, "f64": 8, "double": 8}.get(kind)
            above = re.search(r"GLOBAL: LEGOBATMAN 0x(\w+)", lines[self.text.count("\n", 0, m.start()) - 1])
            addr = above or re.fullmatch(r"g_unk_?([0-9a-f]{8})", m["name"])
            if not addr:
                self.starts.setdefault(m["name"], None)
                continue
            off = int(addr[1], 16) - base
            if size and not m["dim"] and within(rd, off) and (v := literal(pe.get_data(off, size))):
                self.lits[m["name"]] = v
            if not within(data, off):  # .bss starts as 0
                self.starts[m["name"]] = "" if off >= data.VirtualAddress + data.SizeOfRawData else None
                continue
            fmt = "<I" if "*" in kind else {"i32": "<i", "int": "<i", "u32": "<I", "i16": "<h", "u16": "<H", "u8": "<B", "f32": "<f", "float": "<f"}.get(kind)
            raw = pe.get_data(off, struct.calcsize(fmt)) if fmt and not m["dim"] else None
            if raw is None or "*" in kind and any(raw):
                self.starts[m["name"]] = None
            else:
                self.starts[m["name"]] = literal(raw) if fmt == "<f" else str(struct.unpack(fmt, raw)[0])

    def compile(self, text):
        self.copy.write_text(text)
        self.obj.unlink(missing_ok=True)
        cmd = ["nice", "wibo", str(match.VC8 / "Bin/cl.exe"), *match.cflags(self.src),
               f"/IZ:{self.src.parent}", f"/IZ:{match.VC8 / 'INCLUDE'}", f"/IZ:{match.DXSDK / 'Include'}",
               f"/IZ:{match.WINSDK6 / 'Include'}", f"/FoZ:{self.obj}", f"Z:{self.copy}"]
        subprocess.run(cmd, capture_output=True, env={**match.os.environ, "TMPDIR": str(self.work)})
        return self.obj.exists()

    def test(self, text):
        """{addr: score, 100.0 only if exact}, or None if it doesn't compile."""
        if not self.compile(text):
            return None
        funcs, out = match.functions_in_obj(self.obj), {}
        for a, n, _ in self.ann:
            try:
                (code, relocs), _ = match.find(funcs, n, match.SIG.get((self.src, a)))
            except LookupError:
                out[a] = 0.0
                continue
            if manifest.check(self.man.get(a), code, relocs) is None:
                out[a] = 100.0
                continue
            with lock:
                orig = self.pe.get_data(a - self.pe.OPTIONAL_HEADER.ImageBase, self.sizes.get(a) or len(code))
            out[a] = min(99.9, round(fuzzy.score(code, relocs, orig, a, {}), 1))
        return out

    def body(self, addr):
        """The stub's text, from its annotation to the next one."""
        m = re.search(rf"// STUB: LEGOBATMAN 0x0*{addr:x}\b", self.text, re.I)
        end = re.compile(r"^// (?:FUNCTION|STUB|SYNTHETIC): ", re.M).search(self.text, m.end())
        return self.text[m.end():end.start() if end else len(self.text)]

    def apply(self, hits, users):
        """Write the hits that hold on top of each other into the source file."""
        now, text, closed, kept = self.base, self.text, set(), 0
        for h in sorted(hits, key=lambda h: (-h["exact"], -h["after"])):
            lits = dict(g.split("=", 1) for g in h["globals"] if "=" in g)
            names = [g for g in h["globals"] if "=" not in g]
            closes = h["exact"] or h["gained"]
            if h["lost"] or any(self.starts.get(n) is None or not closes and users[n] > 1 for n in names):
                continue
            new = rewrite(text, names, "static", lits, self.starts)
            got = self.test(new)
            a = int(h["addr"], 16)
            if got and got[a] >= h["before"] and sum(got.values()) > sum(now.values()) and all(got[x] == 100.0 for x in now if now[x] == 100.0):
                text, now, kept = new, got, kept + 1
        for a, _, stub in self.ann:
            if stub and now[a] == 100.0:
                text = re.sub(rf"// STUB: (LEGOBATMAN 0x0*{a:x}\b)", r"// FUNCTION: \1", text, flags=re.I)
                (match.ROOT / f"brain/fn/{a:08x}.md").unlink(missing_ok=True)
                closed.add(f"{a:08x}")
        if text != self.text:
            self.src.write_text(text)
            subprocess.run(["clang-format", "-i", str(self.src)])
            print(f"{self.src.relative_to(match.ROOT)}: {kept} of {len(hits)} applied, closed {sorted(closed)}", flush=True)

    def run(self):
        if self.base is None:
            return
        code = blank(self.text)
        known = {m["name"] for m in DECL.finditer(code)}
        ok = {}  # (name, form): it compiles
        for a, n, stub in self.ann:
            every = sorted(known & set(re.findall(r"\w+", self.body(a)))) if stub else []
            if not every or self.base[a] == 100.0:
                continue
            best = None
            uses = {u: self.lits[u] for u in every if u in self.lits}
            for form in ("literal", "def", "static", "literal+static"):
                lits = uses if "literal" in form else {}
                used = [] if form == "literal" else [u for u in every if u not in lits]
                if "literal" in form and not lits or form != "literal" and not used:
                    continue
                kind = form.split("+")[-1]
                names, got = used, self.test(rewrite(self.text, used, kind, lits))
                if got is None and used:  # leave out what can't be defined here
                    for u in used:
                        if (u, kind) not in ok:
                            ok[u, kind] = self.compile(rewrite(self.text, [u], kind))
                    names = [u for u in used if ok[u, kind]]
                    got = self.test(rewrite(self.text, names, kind, lits)) if names else None
                if got and got[a] > (best[4][a] if best else self.base[a]):
                    best = form, kind, names, lits, got
                if got and got[a] == 100.0:
                    break
            if not best:
                continue
            form, kind, names, lits, got = best
            for u in list(names):  # only what it needs; literals are right wherever they are
                less = [x for x in names if x != u]
                if (less or lits) and (g := self.test(rewrite(self.text, less, kind, lits))) and g[a] >= got[a]:
                    names, got = less, g
            other = lambda x: f"{x:08x}"
            yield dict(addr=f"{a:08x}", name=n, file=str(self.src.relative_to(match.ROOT)), form=form,
                       globals=names + [f"{k}={v}" for k, v in lits.items()],
                       before=self.base[a], after=got[a], exact=got[a] == 100.0,
                       lost=[other(x) for x, _, s in self.ann if not s and self.base[x] == 100.0 and got[x] < 100.0],
                       gained=[other(x) for x, _, s in self.ann if s and x != a and self.base[x] < 100.0 and got[x] == 100.0])


def main():
    import pefile
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("-j", type=int, default=3)
    p.add_argument("-o", type=Path, help="default: build/statics.jsonl, or build/statics/FILE.jsonl for named files")
    p.add_argument("--apply", type=Path)
    p.add_argument("files", nargs="*")
    o = p.parse_args()
    # tools/lb.py reads the whole run's results; runs on single files go on side by side and would garble them
    o.o = o.o or match.ROOT / (f"build/statics/{Path(o.files[0]).stem}.jsonl" if o.files else "build/statics.jsonl")
    o.o.parent.mkdir(parents=True, exist_ok=True)
    files = [Path(f).resolve() for f in o.files] or [f for f in sorted(match.SRC.rglob("*")) if f.suffix in (".c", ".cpp")]
    files = [f for f in files if match.annotations(f, stubs=True)]
    WORK.mkdir(parents=True, exist_ok=True)
    man, sizes = manifest.load(), match.orig_sizes()
    pe = pefile.PE(str(match.EXE), fast_load=True)
    if o.apply:
        by, users = {}, collections.Counter()
        for h in map(json.loads, o.apply.read_text().splitlines()):
            by.setdefault(match.ROOT / h["file"], []).append(h)
        for f in match.SRC.rglob("*"):
            if f.suffix in (".c", ".cpp"):
                users.update(set(re.findall(r"\w+", blank(f.read_text()))))
        with ThreadPoolExecutor(o.j) as ex:
            list(ex.map(lambda f: File(f, man, pe, sizes).apply(by[f], users), [f for f in files if f in by]))
        return
    with open(o.o, "w") as out:
        def work(f):
            try:
                for hit in File(f, man, pe, sizes).run():
                    with lock:
                        out.write(json.dumps(hit) + "\n")
                        out.flush()
                        if hit["exact"] or hit["gained"] or o.files:
                            print("EXACT" if hit["exact"] else "GAINED" if hit["gained"] else "CLOSER", json.dumps(hit), flush=True)
            except Exception as e:
                print(f"{f.name}: {type(e).__name__}: {e}", flush=True)
        with ThreadPoolExecutor(o.j) as ex:
            list(ex.map(work, files))
    hits = [json.loads(l) for l in o.o.read_text().splitlines()]
    print(f"{len(files)} files: {sum(h['exact'] for h in hits)} stubs exact, {sum(not h['exact'] for h in hits)} closer -> {o.o}")


if __name__ == "__main__":
    main()

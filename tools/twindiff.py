#!/usr/bin/env python3
"""Where saga-pc's compiled twin differs from our original, with saga-pc's lines.

    tools/twindiff.py 0x005d0ab0 [--all]        the twin named in build/sagapc-map.tsv

saga-pc's source compiles to its game's bytes. What this prints is all that has
to change in that source to give ours: a constant, an offset, a line the other
game has or lacks. Left the original, right theirs. Register-only spots are left out, they follow from the rest.
"""
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import diffclass  # noqa: E402
import match  # noqa: E402
import sagapc_match  # noqa: E402
import whyline  # noqa: E402

SAGA = sagapc_match.SAGA


def compiled(src, tmp):
    obj, cod = tmp / "twin.obj", tmp / "twin.cod"
    subprocess.run(["wibo", str(match.VC8 / "Bin/cl.exe"), *sagapc_match.FLAGS, f"/IZ:{SAGA / 'src'}",
                    f"/IZ:{match.VC8 / 'INCLUDE'}", f"/IZ:{match.WINSDK6 / 'Include'}",
                    f"/IZ:{match.DXSDK / 'Include'}", "/FAsc", f"/FaZ:{cod}", f"/FoZ:{obj}", f"Z:{src}"],
                   capture_output=True, env={**os.environ, "TMPDIR": str(tmp)})
    return obj, cod


NUMBER = re.compile(r"\b(?:0x[0-9a-f]+|\d+)\b")
MOST = 30  # spots; a page of `lb.py row` is 10 KB


def short(target, base, entries, source_lines, everything):
    """The spots in little room: a changed number is one line, a source line is printed once."""
    found = whyline.spots([i[1:3] for i in target], [i[1:3] for i in base], registers=False)
    print(f"{len(found)} spots (original {len(target)} instructions, saga-pc's {len(base)})")
    said = None
    for tag, i1, i2, j1, j2 in found if everything else found[:MOST]:
        left, right = target[i1:i2], base[j1:j2]
        lines = []
        for i in right or base[j1:j1 + 1]:
            name, numbers = whyline.lines_at(entries, i[0])
            lines += [(name, n) for n in numbers if (name, n) not in lines and source_lines(name, n) not in ("", "?", "{", "}")]
        if lines and lines != said:
            for name, n in lines[-4:]:
                print(f"-- {Path(name.replace(chr(92), '/')).name + ':' if name else ''}{n}: {source_lines(name, n)[:150]}")
        said = lines
        if len(left) == len(right) and all(NUMBER.sub("N", " ".join(a[1:3])) == NUMBER.sub("N", " ".join(b[1:3])) for a, b in zip(left, right)):
            for a, b in zip(left, right):
                pairs = [(x, y) for x, y in zip(NUMBER.findall(a[2]), NUMBER.findall(b[2])) if x != y]
                print(f"   {a[0]:4x} {a[3]}      " + ", ".join(f"{x}, theirs {y}" for x, y in pairs))
            continue
        width = max([len(i[3]) for i in left] + [12])
        for k in range(max(len(left), len(right))):
            one = f"{left[k][0]:4x} {left[k][3]}" if k < len(left) else ""
            two = f"{right[k][0]:4x} {right[k][3]}" if k < len(right) else ""
            print(f" * {one:<{width + 5}} | {two}")
    if len(found) > MOST and not everything:
        print(f"[{len(found) - MOST} more spots: python3 tools/twindiff.py {sys.argv[1]} --all]")


def main(addr):
    path = match.ROOT / "build/sagapc-map.tsv"
    if not path.exists():
        sys.exit("no build/sagapc-map.tsv: run tools/twinmap.py once")
    row = next((l.split("\t") for l in path.read_text().splitlines()[1:] if l.startswith(f"{addr:08x}\t")), None)
    if not row or len(row) < 9:
        sys.exit("no twin")
    src, name = SAGA / row[7], row[8]
    with tempfile.TemporaryDirectory(dir=match.ROOT / "build") as t:
        obj, cod = compiled(src, Path(t))
        if not obj.exists():
            sys.exit(f"{row[7]} does not compile here")
        code, relocs = match.functions_in_obj(obj)[name]
        entries = whyline.parse_listing(cod.read_text(errors="replace"), whyline.linker_name(obj, name))
    target, base, exact = diffclass.Original().sides(addr, code, relocs)
    if exact:
        print("none: it compiles to the original's exact bytes")
        return
    index, cache = {str(p).lower(): p for p in (SAGA / "src").rglob("*") if p.is_file()}, {}

    def source_lines(file, line):
        path = src if file is None else index.get(re.sub(r"^[a-zA-Z]:", "", file.replace("\\", "/")).lower())
        if path is None:
            return "?"
        lines = cache.setdefault(path, path.read_text(errors="replace").splitlines())
        return lines[line - 1].strip() if 0 < line <= len(lines) else "?"

    short(target, base, entries, source_lines, "--all" in sys.argv)


if __name__ == "__main__":
    main(int(sys.argv[1], 16))

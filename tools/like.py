#!/usr/bin/env python3
"""Matched functions that have the original's instructions at a spot where a stub differs.

    tools/like.py ADDR [--spots N]    the first N differing spots (default 4)

For each spot: the longest run of the original's instructions around it that some
matched function has too (registers renamed alike, offsets and addresses free),
and the source lines that made it there. Copy that way of writing it.
"""
import argparse
import bisect
import pickle
import re
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import diffclass  # noqa: E402
import match  # noqa: E402
import whyline  # noqa: E402

INDEX = match.BUILD / "like.pkl"
REG = re.compile(r"\b(e?(?:ax|bx|cx|dx|si|di|bp)|[abcd][lh])\b")
NUMBER = re.compile(r"0x[0-9a-f]+|\b\d+\b")
FAMILY = {"si": "si", "di": "di", "bp": "bp"}
LONGEST = 14
HITS = 3


def shape(mnemonic, operands):
    """The instruction without its registers' names, offsets and addresses; small immediates stay."""
    if mnemonic.startswith("j") or mnemonic == "call":
        return mnemonic
    parts = re.split(r"(\[[^\]]*\])", operands)
    for i, part in enumerate(parts):
        if i % 2:  # a memory operand: is there a scale, an index, an offset?
            part = re.sub(r"\*([248])", r"*x\1", part.replace(" ", ""))
            parts[i] = NUMBER.sub("N", part).replace("-", "+")
        else:
            parts[i] = NUMBER.sub(lambda m: m[0] if int(m[0], 0) < 0x100 else "N", part)
    return mnemonic + " " + REG.sub(lambda m: f"r{len(m[0]) if m[0][-1] not in 'lh' else 1}", "".join(parts))


def registers(instructions):
    """Which registers are the same one, whatever their names: numbered as they come up."""
    seen = {}
    return tuple(seen.setdefault(r[-2:] if r[-1] not in "lh" else r[0] + "x", len(seen))
                 for m, o in instructions if m != "call" for r in REG.findall(o))


def index(original):
    """{addr: its shapes, one character each}, and the characters. The original never changes, so it is kept."""
    if INDEX.exists():
        return pickle.loads(INDEX.read_bytes())
    chars, out = {}, {}
    for addr, size in original.sizes.items():
        if size:
            raw = original.pe.get_data(addr - original.base, size).rstrip(diffclass.PAD)
            out[addr] = "".join(chr(chars.setdefault(shape(m, o), 0x100 + len(chars)) + (0x800 if len(chars) > 0xd000 else 0))
                                for _, _, m, o in match.MD.disasm_lite(raw, addr))
    INDEX.write_bytes(pickle.dumps((chars, out)))
    return chars, out


class Search:
    def __init__(self, addr, src):
        self.original, self.addr, self.src = diffclass.Original(), addr, src
        self.chars, self.code = index(self.original)
        self.where = {a: f for f in sorted(match.SRC.rglob("*")) if f.suffix in (".c", ".cpp")
                      for a in map(lambda m: int(m, 16), re.findall(r"^// FUNCTION: LEGOBATMAN 0x([0-9a-f]{8})",
                                                                   f.read_text(encoding="latin-1"), re.M))}
        self.addrs = sorted(a for a in self.where if a in self.code and a != addr)
        self.starts, text = [], []
        at = 0
        for a in self.addrs:
            self.starts.append(at)
            text.append(self.code[a])
            at += len(self.code[a]) + 1
        self.text = "\0".join(text)

    def hits(self, window):
        """[(addr, index of the first instruction)] with the same shapes and the same register pattern."""
        want = "".join(chr(self.chars.get(shape(*i), 0xffff)) for i in window)
        pattern, out, at = registers(window), [], self.text.find(want)
        tried = 0
        while at >= 0 and len(out) < 40 and tried < 4000:
            tried += 1
            k = bisect.bisect_right(self.starts, at) - 1
            a, i = self.addrs[k], at - self.starts[k]
            if registers(self.instructions(a)[i:i + len(window)]) == pattern:
                out.append((a, i))
            at = self.text.find(want, at + 1)
        return out

    def instructions(self, addr):
        return [i[1:3] for i in self.original.target(addr, self.original.size(addr))[1]]

    def around(self, target, i1, i2):
        """(from, to, hits) for the longest window over target[i1:i2] that is found."""
        a, b = max(0, i1 - 1), min(len(target), max(i2, i1 + 1) + 1)
        best = None
        got = self.hits(target[a:b])
        while got:
            best = (a, b, got)
            if b - a >= LONGEST:
                break
            wider = []
            if a > 0:
                wider.append((a - 1, b))
            if b < len(target):
                wider.append((a, b + 1))
            tries = [(x, y, self.hits(target[x:y])) for x, y in wider]
            a, b, got = max(tries, key=lambda t: len(t[2]), default=(a, b, []))
        return best

    def lines(self, addr, first, last):
        """The source lines behind those instructions of a matched function."""
        src = self.where[addr]
        name = next(n for a, n in match.annotations(src) if a == addr)
        (match.ROOT / "build/like").mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=match.ROOT / "build/like") as tmp:  # others look at this source too
            whyline.OUT = Path(tmp)
            obj, listing = whyline.compile_listing(src)
            _, key = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))
            entries = whyline.parse_listing(listing.read_text(errors="replace"), whyline.linker_name(obj, key))
        offsets = [i[0] for i in self.original.target(addr, self.original.size(addr))[1][first:last]]
        numbers = sorted({n for o in offsets for f, ns in [whyline.lines_at(entries, o)]
                          if f is None or f.replace("\\", "/").lower().endswith("/" + src.name.lower()) for n in ns})
        text = src.read_text(encoding="latin-1").splitlines()
        return [f"{n}: {text[n - 1].strip()}" for n in numbers if 0 < n <= len(text)]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("addr", type=lambda s: int(s, 16))
    parser.add_argument("--spots", type=int, default=4)
    args = parser.parse_args()
    src, addr, name, _ = diffclass.targets([f"{args.addr:#010x}"])[0]
    search = Search(addr, src)
    (code, relocs), _ = match.find(match.functions_in_obj(match.compile_tu(src)), name, match.SIG.get((src, addr)))
    target, base, exact = search.original.sides(addr, code, relocs)
    if exact:
        return print("exact")
    offsets, target, base = [i[0] for i in target], [i[1:3] for i in target], [i[1:3] for i in base]
    found = whyline.spots(target, base)
    found.sort(key=lambda s: s[0] == "regstack")
    for tag, i1, i2, j1, j2 in found[:args.spots]:
        print(f"== original +{offsets[min(i1, len(offsets) - 1)]:#x} ({tag})")
        if tag == "regstack" and registers(target[i1:i2 + 1]) == registers(base[j1:j2 + 1]):
            i1, j1 = max(0, i1 - 2), max(0, j1 - 2)
        got = search.around(target, i1, i2)
        if not got or got[1] - got[0] < 3:
            print("  no matched function has these instructions")
            continue
        a, b, hits = got
        print("  " + "; ".join(" ".join(i) for i in target[a:b]).replace("dword ptr ", ""))
        hits.sort(key=lambda h: (search.where[h[0]] != src, len(search.code[h[0]])))
        print(f"  {b - a} instructions, also in {len({h[0] for h in hits})} matched functions:")
        for at, first in list({h[0]: h for h in hits}.values())[:HITS]:
            print(f"  {at:#010x} {search.where[at].relative_to(match.ROOT)}")
            for line in search.lines(at, first, first + b - a)[:8]:
                print(f"      {line}")


if __name__ == "__main__":
    main()

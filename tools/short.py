#!/usr/bin/env python3
"""Compact disasm.py listings: same instructions, no raw bytes, addresses only
where a jump lands. Sizes: `[x]` dword, `w[x]` word, `b[x]` byte, `q[x]` qword.

    tools/short.py 0x5c8fd0 [0x...]
"""
import re
import subprocess
import sys
from pathlib import Path

LINE = re.compile(r"([0-9a-f]{8})  [0-9a-f]+ +(\S.*)")
text = subprocess.run([sys.executable, Path(__file__).with_name("disasm.py"), *sys.argv[1:]],
                      check=True, capture_output=True, text=True).stdout
rows = [(LINE.fullmatch(l), l) for l in text.splitlines()]
targets = {int(t, 16) for m, _ in rows if m for t in re.findall(r"^j\w+ 0x([0-9a-f]+)", m[2])}
targets |= {int(t, 16) for m, l in rows if not m and l.startswith("table") for t in re.findall(r"0x([0-9a-f]+): ", l)}
ended = False  # code after a jmp or ret is reached by a jump table or not at all
for m, line in rows:
    if not m:
        print(line)
        continue
    code = re.sub(r"\bdword ptr \[", "[", m[2])
    code = re.sub(r"\b([bwq])(?:yte|ord|word) ptr \[", r"\1[", code)
    code = re.sub(r" ([+*-]) (?=[^\[]*\])", r"\1", code).replace(", ", ",").rstrip()
    print(f"{m[1][2:]}: {code}" if int(m[1], 16) in targets or ended else f" {code}")
    ended = code.startswith(("jmp", "ret"))

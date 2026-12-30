#!/usr/bin/env python3
"""The shared decomp tools for this repository: tools/decomp.py TOOL ARGUMENTS...

    tools/decomp.py whyline 0x0041de50       # address or name of a // FUNCTION: or // STUB:
    tools/decomp.py symbols                  # the comments' names and addresses as build/symbols.csv; --check, --problems
    SYMBOLS=build/symbols.csv make check     # the same check, from that file instead of the comments (make match too)
    tools/decomp.py results                  # matching.json and the README's numbers (needs the exe; make refresh runs it)
    tools/decomp.py TOOL --help

The tools are in the submodule tools/decomp-tools. Lb1 is all they have to know about this repository. The scripts
beside this one get them with `import decomp` first, then `from vc8 import ...` or `from annotated import ...`.
"""
import csv
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import match  # noqa: E402  (puts the shared tools on the path)
import progress  # noqa: E402
import annotated  # noqa: E402
from annotated import game  # noqa: E402
from vc8 import project  # noqa: E402


class Lb1(game.Game):
    helpers = {0x73c990: "__ftol2_sse", 0x73ca3b: "@__security_check_cookie@4", 0x73cb80: "_memset", 0x73cc00: "__allshl"}
    notes = progress.NOTES
    # ghidra's dump also names library code; without one, the committed game list
    listings = (match.ROOT / "ghidra/LEGOBatman.exe.stats.tsv", match.ROOT / "tools/symbols/functions.tsv")
    first_build = "steam"
    function_tool = "tools/lb.py"
    executable = match.BUILD / "LEGOBatman.exe"  # what `make exe` links

    def known(self):
        sizes, names = super().known()
        if match.VERSION == "gog":
            sizes.update(match.open_exe().table.differ)
        with open(match.ROOT / "tools/symbols/pc-names.csv") as f:
            names.update((int(row["pc_addr"], 16), row["demangled"]) for row in csv.DictReader(f))
        return sizes, names

    def compiler(self, unit):
        return match.vc8_bin(unit)


GAME = Lb1()
project.setup(GAME)

if __name__ == "__main__":
    sys.exit(annotated.run(GAME))

#!/usr/bin/env python3
"""One call per step of matching a function: tools/lb.py STEP ARGUMENTS..., from any directory.

The steps are in tools/decomp-tools/annotated/func.py; --help lists them. How to work with them: docs/agents.md.
"""
import os
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "decomp-tools")]
if not (HERE / "decomp-tools/annotated/func.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")
from annotated import func  # noqa: E402

if __name__ == "__main__":
    func.run("orig/LEGOBatmanGOG.exe" if os.environ.get("LB1_VERSION") == "gog" else "orig/LEGOBatman.exe")

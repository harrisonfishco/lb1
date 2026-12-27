#!/usr/bin/env python3
"""Download what the exe needs and make vc8 does not bring, each file checked against tools/vendor.json.

    tools/vendor.py FOLDER [PART...]

FOLDER is the toolchain folder. A part that is already there and unchanged is left alone.

    nvapi    NVIDIA's nvapi.lib and its licence (MIT)
    d3dx9    Microsoft's shader compiler, two DLLs in their cabinets (100 MB to download; tools/shaders.py unpacks them)

The pins have the format of tools/decomp-tools/vc8/toolchain.json, and its setup.py does the work.
"""
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE / "decomp-tools"))
from vc8 import setup  # noqa: E402  (needs the path above)

if __name__ == "__main__":
    setup.__doc__ = __doc__
    setup.PINS = HERE / "vendor.json"
    setup.DEFAULT = tuple(setup.pins())
    setup.main()

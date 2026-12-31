#!/usr/bin/env python3
"""Compile src/ and compare each function's bytes with the original.

    tools/match.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]
    (a diff's listing cuts long runs of identical instructions; -v prints all)
    (ADDR with or without 0x; NAME = function name. Colour unless piped or NO_COLOR.)

config/symbols.csv says which address each function has:

    0x0058b6b0,?SetUnk0095d230@@YAHH@Z,16,,gameapi/unk_0058b6b0.cpp

Each TU is compiled with the VC8 flag set (cflags() below) under wibo into
build/, on all cores, and reused until something it was built from changes
(compile_tu). The function is located in the .obj by its symbol, its bytes
are compared against orig/LEGOBatman.exe at that address, with the 4
bytes at every relocation masked (the .obj does not know final addresses). What the
mask hides is then checked for each function whose bytes match
(tools/reloccheck.py): a wrong global or callee is a DIFF too. That needs the
object of every file, so it is left out, and said so, until a full run built them.
Exit code is the number of mismatching functions.
The exe is that of the GOG release (orig/checksum.sha1).
"""
import csv
import hashlib
import os
import sys
from pathlib import Path

import pefile

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE / "decomp-tools")]
if not (HERE / "decomp-tools/vc8/coff.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

ROOT = HERE.parent
SRC = ROOT / "src"
BUILD = ROOT / "build"
EXE = Path(os.environ.get("EXE") or Path(os.environ.get("ORIG") or ROOT / "orig") / "LEGOBatman.exe")
VERSION = "gog"  # the release the exe is from
LABEL = ""
VC8 = Path(os.environ.get("VC8", ROOT / "toolchain/msvc8"))
WINSDK6 = Path(os.environ.get("WINSDK6", ROOT / "toolchain/msvc8/PlatformSDK"))
DXSDK = Path(os.environ.get("DXSDK", ROOT / "toolchain/dxsdk"))
MODULE = "LEGOBATMAN"
FUNCTIONS, ENDS = ROOT / "tools/symbols/functions.tsv", ROOT / "tools/symbols/manifest.tsv"
COMPLETE = True  # every function is matched: code that none has is an error

# The starting flag set (docs/toolchain.md). /Gy only changes packaging: one
# COMDAT section per function, so each function's size is exact.
CFLAGS = ["/nologo", "/c", "/O2", "/Oy", "/GS", "/EHsc", "/MT", "/Gd", "/Gy", "/Z7",
          "/D_WIN32_WINNT=0x0501"]  # Windows XP: the headers hide its newer functions otherwise

# Per-TU exceptions, proven by matching: the libvorbis core library was built
# with /GS- (29 alloca/array functions match only that way); libvorbisfile
# (vorbisfile.c, its own library upstream) and libogg use the game's flags.
NO_GS = [("lib/libvorbis/lib", {"vorbisfile.c"})]
# Per-TU compiler exception, proven by matching: this file is exact only with
# VC8 RTM (cl/c2 14.00.50727.42). SP1 writes `lea eax, [ebx+1]` for a
# `mov eax, 1` in 0x00532140.
RTM_SRCS = ("batman/pc/unk_00531fd0.cpp",)

# Files the original compiled with /Od, seen from the order of their functions:
# with /O2 VC8 sorts a file's functions by their calls, even where a pragma
# turns the optimiser off. The first left out /Gy too, which only the exe's
# layout needs.
UNOPTIMISED = ("batman/job_occlusion.cpp", "nu2api/nustream/nustreamprocessmanager_unk.cpp",
               "nu2api/nustream/pc/nustreamprocessmanager_pc_unk.cpp", "nu2api/nustream/nustreamprocessjob_unk.cpp",
               "nu2api/nustream/nustreamprocessjob_api_unk.cpp")


def vc8_bin(src):
    """The bin/ of the compiler that builds src; msvc8-rtm/ sits beside VC8."""
    rtm = Path(src).resolve() in [(SRC / f).resolve() for f in RTM_SRCS]
    return (VC8.parent / "msvc8-rtm" if rtm else VC8) / "bin"


def cflags(src):
    """The flag set for one TU (C has no /EHsc; see NO_GS), and the SDKs' headers."""
    src = Path(src).resolve()
    f = [x for x in CFLAGS if not (src.suffix == ".c" and x == "/EHsc")]
    for d, keep in NO_GS:
        if (SRC / d).resolve() in src.parents and src.name not in keep:
            f = ["/GS-" if x == "/GS" else x for x in f]
    if src in [(SRC / u).resolve() for u in UNOPTIMISED]:
        f = ["/Od" if x == "/O2" else x for x in f]
    return f + [f"/IZ:{d}" for d in (
        VC8 / "include", DXSDK / "Include", WINSDK6 / "Include")]


def open_exe():
    """The exe the build is compared with, as a pefile.PE."""
    known = (ROOT / "orig/checksum.sha1").read_text().split()[0]
    if not EXE.is_file() or hashlib.sha1(EXE.read_bytes()).hexdigest() != known:
        die(f"{EXE} is missing or is not GOG's LEGOBatman.exe (orig/checksum.sha1)")
    return pefile.PE(str(EXE), fast_load=True)  # a full parse counts every byte of the exe


def game_names():
    """{address: Mac name}"""
    with open(ROOT / "tools/symbols/pc-names.csv") as f:
        return {int(r["pc_addr"], 16): r["demangled"].split("(")[0].lstrip("_") for r in csv.DictReader(f)}


def corrected(sizes):
    pass


def also_wrong(pe, addr, code, relocs):
    return []


sys.modules.setdefault("match", sys.modules[__name__])  # one copy for both, also as a command
from annotated.matching import *  # noqa: E402,F403

if __name__ == "__main__":
    run()  # noqa: F405

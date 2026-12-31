#!/usr/bin/env python3
"""Check what a byte compare masks: every relocation in a matched function.

    tools/reloccheck.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]

A byte compare masks the 4 bytes at each relocation, so a function that loads
the wrong global, calls the wrong function, writes a struct field at the wrong
offset (the offset is in the masked addend) or uses the wrong float constant
still "matches". This resolves each relocation of every function and checks
the original's operand against it (tools/match.py runs the same check):

  - a function: by its mangled name's row in config/symbols.csv (overloads
    can't be confused)
  - a global: by its row; the same file's own (file.cpp:symbol) wins, and a
    symbol this object defines as a static (header statics: one copy per TU) or
    a function-local static is only looked up in its own file. With no row, a
    name that carries its address (g_unk029f08a0) says where it is
  - a label in the function's own section (jump tables, case labels)
  - __real@<hex> float/double constants: the original's operand must point
    at those bytes
  - string literals (??_C@..., $SG...): the same bytes up to the NUL; our
    __FILE__ strings are skipped (the build path is never TT's)

With the exe, the initial value of every variable a matched function refers to
is compared too, at the address its operand has, so a file static or a global
without a row is covered (Checker.initial): the bytes the debug info says
the variable has, .bss being zeros, and for each pointer in it the string,
function or variable it points at. A variable a dynamic initializer fills is
only compared where ours is not zero.

For a resolved target the original's dword must be target + addend (DIR32)
or target + addend - (site + 4) (REL32), after following the original link's
incremental-link thunks. Anything unresolved counts as unverified.
Exit code = number of bad relocations (capped at 255).

The checking is independent of where the original's operands come from: here
they are read from the exe (Exe); tools/manifest.py verify, which runs with no
exe, feeds the same checks from the manifest's recorded operands and the
hashes in tools/symbols/consts.tsv (docs/manifest.md).
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402,F401  (puts the shared tools on the path)
import progress  # noqa: E402

ILT_LO, ILT_HI = progress.THUNKS
# The statically linked library functions (CRT, D3DX, nvapi) our code calls,
# which src/ annotates nowhere: where the exe has them. __exit is C's _exit,
# _exit C's exit.
CRT = {"__ftol2": 0x73c996, "__ftol2_sse": 0x73c960, "__CIsqrt": 0x7424e0, "__CIlog": 0x742340,
       "__CIexp": 0x74248c, "__exit": 0x73ec41, "_exit": 0x73ec30, "_malloc": 0x7410d2, "_free": 0x740f1b,
       "??2@YAPAXI@Z": 0x73e0c5, "??3@YAXPAX@Z": 0x73d29a, "??_U@YAPAXI@Z": 0x743636, "??_V@YAXPAX@Z": 0x743641, "_wcsstr": 0x73d6ad,
       "_memset": 0x73cb50, "_ceil": 0x73cbf0, "_sprintf": 0x73cd3b, "_fread": 0x73dab0, "_remove": 0x743144,
       "__invalid_parameter_noinfo": 0x743628,
       "??0exception@std@@QAE@XZ": 0x743249, "??0exception@std@@QAE@ABV01@@Z": 0x7432c0,
       "??1exception@std@@UAE@XZ": 0x74336e,
       "?_Xlen@_String_base@std@@SAXXZ": 0x769f82, "?_Xran@_String_base@std@@SAXXZ": 0x769fc1,
       "_D3DXCreateTextureFromFileInMemory@16": 0x76a076, "_D3DXCreateCubeTextureFromFileInMemory@16": 0x76a094,
       "_D3DXMatrixMultiply@12": 0x76a0a6, "_D3DXCreateEffectCompiler@28": 0x76a0ac, "_D3DXCreateBuffer@8": 0x76a0b2,
       "_D3DXMatrixLookAtLH@16": 0x76a0b8,
       "_NvAPI_Initialize": 0x53247a, "_NvAPI_GetErrorMessage": 0x5324fa, "_NvAPI_GetDisplayDriverVersion": 0x532506,
       "_NvAPI_EnumPhysicalGPUs": 0x532518, "_NvAPI_EnumLogicalGPUs": 0x53251e}

sys.modules.setdefault("reloccheck", sys.modules[__name__])  # one copy for both, also as a command
from annotated.relocations import *  # noqa: E402,F403

if __name__ == "__main__":
    run()  # noqa: F405

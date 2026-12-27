#!/usr/bin/env python3
"""Check what a byte compare masks: every relocation in a matched function.

    tools/reloccheck.py [-v] [ADDR|NAME ...] [src/path/file.cpp ...]

A byte compare masks the 4 bytes at each relocation, so a function that loads
the wrong global, calls the wrong function, writes a struct field at the wrong
offset (the offset is in the masked addend) or uses the wrong float constant
still "matches". This resolves each relocation of every // FUNCTION and checks
the original's operand against it (tools/match.py runs the same check):

  - a function: by exact mangled name, from the TU that defines its
    // FUNCTION or // SYNTHETIC (overloads can't be confused); a STUB, which
    isn't compiled, by name when that name is unique
  - a global: by its // GLOBAL; the same file's annotation wins, and a symbol
    this object defines as a static (header statics: one copy per TU) or a
    function-local static is only looked up in its own file. With no // GLOBAL,
    a name that carries its address (g_unk029f18a0) says where it is
  - a label in the function's own section (jump tables, case labels)
  - __real@<hex> float/double constants: the original's operand must point
    at those bytes
  - string literals (??_C@..., $SG...): the same bytes up to the NUL; our
    __FILE__ strings are skipped (the build path is never TT's)

With the exe, the initial value of every variable a matched function refers to
is compared too, at the address its operand has, so a file static or a global
without // GLOBAL is covered (Checker.initial): the bytes the debug info says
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
# which src/ annotates nowhere: where Steam's exe has them (its CRT is newer
# than the toolchain's libraries; GOG's addresses come through gog.py). __exit
# is C's _exit, _exit C's exit.
CRT = {"__ftol2": 0x73c9c6, "__ftol2_sse": 0x73c990, "__CIsqrt": 0x742510, "__CIlog": 0x742370,
       "__CIexp": 0x7424bc, "__exit": 0x73ec71, "_exit": 0x73ec60, "_malloc": 0x741102, "_free": 0x740f4b,
       "??2@YAPAXI@Z": 0x73e0f5, "??3@YAXPAX@Z": 0x73d2ca, "??_U@YAPAXI@Z": 0x743666, "??_V@YAXPAX@Z": 0x743671, "_wcsstr": 0x73d6dd,
       "_memset": 0x73cb80, "_ceil": 0x73cc20, "_sprintf": 0x73cd6b, "_fread": 0x73dae0, "_remove": 0x743174,
       "__invalid_parameter_noinfo": 0x743658,
       "??0exception@std@@QAE@XZ": 0x743279, "??0exception@std@@QAE@ABV01@@Z": 0x7432f0,
       "??1exception@std@@UAE@XZ": 0x74339e,
       "?_Xlen@_String_base@std@@SAXXZ": 0x76a052, "?_Xran@_String_base@std@@SAXXZ": 0x76a091,
       "_D3DXCreateTextureFromFileInMemory@16": 0x76a146, "_D3DXCreateCubeTextureFromFileInMemory@16": 0x76a164,
       "_D3DXMatrixMultiply@12": 0x76a176, "_D3DXCreateEffectCompiler@28": 0x76a17c, "_D3DXCreateBuffer@8": 0x76a182,
       "_D3DXMatrixLookAtLH@16": 0x76a188,
       "_NvAPI_Initialize": 0x53249a, "_NvAPI_GetErrorMessage": 0x53251a, "_NvAPI_GetDisplayDriverVersion": 0x532526,
       "_NvAPI_EnumPhysicalGPUs": 0x532538, "_NvAPI_EnumLogicalGPUs": 0x53253e}

sys.modules.setdefault("reloccheck", sys.modules[__name__])  # one copy for both, also as a command
from annotated.relocations import *  # noqa: E402,F403

if __name__ == "__main__":
    run()  # noqa: F405

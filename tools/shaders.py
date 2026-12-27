#!/usr/bin/env python3
"""Compile the game's Direct3D 9 shaders with Microsoft's compiler of the time.

    tools/shaders.py                compile them all into build/exe-shaders.obj, which make exe links
    tools/shaders.py check [ADDR]   and compare each one's bytes with the original exe's

The game has its shaders as tables of compiled code. Their sources are src/nu2api/nu3d/shaders/*.hlsl, where one line
per table says how it is made, in the way of fxc, the SDK's command line compiler:

    // GLOBAL: LEGOBATMAN 0x00873120 g_unk00873120 vs_1_1 fullscreen_vx /Gpp /DNAME=VALUE

That is the table's address and C++ name, the profile, the entry point and the options: /DNAME=VALUE defines a macro,
the others are in FLAGS. A line with STUB in place of GLOBAL is a shader that does the same but is not made of the
original's bytes yet. The compiler is d3dx9_35.dll (make vendor), which hands ps_1_x to d3dx9_31.dll with /LD.
"""
import re
import shutil
import struct
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import match  # noqa: E402  (puts the shared tools on the path)

SHADERS = match.SRC / "nu2api/nu3d/shaders"
HOST = HERE / "exe/hlsl.cpp"
CABS = [match.VC8.parent / "d3dx9" / name for name in ("AUG2007_d3dx9_35_x86.cab", "OCT2006_d3dx9_31_x86.cab")]
FLAGS = {"/Zi": 0x1, "/Gpp": 0x20, "/Gfp": 0x400, "/LD": 0x10000}
ENTRY = re.compile(r"^// (?:GLOBAL|STUB): LEGOBATMAN 0x([0-9a-f]{8}) (\w+) (\w+) (\w+)(.*)$", re.M)


def entries():
    """[(address, name, source file, profile, entry point, options)] by address."""
    return sorted((int(va, 16), name, src, profile, entry, options.split())
                  for src in SHADERS.glob("*.hlsl")
                  for va, name, profile, entry, options in ENTRY.findall(src.read_text()))


def host(folder):
    """The program that calls the compiler, with the DLLs beside it."""
    exe, obj = folder / "hlsl.exe", folder / "hlsl.obj"
    if exe.is_file() and exe.stat().st_mtime > HOST.stat().st_mtime:
        return exe
    seven = shutil.which("7zz") or shutil.which("7z") or sys.exit("shaders.py: 7-Zip is needed")
    for cab in CABS:
        if not cab.is_file():
            sys.exit(f"shaders.py: no {cab}: make vendor")
        subprocess.run([seven, "e", "-y", f"-o{folder}", cab, "*.dll"], check=True, stdout=subprocess.DEVNULL)
    run = match.cl(HOST, f"/FoZ:{obj}")
    if not run.returncode:
        run = subprocess.run(["wibo", match.VC8 / "bin/link.exe", "/nologo", f"/out:Z:{exe}", f"Z:{obj}",
                              f"/libpath:Z:{match.VC8 / 'lib'}", f"/libpath:Z:{match.WINSDK6 / 'Lib'}"],
                             capture_output=True, text=True)
    if run.returncode:
        sys.exit(f"shaders.py: {HOST} does not build:\n{run.stdout}")
    return exe


def compiled():
    """[(address, name, bytes)] of every shader in src/."""
    folder = match.BUILD / "shaders"
    folder.mkdir(parents=True, exist_ok=True)
    out, jobs = [], []
    for va, name, src, profile, entry, options in entries():
        output = folder / f"{name}.bin"
        output.unlink(missing_ok=True)
        macros = [option[2:] for option in options if option.startswith("/D")]
        flags = sum(FLAGS[option] for option in options if not option.startswith("/D"))
        jobs.append("\t".join([f"Z:{src}", entry, profile, str(flags), f"Z:{output}", *macros]))
        out.append((va, name, output))
    (folder / "jobs.txt").write_text("\n".join(jobs) + "\n")
    run = subprocess.run(["wibo", host(folder), f"Z:{folder / 'jobs.txt'}"], capture_output=True, text=True)
    if run.returncode:
        sys.exit(f"shaders.py: {run.stdout or run.stderr}")
    return [(va, name, output.read_bytes()) for va, name, output in out]


def build():
    """The object file with every table."""
    source, obj = match.BUILD / "shaders/tables.cpp", match.BUILD / "exe-shaders.obj"
    tables = compiled()
    source.write_text("".join(
        f"unsigned int {name}[] = {{{','.join(map(str, struct.unpack(f'<{len(code) // 4}I', code)))}}};\n"
        for _, name, code in tables))
    run = match.cl(source, f"/FoZ:{obj}")
    if run.returncode:
        sys.exit(f"shaders.py: {source} does not compile:\n{run.stdout}")
    return obj


def check(only):
    """How many shaders are not the original's."""
    pe, wrong, tables = match.open_exe(), 0, compiled()
    stubs = {int(va, 16) for src in SHADERS.glob("*.hlsl")
             for va in re.findall(r"^// STUB: LEGOBATMAN 0x(\w+)", src.read_text(), re.M)}
    for va, name, code in tables:
        original = pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, len(code))
        if original != code and only in (None, va) and (only or va not in stubs):
            at = next(i for i, (a, b) in enumerate(zip(original, code)) if a != b)
            print(f"DIFF {va:#010x} {name}: {len(code)} bytes, not the original's from byte {at} on")
            wrong += 1
    print(f"{len(tables)} shaders, {wrong} differ; {len(stubs)} known to (STUB)")
    return wrong


if __name__ == "__main__":
    if sys.argv[1:2] == ["check"]:
        sys.exit(bool(check(int(sys.argv[2], 16) if sys.argv[2:] else None)))
    if sys.argv[1:]:
        sys.exit(__doc__)
    print(build())

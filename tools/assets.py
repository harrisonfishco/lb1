#!/usr/bin/env python3
"""Take the art and text that the game carries inside its exe out of your copy, for make exe.

    tools/assets.py     write them all into build/exe-assets.obj, which make exe links

These are game data, like the .DAT files: pictures, a font, the source text of the game's shader builder. They can't be
in this repository, so they come from orig/LEGOBatman.exe, each checked against its SHA-256. No code is taken.
"""
import hashlib
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402  (puts the shared tools on the path)

# (address, type and name in src/, size, SHA-256)
ASSETS = [
    (0x0094b320, "unsigned char g_mouseCursorBits", 4224,
     "3b0bdf4a70853008fd70c22fdbeced85426e868816cee56821d2e43f0e390785"),  # DDS, the mouse pointer
    (0x00969100, "char g_unk00969100", 198796,
     "a18c0fe829649a4b7d7d69381df645f2788d46af0f659619be2cfe6518245757"),  # what every material's shader is built from
    (0x0099e830, "unsigned char g_nutex_unresolved_bits", 8328,
     "444511a519c6b0169f8b406307604f5d0bcbe3f226a39958fb6d090af83c7208"),  # DDS, shown for a missing texture
    (0x009a0a80, "unsigned char g_unk009a0a80", 824,
     "05714a40d109da7e2183fa14a6109110bf3852859cb19e8c971cc7137014f99a"),  # DDS, noise
    (0x009a1490, "char g_unk009a1490", 18736,
     "3ff3abe3333da6de024d1928887628611e5583cc71147beac8994a95d44148ca"),  # the system font
]


def build():
    """The object file with every asset."""
    folder, obj = match.BUILD / "assets", match.BUILD / "exe-assets.obj"
    folder.mkdir(parents=True, exist_ok=True)
    pe, source = match.open_exe(), folder / "assets.cpp"
    out = []
    for va, declaration, size, digest in ASSETS:
        data = pe.get_data(va - pe.OPTIONAL_HEADER.ImageBase, size)
        if (found := hashlib.sha256(data).hexdigest()) != digest:
            sys.exit(f"assets.py: {declaration} at {va:#010x} of {match.EXE} is {found}, not {digest}")
        values = struct.unpack(f"<{size}{'B' if declaration.startswith('unsigned') else 'b'}", data)
        out.append(f"{declaration}[] = {{{','.join(map(str, values))}}};\n")
    text = "".join(out)
    if obj.is_file() and source.is_file() and source.read_text() == text:
        return obj
    source.write_text(text)
    obj.unlink(missing_ok=True)
    run = match.cl(source, f"/FoZ:{obj}")
    if run.returncode:
        sys.exit(f"assets.py: {source} does not compile:\n{run.stdout}")
    return obj


if __name__ == "__main__":
    if sys.argv[1:]:
        sys.exit(__doc__)
    print(build())

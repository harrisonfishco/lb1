#!/usr/bin/env python3
"""Link src/ and the vendors' libraries into LEGOBatman.exe.

    tools/exe.py             (make exe)

The code is the objects that make match compiles, the game's shaders (tools/shaders.py) and tools/exe/. The libraries
come from the toolchain (make vc8, make vendor); that of Bink is made here from the names in tools/exe/binkw32.txt.
Of orig/ only the art and text of tools/assets.py is used. It is not the original's layout: VC8's linker places
everything itself.

Next to the exe, whether it linked or not:

    exe-link.txt    every symbol that is missing or defined twice, by kind, and the objects it is about
    exe-dups.txt    every symbol that several objects define. A linker keeps one of them. For inline functions it does
                    so without a word, even when they differ.
"""
import re
import struct
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import match  # noqa: E402  (puts the shared tools on the path)
import reloccheck  # noqa: E402
import assets  # noqa: E402
import shaders  # noqa: E402
from annotated import linkstat, symbols  # noqa: E402
from vc8 import coff  # noqa: E402

BINK = HERE / "exe/binkw32.txt"
NVIDIA = HERE / "exe/nvidia.cpp"
NVAPI = match.VC8.parent / "nvapi/x86/nvapi.lib"
LIBPATH = (match.VC8 / "lib", match.DXSDK / "Lib/x86", match.WINSDK6 / "Lib")
# libcmt.lib and oldnames.lib are not here: the objects ask for them (/MT)
LIBS = ("kernel32 user32 gdi32 advapi32 shell32 ole32 oleaut32 uuid winmm ws2_32 "
        "wbemuuid d3d9 d3dx9 dxerr9 dsound dinput8 xinput dxguid").split()
FLAGS = ("/nologo /machine:x86 /subsystem:windows /base:0x400000 /fixed /incremental:no /manifest:no "
         "/opt:noref /opt:noicf").split()
# ResetPlayer (src/batman/unk_0041d1c0.cpp) only matches when it calls its file's copy by another name, FUN_006f5590
# (src/nu2api/nu3d/unk_006f3b70.cpp) only when it writes the current shader by another name
ALIASES = {"?FUN_0041d1e0@@YAMH@Z": "?NuSinApprox@@YAMH@Z",
           "?g_unk029dcbec@@3PAXA": "?g_nutex_029dcbec@@3PAXA"}

I386 = 0x14C  # IMAGE_FILE_MACHINE_I386
EXTERNAL = 2
NODUPLICATES = 1  # how a COMDAT says that a second one is an error
# the only thing two of these can differ in is their name
LITERAL = ("??_C@", "__real@", "__xmm@")
# labels that the compiler numbers per file
LABEL = re.compile(r"^\$?(LN|L|T|SG|S)\d+$")

UNDEFINED = re.compile(r"^(\S+?)(?:\((\S+)\))? : error LNK20(?:01|19): unresolved external symbol "
                       r"(?:\".*?\" \((\S+)\)|(\S+))(?: referenced in function .*)?$")
TWICE = re.compile(r"^(\S+?)(?:\((\S+)\))? : error LNK2005: (?:\".*\" \((\S+)\)|(\S+)) already defined in (\S+)$")
TOTAL = re.compile(r"LNK11(?:20|69): ")


def bink_names():
    return [line for line in BINK.read_text().split("\n") if line and not line.startswith("#")]


def tool(*args):
    """Run VC8's link.exe and give what it says."""
    run = subprocess.run(["wibo", match.VC8 / "bin/link.exe", *args], capture_output=True)
    return run.returncode, run.stdout.decode("latin-1").replace("\r", "")


def bink_library(out):
    """The import library of binkw32.dll.

    The DLL exports its names with the leading underscore. LIB takes the names of a .def without it and notes in each
    import "the export is the symbol less its underscore" (name type 2); here the export is the symbol itself (1)."""
    definition = out.with_suffix(".def")
    definition.write_text("LIBRARY binkw32.dll\nEXPORTS\n" + "".join(f"  {name[1:]}\n" for name in bink_names()))
    code, said = tool("/lib", "/nologo", "/machine:x86", f"/def:Z:{definition}", f"/out:Z:{out}")
    if code:
        sys.exit(f"exe.py: no import library for Bink:\n{said}")
    data, header = bytearray(out.read_bytes()), struct.pack("<4H", 0, 0xFFFF, 0, I386)
    at, found = data.find(header), 0
    while at >= 0:
        kind = struct.unpack_from("<H", data, at + 18)[0]
        struct.pack_into("<H", data, at + 18, kind & ~0x1C | 1 << 2)
        at, found = data.find(header, at + 20), found + 1
    if found != len(bink_names()):
        sys.exit(f"exe.py: {out} has {found} imports, not {len(bink_names())}")
    out.write_bytes(data)
    return out


def compiled():
    """[(name, object file)] of everything that is compiled for the exe."""
    sources = reloccheck.sources()
    match.compile_all(sources)
    out = [(src.relative_to(match.SRC).as_posix(), match.compile_tu(src)) for src in sources]
    support = match.BUILD / "exe-nvidia.obj"
    run = match.cl(NVIDIA, f"/FoZ:{support}")
    if run.returncode:
        sys.exit(f"exe.py: {NVIDIA} does not compile:\n{run.stdout}")
    return [*out, ("tools/shaders.py", shaders.build()), ("tools/assets.py", assets.build()), (f"tools/exe/{NVIDIA.name}", support)]


def link(objects, exe):
    """(whether it linked, what the linker said)."""
    if not NVAPI.is_file():
        sys.exit(f"exe.py: no {NVAPI}: make vendor")
    files = [obj for _, obj in objects] + [NVAPI, bink_library(match.BUILD / "exe-binkw32.lib")]
    response = match.BUILD / "exe-link.rsp"
    response.write_text("\n".join([
        *FLAGS, *(f"/alternatename:{name}={real}" for name, real in ALIASES.items()),
        f'/out:"Z:{exe}"', f'/map:"Z:{exe.with_suffix(".map")}"', "/nodefaultlib:libc",
        *(f'/libpath:"Z:{path}"' for path in LIBPATH), *(f'"Z:{file}"' for file in files),
        *(f"{lib}.lib" for lib in LIBS)]))
    exe.unlink(missing_ok=True)
    code, said = tool(f"@Z:{response}")
    return not code and exe.is_file(), said


def plain(name):
    """A linker name without its types, so that two declarations of one thing compare equal."""
    name = name.removeprefix("__imp_")
    if name.startswith("?"):
        return name[1:].split("@@")[0]
    return re.sub(r"@\d+$", "", name.removeprefix("_"))


def content(section):
    """What a section holds, with its relocations by the names they go to."""
    def target(symbol):
        return symbol and ("label" if LABEL.match(symbol.name) else symbol.name)
    return section.content, tuple((r.address, r.type, target(r.symbol)) for r in section.relocations)


def definitions(objects):
    """{symbol: [(object's name, symbol of its object, its section or None)]}: what the objects define for others."""
    out = defaultdict(list)
    for unit, obj in objects:
        for s in obj.symbols:
            if s.storage_class == EXTERNAL and s.section_idx > 0:
                out[s.name].append((unit, s, obj.sections[s.section_idx - 1]))
            elif s.storage_class == EXTERNAL and s.section_idx == 0 and s.value:
                out[s.name].append((unit, s, None))
    return out


def shown(names):
    """How each name is printed: as the linker has it, and as C++."""
    readable = match.demangle(names)
    return {n: n if readable.get(n, n) == n else f"{n}   {readable[n]}" for n in names}


def duplicates(defined, refused):
    """{kind: [(symbol, [objects])]} for the symbols that several objects define, and how many are the same literal."""
    out, literals = defaultdict(list), 0
    for name, found in sorted(defined.items()):
        if len(found) < 2:
            continue
        sections = [section for _, _, section in found]
        same = None not in sections and len({content(section) for section in sections}) == 1
        if same and name.startswith(LITERAL):
            literals += 1
            continue
        what = ("function" if any(s.type == symbols.FUNCTION for _, s, _ in found)
                else "vtable" if name.startswith("??_7") else "variable")
        if name in refused:
            how = f"refused: {what}"
            if what == "function":
                inline = any(section.selection > NODUPLICATES for section in sections)
                how += ", inline in only some files" if inline else ", not inline"
            how += ", same content" if same else ", content differs"
        elif None in sections:
            sizes = {len(section.content) if section else s.value for _, s, section in found}
            how = "merged: C variable without a value" + ("" if len(sizes) == 1 else ", sizes differ")
        else:
            how = f"first one kept: inline {what}" + (", same content" if same else ", CONTENT DIFFERS")
        out[how].append((name, [unit for unit, _, _ in found]))
    return out, literals


def undefined(missing, objects, defined):
    """{kind: [(symbol, [objects that need it], where src/ has it instead)]} for {symbol: objects}.

    The addresses in src/ tell which other name is the same thing. Where a declaration has none, "no definition found"
    can still be a function that src/ has under another name."""
    names, places = defaultdict(set), defaultdict(set)
    for row in symbols.collect()[0]:
        names[row["address"]].add(row["symbol"])
        places[row["symbol"]].add(row["address"])
    alike = defaultdict(set)
    for name in defined:
        alike[plain(name)].add(name)
    static = {f"{unit}:{s.name}" for unit, obj in objects for s in obj.symbols
              if s.storage_class == symbols.STATIC and s.section_idx > 0}
    functions = {s.name for _, obj in objects for s in obj.symbols if s.type == symbols.FUNCTION}
    library = {plain(name) for name in linkstat.library_symbols()} | {plain(name) for name in bink_names()}
    out = defaultdict(list)
    for name, units in sorted(missing.items()):
        what = "function" if name in functions else "variable"
        twins = {twin for address in places[name] for twin in names[address]} - {name}
        elsewhere = sorted(twin for twin in twins if twin in defined) or sorted(alike[plain(name)] - {name})
        hidden = sorted(twin for twin in twins if twin in static)
        if elsewhere:
            kind = f"{what}, defined under another name or type"
            hint = "; ".join(f"{twin} in {defined[twin][0][0]}" for twin in elsewhere)
        elif hidden:
            kind, hint = f"{what}, static in its file", "; ".join(hidden)
        elif plain(name) in library:
            kind, hint = "library symbol, declared with another name or type", ""
        else:
            kind, hint = f"{what}, no definition found", ""
        if hint == "" and places[name]:
            hint = " ".join(f"{address:#x}" for address in sorted(places[name]))
        out[kind].append((name, units, hint))
    return out


def main():
    exe = match.BUILD / "LEGOBatman.exe"
    built = compiled()
    unit_of = {obj.name.lower(): unit for unit, obj in built}
    linked, said = link(built, exe)

    missing, twice, other = defaultdict(list), defaultdict(list), []
    for line in said.split("\n"):
        if found := UNDEFINED.match(line):
            unit = Path(found[1]).name
            missing[found[3] or found[4]].append(unit_of.get(unit.lower(), found[2] or unit))
        elif found := TWICE.match(line):
            pair = twice[found[3] or found[4]]
            for unit in (found[5], found[2] or Path(found[1]).name):
                pair.append(unit_of.get(unit.lower(), unit))
        elif " error " in line and not TOTAL.search(line):
            other.append(line)

    objects = [(unit, coff.parse(obj)) for unit, obj in built]
    defined = definitions(objects)
    lacking = undefined(missing, objects, defined) if missing else {}
    several, literals = duplicates(defined, twice)
    outside = [(name, sorted(set(units))) for name, units in sorted(twice.items()) if len(defined[name]) < 2]
    if outside:
        several["refused: also in a library"] = outside

    text = shown({name for rows in (*lacking.values(), *several.values()) for name, *_ in rows})
    report = match.BUILD / "exe-link.txt"
    with open(report, "w") as f:
        for kind, rows in sorted(lacking.items()):
            f.write(f"== undefined: {kind}: {len(rows)}\n")
            for name, units, hint in rows:
                f.write(f"{text[name]}\n" + (f"    is {hint}\n" if hint else ""))
                f.write(f"    needed by {', '.join(sorted(set(units)))}\n")
        for kind, rows in sorted(several.items()):
            if kind.startswith("refused"):
                f.write(f"== defined twice: {kind.removeprefix('refused: ')}: {len(rows)}\n")
                f.writelines(f"{text[name]}\n    in {', '.join(units)}\n" for name, units in rows)
        f.write(f"== what the linker said\n{said}")
    with open(match.BUILD / "exe-dups.txt", "w") as f:
        for kind, rows in sorted(several.items()):
            f.write(f"== {kind}: {len(rows)}\n")
            f.writelines(f"{text[name]}\n    in {', '.join(units)}\n" for name, units in rows)
        f.write(f"== not listed, the same string or number in several files: {literals}\n")

    if linked:
        print(f"{exe}: {exe.stat().st_size} bytes")
        return 0
    print(f"The exe does not link: {len(missing)} symbols undefined, {len(twice)} defined twice")
    for title, kinds in (("undefined", lacking), ("defined twice", {
            kind.removeprefix("refused: "): rows for kind, rows in several.items() if kind.startswith("refused")})):
        for kind, rows in sorted(kinds.items()):
            print(f"\n{title}: {kind}: {len(rows)}")
            for name, units, *_ in rows[:3]:
                print(f"    {name[:90]}   [{units[0]}{f' and {len(set(units)) - 1} more' if len(set(units)) > 1 else ''}]")
    for line in other[:10]:
        print(line)
    if not (missing or twice or other):
        print(said[-2000:])
    print(f"\nAll of them: {report}; every symbol that several files define: {report.with_name('exe-dups.txt')}")
    return 1


if __name__ == "__main__":
    sys.exit(main())

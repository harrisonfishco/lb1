#!/usr/bin/env python3
"""Match manifest: check matches without the exe (CI, or anyone without one).

    tools/manifest.py generate              write the data below (needs orig/ and VC8)
    tools/manifest.py verify [-s] [--steam|--gog] [file...]
                                            compile src/ for Steam and for GOG (or the
                                            one named) and check it against that data
                                            (needs VC8, not an exe); -s also reports
                                            // STUB:s. Exit code = number of problems.
    tools/manifest.py allow                 rewrite tools/unchecked.tsv: a maintainer's
                                            word for what src/ compiles unchecked

docs/manifest.md says for humans what the manifest publishes and what it
proves. One line per plausible (start, length) of a function in the game:

    addr  len  hash  relocs  values

  hash    sha256 (first 128 bits) of the original's `len` bytes with every
          operand listed in relocs/values zeroed
  relocs  off:target of operands that must be relocations in a match (call
          and jump targets leaving the function, switch jump-table entries)
  values  off:value of operands that may be an address or a constant
          (immediates and displacements inside the image)

The exe has no relocation table, so these are inferred from the original
alone. A candidate (our compiled function, relocation offsets C) passes when

    len(code) == len,  relocs <= C <= relocs | values,
    hash(code with relocs and values zeroed) == hash,
    every value not in C is exactly the recorded value.

Same verdict as tools/match.py (same bytes under the relocations), plus
relocations must sit exactly on the original's operands, plus the length must
be one the original's code allows (see ends()). A wrong inference can only
reject a correct match, never accept a wrong one.

A full verify also resolves each relocation's target without the exe and
compares it with the recorded operand (reloccheck.Checker, fed by Recorded;
floats and strings by the hashes in tools/symbols/consts.tsv; variables,
vtable slots, imports and class names by tools/symbols/recorded.tsv), that the
matched functions leave no game code out, that no address is annotated twice
(duplicate_addresses), that no two files' matched address ranges interleave
(verify_layout), and that src/ compiles nothing that escapes all of this
(tools/decomp-tools/annotated/surface.py). manifest-gog.tsv, consts-gog.tsv and recorded-gog.tsv are the
same for the GOG build (LB1_GOG), at Steam's addresses (tools/gog.py).
"""
import os
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.modules.setdefault("manifest", sys.modules[__name__])  # one copy for both, also as a command
import builds  # noqa: E402
import gog  # noqa: E402
import match  # noqa: E402

ROOT = match.ROOT
SYMBOLS = ROOT / "tools/symbols"
MANIFEST = SYMBOLS / "manifest.tsv"
CONSTS = SYMBOLS / "consts.tsv"
MANIFEST_GOG = SYMBOLS / "manifest-gog.tsv"  # the rows GOG's exe has differently
CONSTS_GOG = SYMBOLS / "consts-gog.tsv"      # likewise; hash "-": Steam has one, GOG none
DATA = {"steam": SYMBOLS / "recorded.tsv", "gog": SYMBOLS / "recorded-gog.tsv"}
STARTS = SYMBOLS / "starts.txt"
UNCHECKED = ROOT / "tools/unchecked.tsv"
NOTES, ONLY_NOTES = ROOT / "brain/fn", ROOT / "brain"
PRAGMAS = set()
SWITCH = "LB1_GOG"
# Third-party code the game really was built from, asm and all. Pinned by
# content: an edit to one of these files is checked like any other file.
ALLOWED = {
    "src/lib/libvorbis/lib/os.h":  # libvorbis 1.2.0 vorbis_ftoi (x87 fistp)
        "1b83550e5e4f2f5ebe0cf5e2c2fa8a163b4b56710a59194bbb4f70e29422fafd",
}
# The game's own functions that were asm in its source. Each entry pins one
# function, from its // FUNCTION: line to the closing brace, so asm can neither
# grow nor sit in a stub, and adding one needs a maintainer (tools/ never merges
# itself). What an entry needs: docs/manifest.md, "Asm".
ASM = {
    0x005318c0:  # CpuDetectFeatures: pushfd/popfd, `shr edi, 0`, a flag stored twice
        "de9a2fe24b1292bbd52c21612a581521072da736dd7e7ad5037ed5df768b48f3",
    0x006f22c0:  # PCVecMtxTransformClipBlocks: SSE, saves esi/edi/ebx/ecx/edx inside the body
        "aa828eaac471142391ce8503691d1e95165a69db52af608231cbdaa39e11b39c",
}

# Files whose matched functions are not one contiguous run of the exe, though
# the linker lays a translation unit out contiguously: the file name came from
# the Mac build and holds functions of several originals, or functions filed
# in the wrong place (measured by the first `make check` of this rule; the
# reason says how bad). Inlines and templates the linker folded away can land
# elsewhere too, and would be listed here with what they are. Each entry is
# debt: split the file, delete the entry (one that no longer interleaves with a
# file outside this table is an error, so the table only shrinks).
LAYOUT_EXEMPT = {
    "src/batman/aiconditions_unk.cpp":
        "323 matched functions in 3 runs of the exe with 219 functions of 2 other files between them",
    "src/batman/cnuconsole_unk.cpp":
        "56 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/batman/credits_unk.cpp":
        "23 matched functions in 2 runs of the exe with 55 functions of 1 other file between them",
    "src/batman/gizactions_unk.cpp":
        "44 matched functions in 2 runs of the exe with 17 functions of 1 other file between them",
    "src/batman/hub_unk.cpp":
        "54 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/levels_unk.cpp":
        "135 matched functions in 10 runs of the exe with 2926 functions of 125 other files between them",
    "src/batman/nuwin32_unk.cpp":
        "21 matched functions in 2 runs of the exe with 13 functions of 1 other file between them",
    "src/batman/players_unk.cpp":
        "107 matched functions in 10 runs of the exe with 3357 functions of 136 other files between them",
    "src/batman/text_unk.cpp":
        "29 matched functions in 5 runs of the exe with 3093 functions of 139 other files between them",
    "src/batman/unk_00512530.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/batman/unk_0053a4b0.cpp":
        "29 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/batman/unk_005a63c0.cpp":
        "18 matched functions in 2 runs of the exe with 5 functions of 1 other file between them",
    "src/batman/unk_0067a810.cpp":
        "7 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/gameapi/area_unk.cpp":
        "24 matched functions in 3 runs of the exe with 24 functions of 3 other files between them",
    "src/gameapi/cutscene/gcutscn.cpp":
        "36 matched functions in 2 runs of the exe with 16 functions of 1 other file between them",
    "src/gameapi/doors_unk.cpp":
        "42 matched functions in 3 runs of the exe with 3 functions of 1 other file between them",
    "src/gameapi/edtools/unk_0079e2d0.cpp":
        "holds SplineKnotList::~SplineKnotList 0x79ca70, which ReverseKnots has to see",
    "src/gameapi/gamelib/terrain.c":
        "164 matched functions in 2 runs of the exe with 70 functions of 2 other files between them",
    "src/gameapi/gamemessages_unk.cpp":
        "17 matched functions in 2 runs of the exe with 26 functions of 2 other files between them",
    "src/gameapi/gameobjects_unk.cpp":
        "9 matched functions in 5 runs of the exe with 85 functions of 4 other files between them",
    "src/gameapi/gamepads_unk.cpp":
        "54 matched functions in 7 runs of the exe with 100 functions of 8 other files between them",
    "src/gameapi/gizturret_unk.cpp":
        "39 matched functions in 2 runs of the exe with 22 functions of 2 other files between them",
    "src/gameapi/lighting_unk.cpp":
        "45 matched functions in 6 runs of the exe with 25 functions of 5 other files between them",
    "src/gameapi/playeritems_unk.cpp":
        "81 matched functions in 6 runs of the exe with 969 functions of 36 other files between them",
    "src/gameapi/ripples_unk.cpp":
        "21 matched functions in 2 runs of the exe with 11 functions of 1 other file between them",
    "src/gameapi/sfx_unk.cpp":
        "37 matched functions in 7 runs of the exe with 3059 functions of 138 other files between them",
    "src/gameapi/unk_005dfa40.cpp":
        "4 matched functions in 2 runs of the exe with 4 functions of 1 other file between them",
    "src/gameapi/unk_0062d7c0.cpp":
        "4 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/gameapi/unk_006334f0.cpp":
        "30 matched functions in 2 runs of the exe with 17 functions of 4 other files between them",
    "src/nu2api/nu3d/nuanim_gen.cpp":
        "41 matched functions in 3 runs of the exe with 295 functions of 11 other files between them",
    "src/nu2api/nu3d/numtl_unk.cpp":
        "27 matched functions in 3 runs of the exe with 553 functions of 19 other files between them",
    "src/nu2api/nu3d/nuprocesscolourfilter_gen.cpp":
        "6 matched functions in 2 runs of the exe with 352 functions of 13 other files between them",
    "src/nu2api/nu3d/unk_0069c890.cpp":
        "4 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nu3d/unk_0069e110.cpp":
        "holds ShaderCompilerParser::ReadLine 0x69d700, which LoadSourceLines has to see",
    "src/nu2api/nu3d/unk_006f3b70.cpp":
        "holds FUN_006fb1e0, which shares the NuDebris statics",
    "src/nu2api/nu3d/unk_007040c0.cpp":
        "23 matched functions in 2 runs of the exe with 327 functions of 12 other files between them",
    "src/nu2api/nucore/implode_unk.cpp":
        "27 matched functions in 5 runs of the exe with 163 functions of 5 other files between them",
    "src/nu2api/nucore/nucmdline_unk.cpp":
        "13 matched functions in 3 runs of the exe with 238 functions of 7 other files between them",
    "src/nu2api/nucore/nuerror_unk.cpp":
        "20 matched functions in 2 runs of the exe with 6 functions of 1 other file between them",
    "src/nu2api/nucore/numemblk_gen.cpp":
        "8 matched functions in 2 runs of the exe with 230 functions of 8 other files between them",
    "src/nu2api/nucore/nupad_gen.cpp":
        "318 matched functions in 18 runs of the exe with 138 functions of 13 other files between them",
    "src/nu2api/nucore/pc/nufile_pc.cpp":
        "22 matched functions in 2 runs of the exe with 7 functions of 1 other file between them",
    "src/nu2api/nufile/nufpar_com_unk.cpp":
        "10 matched functions in 2 runs of the exe with 90 functions of 2 other files between them",
    "src/nu2api/nulgt_unk.cpp":
        "holds FUN_00732a40, which shares the statics at 0x9a7264 and 0x9a7268",
    "src/nu2api/numath/nuvec_unk.cpp":
        "205 matched functions in 2 runs of the exe with 1 functions of 1 other file between them",
    "src/nu2api/numusic/sfx_unk.cpp":
        "holds GroupBuffer_RemoveGroup 0x558b20, which shares the static at 0xa28b34",
    "src/nu2api/nuportal_unk.cpp":
        "36 matched functions in 3 runs of the exe with 328 functions of 12 other files between them"
        " (its statics VisibilityAbsoluteFour 0x6fd3a0 and VisibilityTransformFour 0x6fd880 sit among"
        " numainfilter's helpers; they only take the original's register convention beside their callers)",
    "src/nu2api/nusound/nusound3_include_unk.cpp":
        "15 matched functions in 2 runs of the exe with 12 functions of 4 other files between them",
}

from annotated.verifying import *  # noqa: E402,F403
from annotated.verifying import (  # noqa: E402
    allow, constants, decode, digest, entry, generate_manifest, header, manifest_row, masked, parse_pairs, record, rows, verify)


def generate_gog(path):
    """What tools/manifest.py verify reads differently for GOG's exe: the same
    rows and constants, read through tools/gog.py's View of it. An operand that
    GOG's exe holds as another address than Steam's must be a relocation."""
    import pefile
    if builds.build_of(path) != "gog":
        match.die(f"manifest.py generate: {path} is not the GOG exe")
    pe = gog.View(pefile.PE(str(path), fast_load=True))
    base = pe.OPTIONAL_HEADER.ImageBase
    img = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    man = load()
    lines, targets = [], set()
    for a, steam in sorted(man.items()):
        at = pe.placed(a)
        lengths = [pe.table.differ[a]] if a in pe.table.differ else sorted(steam)
        out = {}
        for n in lengths if at is not None else ():
            code = pe.get_data(a - base, n)
            if len(code) != n:
                continue
            h, r, v = entry(code, decode(code, a), a, img, gog.ONLY_GOG)
            targets.update(v.values())
            raw = pe.real.get_data(at - base, n)
            for o in [o for o in set(v) | set(gog.table_entries(raw, at)) if o not in r and raw[o:o + 4] != code[o:o + 4]]:
                v.pop(o, None)
                r[o] = int.from_bytes(code[o:o + 4], "little")
                h = digest(masked(code, set(r) | set(v)))
            out[n] = h, r, v
        if out == {n: gog_entry(e) for n, e in steam.items()}:
            continue
        for n, e in sorted(out.items()):
            if n in steam and set(e[2]) <= set(steam[n][2]) and e == gog_entry(steam[n], e[2]):
                lines.append(f"{a:x}\t{n}\t=\t" + ",".join(f"{o:x}" for o in sorted(e[2])) + "\n")
            else:
                lines.append(manifest_row(a, n, e))
        if not out:
            lines.append(f"{a:x}\t-\n")
    with open(MANIFEST_GOG, "w") as f:
        f.write(header("GOG's rows where they aren't manifest.tsv's with every value a relocation; "
                       "`=`: that row's, the values at these offsets staying numbers; `-`: no function there"))
        f.writelines(lines)
    steam, ours = read_consts("steam"), constants(pe, base, targets)
    diff = {k: h for k, h in ours.items() if steam.get(k) != h} | {k: "-" for k in steam.keys() - ours.keys()}
    with open(CONSTS_GOG, "w") as f:
        f.write(header("GOG's constants where they differ from consts.tsv's"))
        f.writelines(f"{a:x}\t{kind}\t{h}\n" for (a, kind), h in sorted(diff.items()))
    print(f"manifest: GOG differs in {len(lines)} entries and {len(diff)} constants "
          f"-> {MANIFEST_GOG.relative_to(ROOT)}, {CONSTS_GOG.relative_to(ROOT)}")


def gog_entry(e, keep=()):
    """A manifest.tsv entry as GOG's exe has it: all but the values at keep are
    other numbers there than Steam's, so they have to be symbols."""
    h, r, v = e
    return h, {**r, **{o: x for o, x in v.items() if o not in keep}}, {o: v[o] for o in keep}


def load(version="steam"):
    man = {}
    for a, n, h, r, v in rows(MANIFEST):
        man.setdefault(int(a, 16), {})[int(n)] = (h, parse_pairs(r), parse_pairs(v))
    if version != "gog":
        return man
    steam, seen = man, set()  # the first row for an address replaces what there was
    man = {a: {n: gog_entry(e) for n, e in es.items()} for a, es in steam.items()}
    for a, n, *rest in rows(MANIFEST_GOG):
        a = int(a, 16)
        if a not in seen:
            seen.add(a)
            man[a] = {}
        if n == "-":
            continue
        if rest[0] == "=":
            keep = [int(o, 16) for o in rest[1].split(",") if o]
            man[a][int(n)] = gog_entry(steam[a][int(n)], keep)
        else:
            h, r, v = rest
            man[a][int(n)] = (h, parse_pairs(r), parse_pairs(v))
    return {a: e for a, e in man.items() if e}


def read_consts(version):
    out = {}
    for path in (CONSTS, CONSTS_GOG)[:1 + (version == "gog")]:
        for a, kind, h in rows(path):
            out[int(a, 16), kind] = h
    return {k: h for k, h in out.items() if h != "-"}


def built(version):
    return gog.built if version == "gog" else lambda s: s


def versions():
    for version in ("steam", "gog"):
        match.set_version(version)
        if version == "gog":
            print("\n== the GOG build (LB1_GOG), against GOG's exe ==", flush=True)
        yield version


def verify_both(argv):
    """verify() of each of versions() side by side: GOG's in a process of its
    own, whose output and job summary follow Steam's. The exit code."""
    summary = os.environ.get("GITHUB_STEP_SUMMARY")
    with tempfile.TemporaryDirectory() as tmp:
        out, notes = Path(tmp, "out"), Path(tmp, "summary")
        env = {**os.environ, **({"GITHUB_STEP_SUMMARY": str(notes)} if summary else {})}
        with open(out, "w") as f:
            other = subprocess.Popen([sys.executable, __file__, "verify", "--gog", *argv], stdout=f, env=env)
        try:
            problems = verify(argv)
            code = other.wait()
        finally:
            other.kill()  # nothing once it is done
        sys.stdout.write(out.read_text())
        if summary and notes.exists():
            with open(summary, "a") as s:
                s.write(notes.read_text())
    if code < 0:
        sys.exit(f"manifest: the GOG build's verify died of signal {-code}")
    return min(problems + code, 125)


def generate():
    if builds.build_of(match.EXE) != "steam":
        match.EXE = builds.exe_for("steam")
    if builds.build_of(match.EXE) != "steam":
        match.die(f"manifest.py generate: {match.EXE} is missing or not Steam's exe, which the manifest records")
    generate_manifest()
    path = builds.exe_for("gog")
    have_gog = builds.build_of(path) == "gog"
    if have_gog:
        generate_gog(path)
    else:
        print("manifest: WARNING: no GOG exe in orig/: manifest-gog.tsv, consts-gog.tsv and recorded-gog.tsv are left as "
              "they are; refresh with both exes before merging what they would change", file=sys.stderr)
    for version in versions():
        if version == "gog" and not have_gog:
            continue
        if version == "gog":
            match.EXE = path
        record(version)


if __name__ == "__main__":
    match.set_version("steam")  # the manifest records Steam's exe, whichever one orig/ holds
    if sys.argv[1:] == ["generate"]:
        generate()
    elif sys.argv[1:] == ["allow"]:
        allow()
    elif sys.argv[1:2] == ["verify"] and not {a for a in sys.argv[2:] if a.startswith("-")} - {"-s", "--steam", "--gog"}:
        args = [a for a in sys.argv[2:] if a not in ("--steam", "--gog")]
        only = {a[2:] for a in sys.argv[2:]} & {"steam", "gog"}
        if len(only) == 1:
            sys.exit(min(sum(verify(args) for version in versions() if version in only), 125))
        sys.exit(verify_both(args))
    else:
        sys.exit(__doc__)

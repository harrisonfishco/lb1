#!/usr/bin/env python3
"""Progress: map and todo list, all derived from src/ annotations.

    tools/progress.py            print the summary. Reads tracked files only, so
                                 it prints the same with or without the exe
    tools/progress.py --complete   CI: also fail unless every game function
                                 functions.tsv and sizes.tsv list is matched
    tools/progress.py --refresh  maintainer (make refresh): first re-measure
                                 sizes.tsv and fuzzy.tsv against the exe, with
                                 VC8. The only thing that writes them
    tools/progress.py --functions DUMP   maintainer (make refresh): rewrite
                                 functions.tsv from ghidra's dump (make
                                 ghidra-import, make fid): its rows in GAME
    tools/progress.py --write [DIR]   also build the progress site into DIR
                                 (default build/site): site/ plus data.json,
                                 badges/, report.json (an objdiff report,
                                 recomp.fyi's source for the match %) and
                                 todo.md. CI publishes it to GitHub Pages
                                 (.github/workflows/progress.yml);
                                 nothing generated is committed.
        [--contributors FILE]    a `gh api repos/OWNER/REPO/contributors` dump,
                                 for the site's contributor wall (default: ask
                                 gh, if it's installed and logged in)
        [--authors FILE]         {"shas": {commit sha: login}, "prs": {PR
                                 number: login}}: whose GitHub account each
                                 commit and merged PR is (default: ask gh)

Inputs (all tracked, so this works on a fresh clone, without the exe):
  tools/symbols/functions.tsv   every function ghidra found in game code (GAME)
  tools/symbols/sizes.tsv       sizes of annotated functions where ghidra has
                                none or not the real one
  tools/symbols/manifest.tsv    the least length each function can have
  tools/symbols/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  tools/symbols/pc-names.csv    PC <-> Mac 1.0.1 names
  docs/linkmap.md               leaked source-file anchors
  tools/symbols/link.tsv        how much of the whole exe src/ produces, per
                                area, and what a link lacks (tools/decomp.py linkstat)
  tools/symbols/link-gog.tsv    the same areas of GOG's exe
  src/**                        // FUNCTION: / // STUB: annotations
  brain/fn/*.md                 what each stub waits on (the site's stub board)
  git history of src/           the site's progress chart, recent matches, and who matched what
                                (author of each squash-merged PR; models from the Co-Authored-By
                                and Generated-by lines that match .github/agent-trailers.txt)
  ref/saga/src (optional)       marks todo items that already have a saga body
  ref/saga-pc/matching.json     (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import ast, bisect, csv, datetime, hashlib, json, os, re, shutil, subprocess, sys
from collections import defaultdict
from functools import lru_cache
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPO = "wasdhjklxyz/lb1"  # where the issues and the site live, also for forks
MODULE = "LEGOBATMAN"
ANNOT = re.compile(r"//\s*(FUNCTION|STUB|SYNTHETIC):\s*" + MODULE + r"\s+0x([0-9a-fA-F]+)")
# Game code in .text (docs/recon.md). The CRT and the other static libraries
# lie between the two: the linker put the editor library (gameapi/edtools,
# gameapi/edlevel) behind them. An annotation outside both is not counted,
# and main() says so.
GAME = ((0x00401000, 0x0073C8FB), (0x007958E0, 0x007A4DE8))
FUNCS = ROOT / "tools/symbols/functions.tsv"
LINKMAP = ROOT / "docs/linkmap.md"
SITE = "https://lb1.dev"
EXE = Path(os.environ.get("EXE", ROOT / "orig/LEGOBatman.exe"))
SIZES = ROOT / "tools/symbols/sizes.tsv"
FUZZY = ROOT / "tools/symbols/fuzzy.tsv"

MATCHED, STUB, NAMED, UNKNOWN = "matched", "stub", "named", "unknown"
METHOD = {}                   # addr -> how its name was paired (tools/macnames.py)
WEAK = ("order", "gapfill")
# Static-library code inside GAME that ghidra left as FUN_:
# 0x532846 NvAPI_Initialize of NVIDIA's nvapi.lib. Hand-written asm (pushad,
# popad) that fills the table at 0x94e8d0 through nvapi_QueryInterface.
# 0x53249a the same of a second copy: it loads "nvapi.dll", asks
# nvapi_QueryInterface for 0x0150e828 (NvAPI_Initialize) and fills the table at
# 0x94e490 whose `jmp [table]` thunks start at 0x53251a.
LIBRARY = {0x0053249a, 0x00532846}

# Only tools/decomp-tools reads these: its annotated/__init__.py says what they are.
THUNKS = (0x401005, 0x402996)  # the exe's 1309 incremental-link jmp thunks
DATA_LO = 0x850000  # docs/recon.md
BUILT_AT = "c:\\tt\\legobatman1_clean\\batman_resub2\\"
SYMBOLS = ROOT / "tools/symbols"
NOTES = ROOT / "brain/fn"
COMPILER_NOTES = "tools/decomp-tools/notes/spots"
UNPROVEN = "_unk"
GAME_FOLDER = "batman"
AFTERWARDS = ("\nNext: naming and struct cleanup (issues #55, #35), a standalone exe of our own (#468), "
              "source layout (#12, #375).")
FOUND_BY = dict.fromkeys(("confirmed", "strings", "calls", "order", "gapfill"), "from the Mac build")


def in_game(a):
    return any(lo <= a < hi for lo, hi in GAME)


def refresh_functions(dump):
    """FUNCS = the rows of ghidra's dump (addr, size, calling convention,
    name) that lie in GAME. Ghidra's project is local and unpinned: FUNCS is
    tracked, so a different analysis shows up as a diff here.

    Refuses a dump without a function FUNCS lists and src/ annotates: ghidra is
    seeded with src/'s starts, so that dump is from a project older than FUNCS."""
    rows, found = [], set()
    for line in open(dump):
        if not line.startswith("#"):
            a, s, _, n = line.rstrip("\n").split("\t")
            if in_game(int(a, 16)):
                found.add(int(a, 16))
                rows.append(f"{a}\t{s}\t{n}\n")
    listed = {int(line.split("\t")[0], 16) for line in open(FUNCS) if not line.startswith("#")}
    lost = (listed - found) & {int(a, 16) for _, text in sources() for _, a in ANNOT.findall(text)}
    if lost:
        sys.exit(f"progress: {dump} is stale: it lacks {len(lost)} function(s) that src/ annotates and "
                 f"{FUNCS.name} lists, first 0x{min(lost):08x}. Rebuild the project: make ghidra-import")
    FUNCS.write_text("# addr\tsize\tghidra_name  (game code of orig/LEGOBatman.exe as ghidra found it: "
                     "make ghidra-import, then make refresh writes this)\n" + "".join(rows))


@lru_cache(maxsize=None)
def sources():
    """[(repo path, text)] of every src/ file."""
    return [(f.relative_to(ROOT).as_posix(), f.read_text(errors="ignore"))
            for ext in ("c", "cpp") for f in ROOT.glob(f"src/**/*.{ext}")]


def read_funcs():
    """{addr: (size, ghidra name)} of FUNCS."""
    funcs = {}
    for line in open(FUNCS):
        if line.startswith("#"):
            continue
        a, s, n = line.rstrip("\n").split("\t")
        funcs[int(a, 16)] = (int(s), n)
    return funcs


def read_sizes():
    """{addr: size} of SIZES. It is merge=union (.gitattributes), so an address
    can appear twice after a merge; the smaller size is taken, which never
    counts too much."""
    sized = {}
    if SIZES.exists():
        for line in SIZES.read_text().splitlines():
            if line and not line.startswith("#"):
                a, s = line.split("\t")
                a, s = int(a, 16), int(s)
                sized[a] = min(s, sized.get(a, s))
    return sized


def library(funcs):
    return {a for a, (_, n) in funcs.items() if a in LIBRARY or not n.startswith(("FUN_", "thunk_"))}


def unmatched(state):
    """The game functions the tracked tables list that src/ does not match.
    From the tables, not load(): that drops a function only SIZES knows once
    its annotation is gone."""
    funcs = read_funcs()
    sizes = {a: n for a, (n, _) in funcs.items()} | read_sizes()
    lib = library(funcs)
    return sorted(a for a, n in sizes.items() if n and a not in lib and state.get(a) != MATCHED)


def load(refresh=False):
    """refresh: rewrite SIZES from the exe and the compile (make refresh).
    Everything else reads SIZES, with or without an exe, so every run counts
    the same bytes."""
    funcs = read_funcs()  # addr -> (size, ghidra name)
    lib = library(funcs)

    names = {}
    for r in csv.DictReader(open(ROOT / "tools/symbols/pc-names.csv")):
        names[int(r["pc_addr"], 16)] = r["demangled"]
        METHOD[int(r["pc_addr"], 16)] = r["method"]
    state = {}
    for _, text in sources():
        for kind, a in ANNOT.findall(text):
            a = int(a, 16)
            if state.get(a) != MATCHED:
                state[a] = STUB if kind == "STUB" else MATCHED
    # SIZES corrects FUNCS, from the exe (make refresh):
    #  - a matched function is exactly as long as it compiles to. Ghidra's
    #    size stops early for hundreds of them and is absent for the ones it
    #    never found.
    #  - a stub ghidra never found is measured: linear disassembly up to the
    #    first int3 or the next known start.
    #  - size 0: a start of ghidra's that lies inside a matched function, so
    #    it is no function.
    annotated = sorted(a for a in state if in_game(a))
    man = manifest_sizes()
    sized = {}
    if refresh:
        import pefile
        from capstone import Cs, CS_ARCH_X86, CS_MODE_32
        sys.path.insert(0, str(ROOT / "tools"))
        import match
        exact = match.matched_sizes()
        md = Cs(CS_ARCH_X86, CS_MODE_32)
        pe = pefile.PE(str(EXE), fast_load=True)
        base = pe.OPTIONAL_HEADER.ImageBase
        starts = sorted(set(funcs) | set(state))
        for a in annotated:
            i = bisect.bisect_right(starts, a)
            if a in exact:
                n = exact[a]
                while i < len(starts) and starts[i] < a + n:
                    if starts[i] in state:
                        print(f"progress: {starts[i]:08x} is annotated inside matched {a:08x} "
                              f"({n} B): it is no function of its own, delete it")
                    else:
                        sized[starts[i]] = 0
                    i += 1
            elif a in funcs:
                continue
            else:
                end = next(hi for lo, hi in GAME if lo <= a < hi)
                if i < len(starts):
                    end = min(end, starts[i])
                body = pe.get_data(a - base, min(end - a, 0x4000))
                n = len(body)
                for ins in md.disasm(body, a):
                    if ins.mnemonic == "int3":
                        n = ins.address - a
                        break
                while n and body[n - 1] in (0xCC, 0x90):
                    n -= 1
            if a not in funcs or funcs[a][0] != n:
                sized[a] = n
        SIZES.write_text("# addr\tsize  (annotated functions whose size ghidra lacks or has wrong; 0: a start of "
                         "ghidra's inside a matched function. make refresh writes this where orig/ has the exe)\n" +
                         "".join(f"{a:08x}\t{sized[a]}\n" for a in sorted(sized)))
    else:
        sized = read_sizes()
        # annotated since the last refresh and unknown to ghidra: the manifest
        # has every function of the original, generated from the exe, so PRs
        # can't fake it
        recorded = set(sized)
        missing = [a for a in annotated if a not in funcs and not sized.get(a)]
        unsized = [a for a in missing if a not in man]
        if unsized:
            sys.exit(f"progress: {len(unsized)} annotated functions have no size in "
                     f"{SIZES.relative_to(ROOT)} or the manifest (first {unsized[0]:08x}); "
                     "run make refresh where orig/ has the exe and commit it")
        sized.update((a, man[a]) for a in missing)
        # matched since the last refresh: it is at least as long as its
        # shortest manifest entry, and a start of ghidra's inside that is no
        # function
        order = sorted(funcs)
        for a in annotated:
            if state[a] != MATCHED or a in recorded or a not in man:
                continue
            if a not in funcs or man[a] > funcs[a][0]:
                sized[a] = man[a]
            for s in order[bisect.bisect_right(order, a):bisect.bisect_left(order, a + man[a])]:
                if s not in state:
                    sized[s] = 0
    for a, n in sized.items():
        if n:
            if a in state:
                funcs[a] = (n, funcs[a][1] if a in funcs else "FUN_%08x" % a)
        elif a not in state:
            funcs.pop(a, None)
    # ghidra's size can also stop short on a function nobody has matched (a
    # switch's jump table, code its analysis missed): it is at least as long as
    # its shortest manifest entry
    for a, (n, name) in funcs.items():
        if state.get(a) != MATCHED and man.get(a, 0) > n:
            funcs[a] = (man[a], name)
    # ghidra sometimes merged two functions into one entry: cut every function
    # at the next known start (ghidra's or an annotation) so no byte counts twice
    order = sorted(set(funcs) | {a for a in state if in_game(a)})
    for i, a in enumerate(order[:-1]):
        if a in funcs and a + funcs[a][0] > order[i + 1]:
            funcs[a] = (order[i + 1] - a, funcs[a][1])
    for a in funcs:
        if a not in state:
            state[a] = NAMED if a in names else UNKNOWN
    return funcs, lib, names, state


def saga_bodies():
    root = ROOT / "ref/saga/src"
    defs = {}
    if not root.is_dir():
        return defs
    pat = re.compile(r"^[A-Za-z_][\w\s\*&:<>,]*?\b((?:\w+::)?~?\w+)\s*\([^;{]*\)\s*(?:const\s*)?\{", re.M)
    for f in list(root.rglob("*.c")) + list(root.rglob("*.cpp")):
        # saga marks some definitions `static __attribute__((noinline)) void F(`
        text = re.sub(r"__attribute__\s*\(\(.*?\)\)\s*", "", f.read_text(errors="ignore"))
        rel = f.relative_to(root).as_posix()  # not per match: relative_to is slow
        for m in pat.finditer(text):
            defs.setdefault(m.group(1), rel)
    if not defs:
        sys.exit("progress: ref/saga/src exists but no saga definitions were found; "
                 "check the submodule (git submodule update --init) before regenerating")
    return defs


def manifest_sizes():
    """{addr: length} from tools/symbols/manifest.tsv, the shortest entry per
    address. A function's real size is always one of its address's manifest
    lengths, and nearly always the shortest; otherwise this undercounts,
    never inflates."""
    out = {}
    for line in open(ROOT / "tools/symbols/manifest.tsv"):
        if line.startswith("#"):
            continue
        a, n = line.split("\t", 2)[:2]
        a, n = int(a, 16), int(n)
        out[a] = min(n, out.get(a, n))
    return out


def msvc_short(sym):
    """An MSVC symbol as our names read: '?Set@Cls@@QAEXH@Z' -> 'Cls::Set',
    '??1Cls@@QAE@XZ' -> 'Cls::~Cls', '_NuStrLen' -> 'NuStrLen'. None for
    operators and other special names."""
    if not sym.startswith("?"):
        return sym.lstrip("_")
    parts = sym[1:].split("@@")[0].split("@")
    if parts[0][:2] in ("?0", "?1"):
        cls = parts[0][2:]
        scope = "::".join(reversed([cls] + parts[1:]))
        return f"{scope}::{'~' if parts[0][1] == '1' else ''}{cls}"
    if parts[0].startswith("?"):
        return None
    return "::".join(reversed(parts))


def saga_pc():
    """{short name: (unit, status, size)} from opensagadev/saga-pc, the TCS PC
    decomp built with our compiler (VC8 SP1, same flags): its matching.json
    lists every function with its source unit and whether it's byte-exact
    there. An exact one is VC8 source for the same engine, often a drop-in."""
    p = Path(os.environ.get("SAGA_PC", ROOT / "ref/saga-pc")) / "matching.json"
    if not p.exists():
        return {}
    out = {}
    for f in json.loads(p.read_text())["functions"]:
        s = msvc_short(f["name"])
        if not s or not f.get("units"):
            continue
        if s not in out or (f["status"] == "exact" and out[s][1] != "exact"):
            out[s] = (f["units"][0], f["status"], f.get("target_size"))
    return out


def anchors():
    out = []
    if LINKMAP.exists():
        for m in re.finditer(r"^\| `([0-9a-f]{8})` \| `([^`]+)`", LINKMAP.read_text(), re.M):
            out.append((int(m.group(1), 16), m.group(2).split("/")[-1]))
    return sorted(out)


def summary(funcs, lib, state):
    game = {a: s for a, (s, _) in funcs.items() if a not in lib}
    total = sum(game.values())
    by = defaultdict(lambda: [0, 0])
    for a, s in game.items():
        by[state[a]][0] += 1
        by[state[a]][1] += s
    pct = 10000 * by[MATCHED][1] // total / 100 if total else 0.0  # rounded down: 100 means nothing is left
    return total, by, pct


# --- todo.md: named functions not done yet -----------------------------------
def group_of(name):
    base = name.split("(")[0].strip()
    base = base.split(" ")[-1] if " " in base and "operator" not in base else base
    if "::" in base:
        return base.split("::")[0]
    base = base.lstrip("_")
    if "_" in base:
        return base.split("_")[0]
    m = re.match(r"(Nu[A-Z][a-z0-9]+)", base)
    return m.group(1) if m else None


def todo(funcs, state, names, saga):
    """{group: [(size, addr, name, state, saga body)]}: named functions not done,
    and every stub."""
    groups = defaultdict(list)
    anc = anchors()
    for a, (s, _) in funcs.items():
        if state[a] == STUB or state[a] == NAMED and a in names:
            n = names.get(a) or f"FUN_{a:08x}"
            short = n.split("(")[0].lstrip("_")
            g = group_of(n) if a in names else None
            if g is None:
                prev = [f for x, f in anc if x <= a]
                g = f"near {prev[-1]}" if prev else "start of .text"
            groups[g].append((s, a, n, state[a], saga.get(short)))
    return groups


def write_todo(out, funcs, state, names, saga, by, pc=None):
    groups = todo(funcs, state, names, saga)
    pc = pc or {}

    def pc_of(n):
        return pc.get(n.split("(")[0].lstrip("_"))
    lines = [
        "# todo",
        "",
        "Generated by `tools/progress.py` from `src/` on every push to main. A",
        "function disappears from here once a `// FUNCTION:` annotation for it",
        "lands; `make new` picks from this list. Functions whose name is known",
        "(paired from the Mac build, or through saga-pc) and every stub are listed;",
        f"the other {by[UNKNOWN][0]:,} are in `tools/symbols/functions.tsv`.",
        "",
        "Smallest first inside each group. **saga-pc** = opensagadev/saga-pc (TCS PC,",
        "same compiler and flags) has it under `ref/saga-pc/`; *exact* there means",
        "VC8 source for the same engine, so try it first. **saga** = opensagadev/saga",
        "(TCS Android) has a body under `ref/saga/src/` (a starting point, not VC8).",
        "**stub** = written but not byte-identical yet. **hint** = the name comes",
        "from a weak pairing (Mac order/gapfill, or saga-pc's own guess where TCS's",
        "symbols lack the name): check the code agrees; fix it in",
        "`tools/symbols/confirmed.txt` or `rejected.txt`.",
        "",
    ]
    if not by[STUB][0] + by[NAMED][0] + by[UNKNOWN][0]:
        lines = [
            "# todo",
            "",
            f"Nothing left to match: all {by[MATCHED][0]:,} functions of the game code are byte-identical.",
            "(`LEGOBatman.exe` as a whole is not yet built from source.) What is left:",
            "",
            f"- one definition per type ([#55](https://github.com/{REPO}/issues/55)) and one prototype per "
            f"function ([#35](https://github.com/{REPO}/issues/35))",
            "- real names for the functions, fields and globals still named by address",
            f"- the file layout of `src/` ([#12](https://github.com/{REPO}/issues/12), "
            f"[#375](https://github.com/{REPO}/issues/375))",
            f"- a standalone exe of our own ([#468](https://github.com/{REPO}/issues/468))",
            "",
        ]
        (out / "todo.md").write_text("\n".join(lines))
        return

    def exact(items):
        return sum(1 for x in items if (pc_of(x[2]) or (0, ""))[1] == "exact")
    order = sorted(groups.items(), key=lambda kv: (-exact(kv[1]), -sum(1 for x in kv[1] if x[4]), kv[0].lower()))
    lines.append("| group | todo | exact in saga-pc | with saga body |")
    lines.append("|---|---|---|---|")
    for g, items in order:
        slug = re.sub(r"[^a-z0-9 _-]", "", g.lower()).replace(" ", "-")
        lines.append(f"| [{g}](#{slug}) | {len(items)} | {exact(items)} | {sum(1 for x in items if x[4])} |")
    lines.append("")
    for g, items in order:
        lines.append(f"## {g}")
        lines.append("")
        for s, a, n, st, sg in sorted(items):
            tags = []
            if st == STUB:
                tags.append("**stub**")
            if METHOD.get(a) in WEAK:
                tags.append(f"**hint** name ({METHOD[a]})")
            p = pc_of(n)
            if p:
                tags.append(f"**saga-pc** {'*exact*' if p[1] == 'exact' else p[1]} `{p[0]}`")
            if sg:
                tags.append(f"**saga** `{sg}`")
            lines.append(f"- [ ] `{a:08x}` {s} B `{n}`" + ("  " + " · ".join(tags) if tags else ""))
        lines.append("")
    (out / "todo.md").write_text("\n".join(lines))


# --- fuzzy % for stubs (annotated/fuzzy.py) -----------------------------------
# Computing them needs the exe and VC8, so make refresh records them in FUZZY
# with the sha1 of the stub's source file; every other run only trusts a score
# whose file is unchanged. FUZZY is merge=union like SIZES.
def stub_files():
    return {int(a, 16): f for f, text in sources() for kind, a in ANNOT.findall(text) if kind == "STUB"}


def refresh_fuzzy(funcs):
    sys.path.insert(0, str(ROOT / "tools"))
    import decomp  # noqa: F401  (puts the shared tools on the path)
    from annotated.fuzzy import stub_scores
    scores = stub_scores(lambda a: funcs[a][0] if a in funcs else None)
    files, sha = stub_files(), {}
    rows = []
    for a in sorted(scores):
        if a in files:
            f = files[a]
            sha.setdefault(f, hashlib.sha1((ROOT / f).read_bytes()).hexdigest())
            rows.append(f"{a:08x}\t{scores[a]}\t{f}\t{sha[f]}\n")
    FUZZY.write_text("# addr\tpct\tfile\tsha1 of file  (stub scores; make refresh writes this "
                     "where orig/ has the exe and VC8)\n" + "".join(rows))


def fuzzy_scores(stale=False):
    """{addr: %} for stubs whose source file is as it was when they were
    scored. stale=True: {addr: (%, fresh)}, also the scores whose file has
    changed since (another function in it, usually: still a fair guess)."""
    if not FUZZY.exists():
        return {}
    files, sha, out = stub_files(), {}, {}
    for line in FUZZY.read_text().splitlines():
        if not line or line.startswith("#"):
            continue
        a, p, f, h = line.split("\t")
        a = int(a, 16)
        if files.get(a) != f:
            continue
        if f not in sha:
            sha[f] = hashlib.sha1((ROOT / f).read_bytes()).hexdigest()
        if stale:
            if a not in out or sha[f] == h:
                out[a] = (float(p), sha[f] == h)
        elif sha[f] == h:
            out[a] = float(p)
    return out


# --- stubs: what each one waits on --------------------------------------------
# From the last finding in brain/fn/<addr>.md, by keyword; the first group that
# fits wins. The site counts them, so the habit that would free the most stubs
# is the one to work out and write up in the shared notes next.
BLOCKERS = (  # code, label, page in tools/decomp-tools/notes, what the note says
    ("caller", "needs its caller", "spots/calling-conventions.md",
     r"needs? (a |its |the )?caller|calling[ -]convention|reg(ister)?[ -]arg|"
     r"(arrives?|args?|passed|takes \w+( \w+)?) in (e[a-ds][xi]|st0|registers?)"),
    ("x87", "x87 order", "spots/x87.md", r"x87|\bfpu\b|\bst\(?[0-7]\)?|\bf(ld|stp|xch)\b"),
    ("flow", "loop and branch layout", "spots/loops-and-switch.md",
     r"loop|unroll|block (layout|order)|branch|jump table|switch|tail (call|merge)"),
    ("regs", "register allocation", "spots/reloads-and-addressing.md",
     r"reg(ister)?[ -]?alloc|regalloc|schedul|\bsched\b|(instruction|operand) order|reload"),
    ("frame", "stack frame", "spots/locals-and-frame.md", r"frame|stack slot|spill|locals? order|align"),
    ("inline", "inlining", "spots/inlining-and-tu.md", r"inlin|needs callee"),
    ("other", "something else", "README.md", None),
    ("none", "no note yet", "README.md", None),
)


def stub_notes(state):
    """{addr: (blocker code, the finding)} for every stub."""
    out = {}
    for a, st in state.items():
        if st != STUB:
            continue
        p = ROOT / f"brain/fn/{a:08x}.md"
        finds = [l[2:].strip() for l in p.read_text(errors="ignore").splitlines()
                 if l.startswith("- ") and "tried by" not in l] if p.exists() else []
        text = re.sub(r"^\[\w+\]\s*", "", finds[-1]) if finds else ""
        code = next((c for c, _, _, pat in BLOCKERS if pat and re.search(pat, text, re.I)), "other" if text else "none")
        out[a] = (code, text[:220] or None)
    return out


def homes(funcs, where):
    """{addr: path} for functions nobody has annotated: the file both annotated
    neighbours are in (a .cpp is one contiguous run of the exe), else the
    directory the two share; nothing when they share none."""
    placed, out = sorted(where), {}
    for a in funcs:
        if a in where:
            continue
        i = bisect.bisect_left(placed, a)
        if 0 < i < len(placed):
            fp, fn = where[placed[i - 1]], where[placed[i]]
            common = fp if fp == fn else os.path.commonpath([fp, fn]) + "/"
            if common not in ("/", "src/"):
                out[a] = common
    return out


# --- history: main's past, from git ---------------------------------------------
def history(funcs, lib, samples=90):
    """[[unix time, sha, functions matched, bytes matched, stubs]], oldest
    first: the annotations main had at the last commit of each day and at
    `samples` commits spread over its history, sized as known today. Empty
    without git, one entry in a shallow clone."""
    def git(*a):
        return subprocess.run(["git", "-C", str(ROOT), *a], capture_output=True, text=True, check=True).stdout
    try:
        commits = [l.split() for l in git("log", "--first-parent", "--format=%H %at %as", "HEAD").splitlines()]
    except (OSError, subprocess.SubprocessError):
        return []
    keep, day = set(range(0, len(commits), max(1, len(commits) // samples))) | {len(commits) - 1}, None
    for i, (_, _, d) in enumerate(commits):  # newest first: the first of a day is its last commit
        if d != day:
            keep.add(i)
            day = d
    out = []
    for i in sorted(keep, reverse=True):
        sha, t, _ = commits[i]
        try:
            hits = git("grep", "-hoE", r"(FUNCTION|SYNTHETIC|STUB):[[:space:]]*LEGOBATMAN[[:space:]]+0x[0-9a-fA-F]+",
                       sha, "--", "src")
        except subprocess.SubprocessError:  # nothing annotated yet
            hits = ""
        kind = {}
        for line in hits.splitlines():
            a = int(line.rsplit("0x", 1)[1], 16)
            if a in funcs and a not in lib and kind.get(a) != MATCHED:
                kind[a] = STUB if line.startswith("STUB") else MATCHED
        done = [a for a, k in kind.items() if k == MATCHED]
        out.append([int(t), sha, len(done), sum(funcs[a][0] for a in done), len(kind) - len(done)])
    return out


AGENTS = ROOT / ".github/agent-trailers.txt"


def models_of(message, agent):
    """The models a commit message names: the Co-Authored-By names and
    Generated-by values on lines matching AGENTS. The whole message, not git's
    trailer block: a squash keeps each commit's trailers in the body."""
    out = set()
    for l in message.splitlines():
        key, _, val = l.strip().partition(":")
        if key.lower() in ("co-authored-by", "generated-by") and any(r.search(l.strip()) for r in agent):
            out.add(val.split("<")[0].strip())
    return out - {""}


def agent_patterns():
    return [re.compile(l, re.I) for l in AGENTS.read_text().splitlines() if l.strip() and not l.startswith("#")]


def crew(path=None):
    """([[login, id, commits]], [[name, commits]]): the people GitHub counts as
    contributors (a `gh api repos/OWNER/REPO/contributors` dump, or gh itself;
    nobody when neither is there) and the models main's commits name
    (models_of). Most commits first."""
    try:
        raw = Path(path).read_text() if path else subprocess.run(
            ["gh", "api", f"repos/{REPO}/contributors?per_page=100"], capture_output=True, text=True, check=True,
            timeout=30).stdout
        people = [[c["login"], c["id"], c["contributions"]] for c in json.loads(raw) if c.get("type") == "User"]
    except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError, AttributeError):  # or GitHub's error object
        people = []
    try:
        out = subprocess.run(["git", "-C", str(ROOT), "log", "--first-parent", "--format=%B%x01", "HEAD"],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        out = ""
    agent, count = agent_patterns(), {}
    for message in out.split("\x01"):
        for name in models_of(message, agent):
            count[name] = count.get(name, 0) + 1
    return people, sorted(([n, c] for n, c in count.items()), key=lambda r: -r[1])


def authors(path=None):
    """({sha: login}, {PR number: login}): the GitHub account behind each
    commit of main (when its email is linked to one) and behind each merged PR.
    From the --authors file, or gh itself; empty when neither is there."""
    try:
        if path:
            d = json.loads(Path(path).read_text())
            return dict(d["shas"]), {int(n): l for n, l in d["prs"].items()}
        ask = lambda url, jq: [l.split("\t") for l in subprocess.run(
            ["gh", "api", "--paginate", f"repos/{REPO}/{url}", "-q", jq], capture_output=True, text=True,
            check=True, timeout=120).stdout.splitlines()]
        return (dict(ask("commits?per_page=100", ".[]|select(.author)|[.sha,.author.login]|@tsv")),
                {int(n): l for n, l in ask("pulls?state=closed&per_page=100",
                                           ".[]|select(.merged_at)|[.number,.user.login]|@tsv")})
    except (OSError, subprocess.SubprocessError, ValueError, KeyError, TypeError, AttributeError):
        return {}, {}


# Plain-words areas for the site: a file listed in AREA_FILES goes where it says,
# else the first pattern found in its path wins (src/ is organised by the
# original engine layers, not by what a player sees).
AREAS = (
    ("Sound and music", "playing sound effects and music", r"nusound|numusic|/sfx|radio|libvorbis|libogg|pc/nusound"),
    ("Rendering", "drawing the 3D world: models, textures, lighting, effects", r"nu3d|nulgt|nuvp|nuportal|d3d|nuspecial|lighting|fade|ripples|screen_|backdrop"),
    ("Maths", "vectors, matrices and geometry helpers", r"numath"),
    ("Files and saves", "reading game files and save games", r"nufile|nufpar|saveload|textload"),
    ("Engine core", "memory, timers, lists, input, the Windows layer", r"nucore|nuwin32|gamelib|pcbatman|batman/pc/|nuconsole|cnuconsole|openautomate"),
    ("Enemies and AI", "what enemies and companions do", r"/ai/|aiactions|aiconditions|aisys|traffic|bugpit"),
    ("Cutscenes and credits", "story scenes and the end credits", r"cutscene|credits"),
    ("Levels and hubs", "level setup, the hub, the world map, doors", r"level|hub|worldmap|area_|doors|terrain|collection|minikits|supercounter|scoremultiplier|arcade"),
    ("Menus and text", "menus, shops, on-screen text, cheats", r"menu|text_|shop|status|cheats|customiser|gamemessages"),
    ("Puzzles and gadgets", "buildable and interactive objects", r"giz|cable|sockpar|thermal|killobj|creaturecrate|bolts|techno|losehat"),
    ("Characters and movement", "playable characters, abilities and controls", r"players|characters|charconfig|flight|move_|specialmove|grabber|carrying|powerup|playeritems|gamepads|parts_"),
    ("Level editor tools", "tooling code left in the shipped game", r"edtools|edfile|definedlocators"),
)
AREA_REST = ("Everything else", "game code nobody has sorted yet")

# Files whose name says nothing, sorted by what their functions, their classes
# and their strings say (noted after each). A file with no one clear subject
# stays in AREA_REST.
AREA_FILES = {
    "Sound and music": (
        "batman/unk_0053a4b0",  # SoundQueue, WavReader
        "batman/unk_0053ac00",  # OggReader, pc\oggreader.cpp
        "batman/unk_004e3870",  # SetLevelSfxBits, sound effect names
        "gameapi/unk_00674d10",  # SpecialSfxLoad, UpdateSpecialSfx
    ),
    "Rendering": (
        "gameapi/unk_0058b6d0",  # real-time lights and fog: rtl*, EdRefRTL, EdRefFog
        "gameapi/unk_00584780",  # PART particle effects and emitters
        "gameapi/unk_005f7790",  # InitPartDebris, InitPartTable
        "batman/game_deb_unk",  # Debris* particle system
        "gameapi/unk_006710d0",  # cross fades and wipes between screens
        "gameapi/unk_005d77c0",  # motion streaks
        "batman/unk_0067c070",  # NuWind*: swaying foliage
        "batman/unk_0067b780",  # NuFadeObj*
        "batman/job_occlusion",  # JobOcc*: occlusion culling
        "batman/unk_0067a810",  # DynamicMaterialManager, HiresTextureManager
        "batman/unk_00512060",  # LightFlickerOverlay, LoadScreenDisplay
    ),
    "Maths": (
        "gameapi/utilities_unk",  # mostly angles, lines, splines, sphere overlaps
    ),
    "Files and saves": (
        "batman/unk_0067aeb0",  # saveload*, SaveGame
    ),
    "Engine core": (
        "batman/unk_0051e910",  # PC_INPUT_RUNTIME: keyboard, mouse and pad mappings
        "batman/unk_00524ff0",  # NuInitHardware, pcapi.cpp
        "batman/unk_005262c0",  # command line and window options
        "batman/unk_00529c30",  # PcDestroyPlatform, d3dApiCalls.cpp
        "gameapi/unk_005912b0",  # MemoryManager, ThingManager, NuStreamProcessManager
    ),
    "Enemies and AI": (
        "batman/unk_004117f0",  # Batman_GameAISysInit: AI path link types
        "gameapi/unk_00639330",  # SelectOpponent
        "gameapi/unk_0065d8a0",  # GameAntinode: what AI steers round
    ),
    "Cutscenes and credits": (
        "gameapi/unk_00651200",  # Credits_*
        "gameapi/unk_00670260",  # GizMiniCut_*, MiniCut_*
        "gameapi/unk_00674840",  # movie playback: movies\, .bik, .sub
    ),
    "Levels and hubs": (
        "batman/unk_0050bda0",  # per-level Reset/Update: ChemicalWorks, RooftopFlight, Slums
        "batman/unk_00506e80",  # EvilDocks, EvilHarbour, NastySewers
        "batman/unk_00501900",  # Cathedral levels
        "batman/unk_00511810",  # fairground level
        "batman/unk_00679840",  # WorldMapBase
        "batman/unk_0060d0d0",  # Levels_ConfigureList
        "gameapi/unk_00648950",  # Episodes
        "gameapi/unk_005fa140",  # Areas_Configure
        "gameapi/unk_0063feb0",  # Collection_Configure
        "gameapi/unk_0062d7c0",  # Missions
        "gameapi/objectsall_unk",  # LevelObjects_InitForLevel
    ),
    "Menus and text": (
        "batman/unk_004b18d0",  # MenuDraw*, save slots
        "batman/unk_004b69c0",  # MenuDrawMissions
        "batman/unk_004dbbc0",  # DrawPanel, Panel_Clear, button prompts
        "batman/unk_004782f0",  # status screen: MiniKit, TrueHero
        "batman/unk_00477dd0",  # hint alpha
        "batman/unk_004f9850",  # Text_SetLanguage
        "batman/unk_0059d680",  # Text_SetLanguage
        "gameapi/unk_005d4570",  # HintSys
        "gameapi/unk_00671b30",  # CustomiserInternal: the character customiser
    ),
    "Puzzles and gadgets": (
        "batman/unk_0040a860",  # Attracto_*
        "batman/unk_00481b80",  # GizAction_*
        "batman/unk_00485150",  # GizBombGen_*
        "batman/unk_0048a7c0",  # GizmoSys_*
        "batman/unk_0048eee0",  # GizPanel_*
        "batman/unk_004916c0",  # GizTorpMachine
        "batman/unk_004efef0",  # Signal_*
        "batman/unk_005a63c0",  # Techno_*
        "batman/unk_005b9e30",  # Lever_*
        "batman/unk_00608b00",  # PushBlock_*
        "gameapi/unk_005b2ce0",  # GizSpinner_*
        "gameapi/unk_005b6c50",  # GizObstacle_*
        "gameapi/unk_005c9ac0",  # Shard_*
        "gameapi/unk_005caa40",  # GizBuildIt_*
        "gameapi/unk_005dfcf0",  # Ledge_*
        "gameapi/unk_005fcc40",  # ZipUp_*
        "gameapi/unk_00603a30",  # GameAnimSet_*: what gizmos animate
        "gameapi/unk_00605640",  # Whipper_*
        "gameapi/unk_00629750",  # SecurityDoor_*
        "gameapi/unk_006334f0",  # GizmoPickup_*
        "gameapi/unk_00649780",  # TightRope_*
        "gameapi/unk_006573a0",  # Pulses_*
        "gameapi/unk_00662a10",  # GizSpecial_*
        "gameapi/unk_0066c280",  # Teleport_*
        "gameapi/unk_0066e490",  # Plug_*
        "gameapi/unk_0066f160",  # Portal_*
        "gameapi/unk_0066f570",  # edGizShadow
        "gameapi/unk_0066fa90",  # GizRandom_*
        "gameapi/unk_0066fe30",  # GizTimer_*
        "gameapi/unk_006763d0",  # Puzzle_*
    ),
    "Characters and movement": (
        "batman/unk_0041d1c0",  # player and creature reset, movement, drawing
        "batman/unk_0042f290",  # ElectricShock_MoveCode
        "batman/unk_004fbc90",  # vehicle torpedoes
        "batman/unk_005be5b0",  # the game object list: add, find, snap, flicker
        "batman/gameobjects_unk",  # TakeOver*, Tag*: swapping characters
        "gameapi/apiobject_unk",  # APICharacter*, APIObject*: models, animation
        "gameapi/unk_005a2950",  # GamePad rumble
        "gameapi/unk_005cf5c0",  # JumpCode, StartBigJump
        "gameapi/unk_005e23d0",  # ClimbObj_*, ledge terrain
        "gameapi/unk_006320d0",  # MovePlayer_Rails
        "gameapi/unk_00637650",  # Tag_*, take-over objects
        "gameapi/unk_00642690",  # SuperCarry_*
        "gameapi/unk_00663840",  # RideObject_*
    ),
    "Level editor tools": (
        "gameapi/unk_0058f4b0",  # rtleditor.cpp
        "gameapi/unk_0065e670",  # edSpline
        "gameapi/unk_0066ddd0",  # edbobs
    ),
}


def area_of(path):
    stem = (path or "").removeprefix("src/").removesuffix(".cpp")
    for i, (name, _, _) in enumerate(AREAS):
        if stem in AREA_FILES.get(name, ()):
            return i
    for i, (_, _, pat) in enumerate(AREAS):
        if re.search(pat, path or "", re.I):
            return i
    return len(AREAS)


def credits(funcs, lib, people, who=({}, {})):
    """(table, recent, sources): who got each function to FUNCTION, from main's
    history. A function counts for the commit (a squash-merged PR) that first
    gave it a non-STUB annotation, or did so again after it went back to STUB
    (moving it later changes nothing), and is credited to that commit's author, which
    is the PR's opener: the account GitHub ties to the commit, else the PR's
    opener (who: authors()), else a contributor of the same name. models_of
    adds the models. Only functions matched at HEAD count. table: [[name, login or
    None, functions, bytes, [models]]], most bytes first. recent: newest
    first [[unix time, sha, PR number or None, who, [models], functions, bytes,
    [first addresses]]], at most 12 entries. sources: [[name, url, functions,
    bytes]], whose code it was before we matched it: functions whose matching PR
    says it ported them from saga / saga-pc, and the Xiph libraries built from
    upstream source."""
    try:
        out = subprocess.run(
            ["git", "-C", str(ROOT), "log", "--first-parent", "-p", "-U0", "--no-renames", "--reverse",
             "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%B%x1f",
             "HEAD", "--", "src"], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return [], [], []
    agent, (by_sha, by_pr) = agent_patterns(), who
    logins = {p[0].lower(): p[0] for p in people}
    line = re.compile(r"^\+\s*//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
    owner, commits = {}, []  # addr -> index into commits, while matched
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, message, diff = chunk.split("\x1f", 6)
        add, stub = set(), set()
        for l in diff.splitlines():
            m = line.match(l)
            if m and (a := int(m.group(2), 16)) in funcs and a not in lib:
                (stub if m.group(1) == "STUB" else add).add(a)
        for a in stub - add:  # regressed
            owner.pop(a, None)
        won = [a for a in add if a not in owner]
        if not won:
            continue
        m = re.match(r"(?:\d+\+)?([\w-]+)@users\.noreply\.github\.com$", email)
        pr = re.search(r"\(#(\d+)\)$", subject)
        login = (m.group(1) if m else by_sha.get(sha) or (by_pr.get(int(pr.group(1))) if pr else None)
                 or logins.get(name.lower()))
        models = sorted(models_of(message, agent))
        commits.append([int(t), sha, int(pr.group(1)) if pr else None, login or name, bool(login), models, won,
                        "saga" if re.search(r"\bsaga", subject, re.I) else
                        "xiph" if re.search(r"libvorbis|libogg", subject, re.I) else None])
        for a in won:
            owner[a] = len(commits) - 1
    by, per = {}, defaultdict(list)
    for a, i in owner.items():
        per[i].append(a)
    for i, addrs in per.items():
        _, _, _, who, linked, models, _, _ = commits[i]
        r = by.setdefault(who.lower(), [who, who if linked else None, 0, 0, set()])
        r[2] += len(addrs)
        r[3] += sum(funcs[a][0] for a in addrs)
        r[4].update(models)
    table = sorted(([w, lg, n, b, sorted(ms)] for w, lg, n, b, ms in by.values()), key=lambda r: (-r[3], r[0].lower()))
    sources = []
    for key, name, url in (("saga", "opensaga.dev: saga and saga-pc", "https://github.com/opensagadev"),
                           ("xiph", "Xiph: libogg 1.1.3 and libvorbis 1.2.0", "https://xiph.org")):
        got = [a for i, addrs in per.items() if commits[i][7] == key for a in addrs]
        if got:
            sources.append([name, url, len(got), sum(funcs[a][0] for a in got)])
    recent = []
    for c in reversed(commits):
        addrs = sorted((a for a in c[6] if a in owner and commits[owner[a]] is c), key=lambda a: -funcs[a][0])
        if addrs:
            recent.append([c[0], c[1], c[2], c[3], c[5], len(addrs), sum(funcs[a][0] for a in addrs), addrs[:3]])
        if len(recent) == 12:
            break
    return table, recent, sources


def ready(n=12):
    """[[addr, effort, why]]: what `make next` would hand out, for the site."""
    sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/decomp-tools")]
    from annotated import brief
    w = brief.World()
    order, fuzzy = brief.ranked(w)
    return [[a, w.effort(a), "; ".join(brief.why(w, a, fuzzy))] for a in order[:n]]


# --- the whole exe: link.tsv --------------------------------------------------
LINK = ROOT / "tools/symbols/link.tsv"
LINK_GOG = ROOT / "tools/symbols/link-gog.tsv"
ZEROED = ".data zeroed"  # the end of .data that the file doesn't store (.bss)
AREA_LABELS = {
    ("headers", "headers"): "PE headers",
    (".text", "game"): "game code",
    (".text", "libraries"): "static libraries",
    (".text", "thunks"): "incremental-link jump table",
    (".text", "padding"): "padding and code not listed as the game's",
    ".rdata": "read-only data",
    ".data": "initialised globals",
    "strings": "strings",
    "functions": "vtables and function pointers",
    "eh": "exception handling tables",
    "debug": "debug directory",
    "other": "constants and tables",
    "padding": "padding to the section's end",
    (".idata", "all"): "import tables",
    (".shr", "all"): "shared section",
    ("CONST", "all"): "NVIDIA API names",
    (".rsrc", "RT_RCDATA"): "raw data resources",
    (".rsrc", "DATA"): "DATA resources",
    (".rsrc", "RT_ICON"): "icons",
    (".rsrc", "RT_GROUP_ICON"): "icon groups",
    (".rsrc", "RT_VERSION"): "version information",
    (".rsrc", "RT_MANIFEST"): "manifest",
    (".rsrc", "directory"): "resource directory and padding",
    (ZEROED, "all"): "globals that start as zero, which take no room in the file",
}


def exe_progress(funcs, lib, by, link=LINK):
    """{areas: [[section, what, size, done]], file: [done, size], steps}:
    what it takes for src/ to link into the original file. Game code is counted
    now, the rest is as of the last make refresh. Of LINK_GOG only areas and
    file mean anything: it counts no symbols."""
    areas, syms = [], defaultdict(int)
    for line in link.read_text(encoding="utf-8").splitlines():
        if line.startswith("#"):
            continue
        kind, *row = line.split("\t")
        if kind == "sym":
            syms[row[0], row[1]] = int(row[2])
            continue
        section, area, size, done = row[0], row[1], int(row[2]), int(row[3])
        if (section, area) == (".text", "game"):
            done = min(by[MATCHED][1], size)
        section = ZEROED if section == ".bss" else section
        label = AREA_LABELS.get((section, area)) or AREA_LABELS.get(area) or area
        areas.append([section, label, size, done])
    in_file = [a for a in areas if a[0] != ZEROED]

    def share(pick):
        got = [a for a in areas if pick(a[0])]
        return sum(a[3] for a in got), sum(a[2] for a in got)

    def refs(kind, *statuses):
        return sum(syms[kind, s] for s in statuses or ("ours", "spelled", "missing"))

    rest = lambda s: s not in (".text", ".rdata", ".data")
    text = lambda label: next((a[3], a[2]) for a in in_file if a[0] == ".text" and a[1] == label)
    linker = [a for a in in_file if rest(a[0]) or a[1] in (AREA_LABELS[".text", "thunks"],
                                                           AREA_LABELS[".text", "padding"])]
    file = (sum(a[3] for a in in_file), sum(a[2] for a in in_file))
    functions = sum(1 for a in funcs if a not in lib)
    # [group, title, what, done, total, unit]
    steps = [
        ["run", "game functions written", "matched, or a stub that compiles",
         by[MATCHED][0] + by[STUB][0], functions, ""],
        ["run", "globals defined", "globals src/ uses that some file also defines, not only declares",
         syms["data", "ours"], refs("data"), ""],
        ["run", "functions the linker finds", "functions src/ calls or points at that it also has",
         syms["function", "ours"], refs("function"), ""],
        ["run", "one signature per name", "of those src/ has, referred to by the signature that defines them",
         refs("data", "ours") + refs("function", "ours"),
         refs("data", "ours", "spelled") + refs("function", "ours", "spelled"), ""],
        ["same", ".text: game code", "functions matched byte for byte",
         *text(AREA_LABELS[".text", "game"]), "B"],
        ["same", ".text: static libraries", "the CRT and other libraries linked in",
         *text(AREA_LABELS[".text", "libraries"]), "B"],
        ["same", ".rdata", "strings, constants, vtables, exception tables", *share(lambda s: s == ".rdata"), "B"],
        ["same", ".data", "globals that start with a value", *share(lambda s: s == ".data"), "B"],
        ["same", ZEROED, "globals that start as zero: defined at the right address and size",
         *share(lambda s: s == ZEROED), "B"],
        ["same", "headers, .rsrc, .idata, .shr, CONST",
         "and .text's jump table and padding: nothing here to decompile",
         sum(a[3] for a in linker), sum(a[2] for a in linker), "B"],
    ]
    return {"areas": areas, "file": file, "steps": steps}


def write_badges(out, by, total, functions, areas, file):
    """The README's badges, drawn by the script all the games share. They go to
    the site, not into the repo: a number in a tracked file would conflict in
    every PR."""
    sys.path.append(str(ROOT / "tools/decomp-tools"))
    from report import badges
    got = [a for a in areas if a[0] in (".rdata", ".data")]
    shown = [badges.percent("exact", "exact match", 100 * by[MATCHED][1] / total),
             badges.count("functions", "functions matched", by[MATCHED][0], functions),
             badges.percent("data", "data", 100 * sum(a[3] for a in got) / sum(a[2] for a in got)),
             badges.percent("exe", "whole exe", 100 * file[0] / file[1])]
    for name, text in badges.files(shown).items():
        path = out / "badges" / Path(name).name
        path.parent.mkdir(exist_ok=True)
        path.write_text(text)


# --- data.json: everything the GitHub Pages site needs ------------------------
def split_files():
    """The files of manifest.py's LAYOUT_EXEMPT. Read, not imported: manifest
    needs pefile, which the workflows that build the site do not install."""
    tree = ast.parse((ROOT / "tools/manifest.py").read_text())
    return sorted(next(ast.literal_eval(n.value) for n in tree.body
                       if isinstance(n, ast.Assign) and getattr(n.targets[0], "id", None) == "LAYOUT_EXEMPT"))


def write_site(out, funcs, lib, names, state, saga, total, by, pct, hist, who, paid):
    where, src_name = {}, {}
    # the declarator after the annotation: past comments, #if 0 and statements
    # without a "(" (externs, data), up to its { or ;. A SYNTHETIC has no source
    # line: its name is on the annotation
    decl = re.compile(r"//\s*(?:FUNCTION|STUB):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)\n"
                      r"(?:\s*(?://|#).*\n|[^(\n]*[;{}].*\n)*\s*([^{;#()]*\([^{;#]*?)\s*[{;]")
    synth = re.compile(r"//\s*SYNTHETIC:\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)[ \t]+(\S.*)")
    for f, text in sources():
        for _, a in ANNOT.findall(text):
            where.setdefault(int(a, 16), f)
        for a, name in decl.findall(text) + synth.findall(text):
            src_name.setdefault(int(a, 16), " ".join(name.split()))
    code = {MATCHED: "m", STUB: "s", NAMED: "n", UNKNOWN: "u"}
    fuzzy = fuzzy_scores(stale=True)
    notes = stub_notes(state)
    home = homes({a: f for a, f in funcs.items() if a not in lib}, where)
    units = sorted(set(where.values()) | set(home.values()))
    unit = {u: i for i, u in enumerate(units)}
    rows = []
    for a in sorted(funcs):
        s, gname = funcs[a]
        st = code[state[a]] if state[a] in (MATCHED, STUB) else "l" if a in lib else code[state[a]]
        name = src_name.get(a) or names.get(a) or (None if gname.startswith(("FUN_", "thunk_")) else gname)
        short = (name or "").split("(")[0].split(" ")[-1].lstrip("*&_")
        stub = state[a] == STUB
        row = [a, s, st, name,
               unit[where[a]] if a in where else None,
               saga.get(short) if name else None,
               "confirmed" if METHOD.get(a) == "confirmed" else
               None if a in src_name else METHOD.get(a),
               fuzzy[a][0] if stub and a in fuzzy else None,
               notes[a][0] if stub else None,
               unit[home[a]] if a in home else None,
               1 if stub and a in fuzzy and not fuzzy[a][1] else None]
        while row[-1] is None:
            row.pop()
        rows.append(row)
    areas = [[n, d, 0, 0, 0, 0, 0, []] for n, d in [a[:2] for a in AREAS] + [AREA_REST]]
    for i, u in enumerate(units):
        areas[area_of(u)][7].append(i)
    gone = [f for fs in AREA_FILES.values() for f in fs if not (ROOT / f"src/{f}.cpp").exists()]
    if gone:
        print(f"STALE: AREA_FILES in tools/progress.py names no such file: {', '.join(gone)}")
    for a, (size, _) in funcs.items():
        if a not in lib:
            r = areas[area_of(where.get(a) or home.get(a))]
            r[2] += 1
            r[4] += size
            if state[a] == MATCHED:
                r[3] += 1
                r[5] += size
            elif state[a] == STUB:
                r[6] += size
    areas.sort(key=lambda r: (r[0] == AREA_REST[0], -r[4]))
    try:
        sha = subprocess.run(["git", "-C", str(ROOT), "rev-parse", "HEAD"], capture_output=True, text=True,
                             check=True).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        sha = None
    data = {
        "generated": datetime.date.today().isoformat(), "sha": sha, "repo": REPO,
        "text": GAME, "total": total, "pct": pct,
        "counts": {k: by[k][0] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "bytes": {k: by[k][1] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        # a function row: addr, size, state (m s n u l), name, unit it is
        # annotated in, saga body, how its name was paired, stub's fuzzy %,
        # stub's blocker, unit it probably belongs to, 1 when the
        # fuzzy % is from before its file last changed; trailing nulls dropped
        "units": units,
        # the files that are not one run of addresses
        "split": split_files(),
        "functions": rows,
        "blockers": [list(b[:3]) for b in BLOCKERS],
        "notes": {a: n for a, (_, n) in notes.items() if n},
        "history": hist,
        "people": who[0],
        "machines": who[1],
        # [name, what it is, functions, matched, bytes, matched bytes, stub bytes, [units]]
        "areas": areas,
        # [who, GitHub login or null, functions, bytes, models], most bytes first
        "credits": paid[0],
        # [time, sha, PR, who, models, functions, bytes, biggest addresses], newest first
        "recent": paid[1],
        # [name, url, functions, bytes]: code that was someone else's before we matched it
        "sources": paid[2],
        "next": ready(),
    }
    data["exe"] = exe_progress(funcs, lib, by)
    data["exe"]["gog"] = exe_progress(funcs, lib, by, LINK_GOG)["file"]
    shutil.copytree(ROOT / "site", out, dirs_exist_ok=True)
    (out / "data.json").write_text(json.dumps(data, separators=(",", ":")))
    write_badges(out, by, total, sum(a not in lib for a in funcs), data["exe"]["areas"], data["exe"]["file"])
    write_report(out, funcs, lib, names, state, where, home, src_name, fuzzy)


# --- report.json: objdiff progress report (recomp.fyi, decomp.dev) --------------
# Same numbers as data.json, in objdiff's report format (version 2, JSON): one
# unit per source file, todo functions under the file they probably belong to
# (homes()) or "unassigned". link.tsv counts data per area of the exe, not per
# unit, so every data measure here is 0.
# CI uploads it as the artifact LEGOBatman_report (progress.yml).
def write_report(out, funcs, lib, names, state, where, home, src_name, fuzzy):
    def measures(items, units=()):
        """items: [(size, fuzzy %, matched)]; units: [complete?] of the units under it."""
        code = sum(s for s, _, _ in items)
        done = sum(s for s, _, m in items if m)
        fz = sum(s * p for s, p, _ in items)
        cu = [u for u in units if u]
        n = len(items)
        pc = lambda x, t: round(100.0 * x / t, 4) if t else 0.0
        return {
            "fuzzy_match_percent": round(fz / code, 4) if code else 0.0,
            "total_code": code, "matched_code": done, "matched_code_percent": pc(done, code),
            "total_data": 0, "matched_data": 0, "matched_data_percent": 0.0,
            "total_functions": n, "matched_functions": sum(1 for _, _, m in items if m),
            "matched_functions_percent": pc(sum(1 for _, _, m in items if m), n),
            "complete_code": 0, "complete_code_percent": 0.0,
            "complete_data": 0, "complete_data_percent": 0.0,
            "total_units": len(units), "complete_units": len(cu),
        }

    by_unit = defaultdict(list)  # unit name -> [(addr, size, fuzzy %, matched)]
    for a, (size, gname) in sorted(funcs.items()):
        if a in lib:
            continue
        m = state[a] == MATCHED
        p = 100.0 if m else fuzzy[a][0] if state[a] == STUB and a in fuzzy else 0.0
        by_unit[where.get(a) or home.get(a) or "unassigned"].append((a, size, p, m))
    annotated = set(where.values())
    units, all_items, flags = [], [], []
    for name in sorted(by_unit):
        fs = by_unit[name]
        items = [(s, p, m) for _, s, p, m in fs]
        complete = name in annotated and all(m for _, _, _, m in fs)
        ms = measures(items, [complete])
        if complete:
            ms["complete_code"], ms["complete_code_percent"] = ms["total_code"], 100.0
        sec = {"name": ".text", "size": ms["total_code"], "fuzzy_match_percent": ms["fuzzy_match_percent"]}
        funcs_out = []
        for a, s, p, _ in fs:
            n = src_name.get(a) or names.get(a) or funcs[a][1]
            funcs_out.append({"name": n, "size": s, "fuzzy_match_percent": round(p, 4),
                              "metadata": {"virtual_address": a}})
        meta = {"complete": complete}
        if name in annotated:
            meta["source_path"] = name
        units.append({"name": name, "measures": ms, "sections": [sec], "functions": funcs_out, "metadata": meta})
        all_items += items
        flags.append(complete)
    total = measures(all_items, flags)
    for u in units:
        if u["metadata"]["complete"]:
            total["complete_code"] += u["measures"]["total_code"]
    total["complete_code_percent"] = round(100.0 * total["complete_code"] / total["total_code"], 4) \
        if total["total_code"] else 0.0
    (out / "report.json").write_text(json.dumps(
        {"measures": total, "units": units, "version": 2, "categories": []}, separators=(",", ":")))


def main(argv):
    if "--functions" in argv:
        refresh_functions(argv[argv.index("--functions") + 1])
        return
    refresh = "--refresh" in argv
    if refresh and not EXE.exists():
        sys.exit(f"progress: --refresh measures the original; {EXE} is missing")
    funcs, lib, names, state = load(refresh=refresh)
    total, by, pct = summary(funcs, lib, state)
    print(f"{by[MATCHED][0]} functions matched, {by[MATCHED][1]:,} / {total:,} bytes of game code "
          f"({pct:.2f}%); {by[STUB][0]} stubs; {by[NAMED][0]} named todo; {by[UNKNOWN][0]} unnamed todo.")
    for name, link in (("LEGOBatman.exe", LINK), ("LEGOBatmanGOG.exe", LINK_GOG)):
        done, size = exe_progress(funcs, lib, by, link)["file"]
        print(f"{name}: {done:,} / {size:,} bytes come out of src/ ({100 * done / size:.2f}%).")
    outside = sorted(a for a in state if a not in funcs)
    if outside:
        print(f"NOT COUNTED: {len(outside)} annotated functions outside the game code this counts "
              f"(GAME in tools/progress.py), first {outside[0]:08x}.")
    if refresh:
        refresh_fuzzy(funcs)
    scored = fuzzy_scores(stale=True)
    stubs = [a for a, s in state.items() if s == STUB]
    current = sum(1 for a in stubs if scored.get(a, (0, False))[1])
    never = sum(1 for a in stubs if a not in scored)
    print(f"stub scores: {current} current, {len(stubs) - current - never} from before their file last "
          f"changed, {never} never scored (make refresh, where orig/ has the exe).")
    if "--write" in argv:
        i = argv.index("--write") + 1
        out = Path(argv[i]) if i < len(argv) and not argv[i].startswith("--") else ROOT / "build/site"
        out.mkdir(parents=True, exist_ok=True)
        saga = saga_bodies()
        pc = saga_pc()
        who = crew(argv[argv.index("--contributors") + 1] if "--contributors" in argv else None)
        accounts = authors(argv[argv.index("--authors") + 1] if "--authors" in argv else None)
        write_site(out, funcs, lib, names, state, saga, total, by, pct, history(funcs, lib), who,
                   credits(funcs, lib, who[0], accounts))
        write_todo(out, funcs, state, names, saga, by, pc)
        print(f"site: {out}/index.html, todo: {out}/todo.md")
    if "--complete" in argv and (left := unmatched(state)):
        sys.exit(f"progress: {len(left)} game functions are not matched: "
                 + ", ".join(f"{a:#010x}" for a in left[:10]) + (" ..." if left[10:] else ""))


if __name__ == "__main__":
    main(sys.argv[1:])

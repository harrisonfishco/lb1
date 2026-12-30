#!/usr/bin/env python3
"""Progress: map and todo list, from config/symbols.csv and src/.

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
  tools/symbols/sizes.tsv       sizes of functions in src/ where ghidra has
                                none or not the real one
  tools/symbols/manifest.tsv    the least length each function can have
  tools/symbols/fuzzy.tsv       stub fuzzy %, keyed by source sha1
  tools/symbols/pc-names.csv    PC <-> Mac 1.0.1 names
  docs/linkmap.md               leaked source-file anchors
  tools/symbols/link.tsv        how much of the whole exe src/ produces, per
                                area, and what a link lacks (tools/decomp.py linkstat)
  tools/symbols/link-gog.tsv    the same areas of GOG's exe
  tools/symbols/exe-map.tsv     what every byte of the exe is, and which of
                                them src/ produces (linkstat; the site's map)
  config/symbols.csv            the functions src/ has, each with its file
  src/**                        how each is declared (the site's names)
  brain/fn/*.md                 what each stub waits on (the site's stub board)
  git history of both           the site's progress chart, recent matches, and who matched what
                                (author of each squash-merged PR; models from the Co-Authored-By
                                and Generated-by lines that match .github/agent-trailers.txt)
  ref/saga/src (optional)       marks todo items that already have a saga body
  ref/saga-pc/matching.json     (optional) the same for saga-pc, with its match status

Library functions (FID/EH-named by ghidra) are excluded from the denominator.
"""
import ast, bisect, csv, datetime, json, os, re, shutil, subprocess, sys
from collections import defaultdict
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE / d) for d in (".", "decomp-tools")]
if not (HERE / "decomp-tools/annotated/counting.py").is_file():
    sys.exit("tools/decomp-tools is empty or old: run git submodule update --init tools/decomp-tools")

ROOT = HERE.parent
REPO = "opensagadev/lb1"  # where the issues and the site live, also for forks
MODULE = "LEGOBATMAN"
# Game code in .text (docs/recon.md). The CRT and the other static libraries
# lie between the two: the linker put the editor library (gameapi/edtools,
# gameapi/edlevel) behind them. A function outside both is not counted,
# and main() says so.
GAME = ((0x00401000, 0x0073C8FB), (0x007958E0, 0x007A4DE8))
FUNCS = ROOT / "tools/symbols/functions.tsv"
LINKMAP = ROOT / "docs/linkmap.md"
SITE = "https://lb1.dev"
EXE = Path(os.environ.get("EXE", ROOT / "orig/LEGOBatman.exe"))
SIZES = ROOT / "tools/symbols/sizes.tsv"
FUZZY = ROOT / "tools/symbols/fuzzy.tsv"
MANIFEST = ROOT / "tools/symbols/manifest.tsv"

METHOD = {}                   # addr -> how its name was paired (tools/macnames.py)
WEAK = ("order", "gapfill")
# Static-library code inside GAME that ghidra left as FUN_:
# 0x532846 NvAPI_Initialize of NVIDIA's nvapi.lib. Hand-written asm (pushad,
# popad) that fills the table at 0x94e8d0 through nvapi_QueryInterface.
# 0x53249a the same of a second copy: it loads "nvapi.dll", asks
# nvapi_QueryInterface for 0x0150e828 (NvAPI_Initialize) and fills the table at
# 0x94e490 whose `jmp [table]` thunks start at 0x53251a.
LIBRARY = {0x0053249a, 0x00532846}
SYMBOL_FILE = ROOT / "config/symbols.csv"  # the address of every function and variable of src/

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


def read_names():
    """{address: name} of the Mac build's names. Fills METHOD."""
    names = {}
    for r in csv.DictReader(open(ROOT / "tools/symbols/pc-names.csv")):
        names[int(r["pc_addr"], 16)] = r["demangled"]
        METHOD[int(r["pc_addr"], 16)] = r["method"]
    return names


sys.modules.setdefault("progress", sys.modules[__name__])  # one copy for both, also as a command
from annotated.counting import *  # noqa: E402,F403
from annotated.counting import (MATCHED, NAMED, STUB, UNKNOWN, fuzzy_scores, saga_bodies, sources, start, unmatched,
                                write_todo)  # noqa: E402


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
    """{addr: path} for functions src/ lacks: the file both present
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
# a function's row in config/symbols.csv: a variable's has no size
ROW = re.compile(r"^(0x[0-9a-fA-F]{8}),[^,\n]*,[1-9]", re.M)


def rows_of(text):
    return [int(a, 16) for a in ROW.findall(text)]


def history(funcs, lib, samples=90):
    """[[unix time, sha, functions matched, bytes matched, stubs, bytes of the
    exe besides them]], oldest first: the functions main had at the last
    commit of each day and at `samples` commits spread over its history, sized
    as known today, and what its link.tsv said of the rest of the file (None
    before it was measured). Empty without git, one entry in a shallow clone.
    A commit without config/symbols.csv has them in comments in src/."""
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
        kind = {}
        try:
            for a in rows_of(git("show", f"{sha}:{SYMBOL_FILE.relative_to(ROOT)}")):
                if a in funcs and a not in lib:
                    kind[a] = MATCHED
        except subprocess.SubprocessError:  # before the symbol file
            pass
        try:
            hits = kind and "" or git("grep", "-hoE", r"(FUNCTION|SYNTHETIC|STUB):[[:space:]]*LEGOBATMAN[[:space:]]+0x[0-9a-fA-F]+",
                       sha, "--", "src")
        except subprocess.SubprocessError:  # nothing annotated yet
            hits = ""
        for line in hits.splitlines():
            a = int(line.rsplit("0x", 1)[1], 16)
            if a in funcs and a not in lib and kind.get(a) != MATCHED:
                kind[a] = STUB if line.startswith("STUB") else MATCHED
        done = [a for a, k in kind.items() if k == MATCHED]
        try:
            rest = [l.split("\t") for l in git("show", f"{sha}:{LINK.relative_to(ROOT)}").splitlines()]
            rest = sum(int(r[4]) for r in rest if r[0] == "bytes" and r[1] != ".bss")  # the game's code has none there
        except subprocess.SubprocessError:
            rest = None
        out.append([int(t), sha, len(done), sum(funcs[a][0] for a in done), len(kind) - len(done), rest])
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
        "batman/unk_0060d0d0",  # Levels_ConfigureList, LevelObjects_InitForLevel
        "gameapi/unk_00648950",  # Episodes
        "gameapi/unk_005fa140",  # Areas_Configure
        "gameapi/unk_0063feb0",  # Collection_Configure
        "gameapi/unk_0062d7c0",  # Missions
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


def opener(people, who):
    """f(sha, name, email, subject) -> (login or None, PR number or None) of
    whoever opened the PR a commit of main is: the account GitHub ties to the
    commit, else the PR's opener (who: authors()), else a contributor of the
    same name."""
    by_sha, by_pr = who
    logins = {p[0].lower(): p[0] for p in people}

    def opened(sha, name, email, subject):
        m = re.match(r"(?:\d+\+)?([\w-]+)@users\.noreply\.github\.com$", email)
        pr = re.search(r"\(#(\d+)\)$", subject)
        pr = int(pr.group(1)) if pr else None
        return (m.group(1) if m else by_sha.get(sha) or by_pr.get(pr) or logins.get(name.lower())), pr
    return opened


def changes(people, who, most=14):
    """The latest commits of main, newest first: [[unix time, sha, PR number or
    None, who, [models], what changed]]."""
    try:
        out = subprocess.run(["git", "-C", str(ROOT), "log", "--first-parent", f"-{most}",
                              "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%B", "HEAD"],
                             capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return []
    agent, opened, rows = agent_patterns(), opener(people, who), []
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, message = chunk.split("\x1f", 5)
        login, pr = opened(sha, name, email, subject)
        rows.append([int(t), sha, pr, login or name, sorted(models_of(message, agent)),
                     re.sub(r" \(#\d+\)$", "", subject)])
    return rows


def credits(funcs, lib, people, who=({}, {})):
    """(table, sources): who matched each function, from main's history. A
    function counts for the commit (a squash-merged PR) that first gave it a
    row in config/symbols.csv or, before that file, a non-STUB annotation in
    src/, or did so again after it went back to STUB (moving or renaming it
    later changes nothing), and is credited to that commit's opener(). models_of adds the models. Only functions matched at HEAD count.
    table: [[name, login or None, functions, bytes, [models]]], most bytes
    first. sources: [[name, url, functions,
    bytes]], whose code it was before we matched it: functions whose matching PR
    says it ported them from saga / saga-pc, and the Xiph libraries built from
    upstream source."""
    try:
        out = subprocess.run(
            ["git", "-C", str(ROOT), "log", "--first-parent", "-p", "-U0", "--no-renames", "--reverse",
             "--format=%x01%H%x1f%at%x1f%an%x1f%ae%x1f%s%x1f%B%x1f",
             "HEAD", "--", "src", str(SYMBOL_FILE.relative_to(ROOT))], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.SubprocessError):
        return [], []
    agent, opened = agent_patterns(), opener(people, who)
    line = re.compile(r"^\+\s*//\s*(FUNCTION|STUB|SYNTHETIC):\s*LEGOBATMAN\s+0x([0-9a-fA-F]+)")
    owner, commits = {}, []  # addr -> index into commits, while matched
    for chunk in out.split("\x01")[1:]:
        sha, t, name, email, subject, message, diff = chunk.split("\x1f", 6)
        add, stub = set(), set()
        for l in diff.splitlines():
            m = line.match(l)
            if m and (a := int(m.group(2), 16)) in funcs and a not in lib:
                (stub if m.group(1) == "STUB" else add).add(a)
            elif l.startswith("+0x"):
                add.update(a for a in rows_of(l[1:]) if a in funcs and a not in lib)
        for a in stub - add:  # regressed
            owner.pop(a, None)
        won = [a for a in add if a not in owner]
        if not won:
            continue
        login, _ = opened(sha, name, email, subject)
        commits.append([login or name, bool(login), sorted(models_of(message, agent)),
                        "saga" if re.search(r"\bsaga", subject, re.I) else
                        "xiph" if re.search(r"libvorbis|libogg", subject, re.I) else None])
        for a in won:
            owner[a] = len(commits) - 1
    by, per = {}, defaultdict(list)
    for a, i in owner.items():
        per[i].append(a)
    for i, addrs in per.items():
        who, linked, models, _ = commits[i]
        r = by.setdefault(who.lower(), [who, who if linked else None, 0, 0, set()])
        r[2] += len(addrs)
        r[3] += sum(funcs[a][0] for a in addrs)
        r[4].update(models)
    table = sorted(([w, lg, n, b, sorted(ms)] for w, lg, n, b, ms in by.values()), key=lambda r: (-r[3], r[0].lower()))
    sources = []
    for key, name, url in (("saga", "opensaga.dev: saga and saga-pc", "https://github.com/opensagadev"),
                           ("xiph", "Xiph: libogg 1.1.3 and libvorbis 1.2.0", "https://xiph.org")):
        got = [a for i, addrs in per.items() if commits[i][3] == key for a in addrs]
        if got:
            sources.append([name, url, len(got), sum(funcs[a][0] for a in got)])
    return table, sources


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
    """{areas: [[section, what, size, done]], file: [done, size], steps:
    [[title, what, done, size]]}: how much of the original file src/ gives.
    Game code is counted now, the rest is as of the last make refresh."""
    areas = []
    for line in link.read_text(encoding="utf-8").splitlines():
        kind, *row = line.split("\t")
        if kind != "bytes":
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

    rest = lambda s: s not in (".text", ".rdata", ".data")
    text = lambda label: next((a[3], a[2]) for a in in_file if a[0] == ".text" and a[1] == label)
    linker = [a for a in in_file if rest(a[0]) or a[1] in (AREA_LABELS[".text", "thunks"],
                                                           AREA_LABELS[".text", "padding"])]
    file = (sum(a[3] for a in in_file), sum(a[2] for a in in_file))
    steps = [
        ["The game's code", "every function, byte for byte", *text(AREA_LABELS[".text", "game"])],
        ["Read-only data", ".rdata: strings, constants, vtables, exception tables", *share(lambda s: s == ".rdata")],
        ["Globals", ".data: the ones that start with a value", *share(lambda s: s == ".data")],
        ["Zeroed globals", "defined at the right address and size; they take no room in the file",
         *share(lambda s: s == ZEROED)],
        ["Libraries", "Microsoft's and NVIDIA's code: linked in, not compared yet",
         *text(AREA_LABELS[".text", "libraries"])],
        ["The linker's share", "headers, resources, import and jump tables, padding",
         sum(a[3] for a in linker), sum(a[2] for a in linker)],
    ]
    return {"areas": areas, "file": file, "steps": steps}


MAP = ROOT / "tools/symbols/exe-map.tsv"
GLOBALS = ROOT / "tools/symbols/data.tsv"


def spoken(symbol):
    """A global's name without its decoration."""
    if m := re.match(r"\?\?_7(\w+)@@6B", symbol):
        return m.group(1) + " vtable"
    if m := re.match(r"\?(\w+)@((?:\w+@)*)@[0-9]", symbol):
        return "::".join([*m.group(2).split("@")[-2::-1], m.group(1)])
    return re.sub(r"^_(?=[A-Za-z_])", "", symbol)


def exe_map(units):
    """{sections: [[name, address, bytes in the file]], kinds: [[section, what]],
    runs: [[bytes since the last run's end, size, kind, 1 if src/ makes it, name,
    index into units]]}: everything in Steam's exe but the game's functions, by
    address, as of the last make refresh. A global src/ gives a size is one run,
    made only if all of it is; the others start a run. Trailing empties dropped."""
    sections, runs = [], []
    for line in MAP.read_text(encoding="utf-8").splitlines():
        kind, *r = line.split("\t")
        if kind == "section":
            sections.append([r[0], int(r[1], 16), int(r[3])])
        elif kind == "run":
            runs.append([int(r[0], 16), int(r[0], 16) + int(r[1]), r[2], len(r) > 3])
    section = lambda a: next(s[0] for s in sections if s[1] <= a < s[1] + s[2])
    unit = {u: i for i, u in enumerate(units)}
    named = []
    for line in GLOBALS.read_text(encoding="utf-8").splitlines():
        if not line.startswith("#"):
            a, size, name, sec, *src = line.split("\t")
            if sec != ".bss":
                named.append((int(a, 16), 0 if size == "-" else int(size), spoken(name), unit.get(src[0]) if src else None))
    named.sort()
    out, i = [], 0  # [start, end, area, made, name, unit]
    starts = [n[0] for n in named]
    for lo, hi, area, made in runs:
        while lo < hi:
            i = bisect.bisect_right(starts, lo) - 1
            a, size, name, src = named[i] if i >= 0 else (0, 0, None, None)
            after = starts[i + 1] if i + 1 < len(starts) else hi
            inside = i >= 0 and (lo == a or lo < a + size)
            end = min(hi, after, a + size if inside and size else hi)
            row = [lo, end, area, made, name if inside else None, src if inside else None, a if inside else None]
            if inside and out and out[-1][6] == a and out[-1][1] == lo:  # the same global goes on
                out[-1][1], out[-1][3] = end, out[-1][3] and made
            else:
                out.append(row)
            lo = end
    kinds, rows, at = {}, [], 0
    for lo, hi, area, made, name, src, _ in out:
        sec = section(lo)
        row = [lo - at, hi - lo, kinds.setdefault((sec, AREA_LABELS.get((sec, area)) or AREA_LABELS.get(area) or area),
                                                  len(kinds)), int(made), name, src]
        while row[-1] is None or len(row) == 4 and not row[-1]:
            row.pop()
        rows.append(row)
        at = hi
    return {"sections": sections, "kinds": list(kinds), "runs": rows}


def write_badges(out, by, total, functions, areas, file):
    """The README's badges, drawn by the script all the games share. They go to
    the site, not into the repo: a number in a tracked file would conflict in
    every PR."""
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


# a definition or a declaration: from the start of its line to its { or ;, with what a constructor initialises
DEFINITION = re.compile(r"^[ \t]*(?!(?:return|else|if|for|while|switch|do|case|typedef|extern(?! \"C\"))\b)"
                        r"((?:__declspec\(\w+\)|[\w:~<>*&, \t\n]|extern \"C\")*?((?:\w+(?:<[^<>;{}()]*>)?::)*(?!__declspec)(?:~?\w+|operator[^\w(;]+|operator \w+))"
                        r"[ \t]*\((?![^()]*\)[ \t]*\()[^;{}#]*?\)[^;{}#()=]*?(?::[^:;{}#][^;{}#]*?)?)\s*([{;])", re.M)
NOT_CODE = re.compile(r"//.*|^[ \t]*#(?:.*\\\n)*.*", re.M)
INCLUDED = re.compile(r'^[ \t]*#[ \t]*include[ \t]+"([^"]+\.(?:c|cpp))"', re.M)
SPECIAL = {"?_G": "`scalar deleting destructor'", "?_E": "`vector deleting destructor'"} | {"?" + code: "operator" + sign for code, sign in {
    "2": " new", "3": " delete", "4": "=", "8": "==", "9": "!=", "A": "[]", "D": "*", "E": "++", "F": "--", "G": "-", "H": "+", "I": "&", "T": "^", "U": "|",
    "K": "/", "M": "<", "R": "()", "X": "*=", "Y": "+=", "Z": "-=", "_U": " new[]", "_V": " delete[]"}.items()}


def plain(symbol):
    """The name in a symbol, without its parameters, or None."""
    from annotated.counting import msvc_short
    if m := re.match(r"\?(\?(?:_[GEUV]|[2-489ADEFGHIKMRTUXYZ]))((?:\w+@)*)@", symbol):
        return "::".join([*m.group(2).split("@")[-2::-1], SPECIAL[m.group(1)]])
    if m := re.match(r"\?\?\$(\w+)@", symbol):  # a function template's
        return m.group(1) + "<>"
    if m := re.match(r"\?(\?(?:_[GEUV]|\w)|\w+@)\?\$(\w+)@([^@]*)@", symbol):  # a class template's member, with its first argument
        method, template, first = m.groups()
        own = {"?0": template, "?1": "~" + template}.get(method) or SPECIAL.get(method) or method.removesuffix("@")
        first = re.sub(r"^(?:P[AB])?[UV]", "", first)
        return f"{template}<{first}>::{own}" if len(first) > 1 else f"{template}::{own}"
    return None if "?$" in symbol else re.sub(r"@\d+$", "", msvc_short(symbol) or "") or None


def written_in(path, texts):
    """The files a compiled file is made of: itself and the .c and .cpp files it includes."""
    out = [path]
    for name in INCLUDED.findall(texts.get(path, "")):
        for base in (os.path.dirname(path), "src"):
            if (there := os.path.normpath(os.path.join(base, name))) in texts and there not in out:
                out += [p for p in written_in(there, texts) if p not in out]
                break
    return out


def shown(names):
    """({address: file}, {address: name}): where each function of config/symbols.csv is written, and as what: as it is
    defined there, or what its symbol says where the compiler wrote it. Functions of one name in a file
    (overloads) stand in the order of their addresses; if there are more of them than functions, none is picked. One that a
    header defines is only declared in the file."""
    from annotated.symbols import placed
    texts = dict(sources())
    defined = {}  # file -> {(name, "{" or ";"): [definition or declaration]}
    for path, text in texts.items():
        of = defined[path] = defaultdict(list)
        for whole, name, end in DEFINITION.findall(NOT_CODE.sub("", text)):
            whole = " ".join(whole.split())
            if end == ";" and not re.search(r"[ *&]", whole.split("(")[0]):  # a call
                continue
            for key in {re.sub(r"\s+", " ", name).lstrip("_"), name.split("::")[-1].lstrip("_")}:
                if whole not in of[key, end]:
                    of[key, end].append(whole)
    where, src_name, wanted, pieces = {}, {}, defaultdict(list), {}
    for a, (path, symbol) in sorted(placed().items()):
        where[a] = path
        name = plain(symbol)
        wanted[path, name].append(a)
        if name := name if name and "<" not in name else names.get(a) or name:
            src_name[a] = name
    for (path, name), addrs in wanted.items():
        if name is None or "<" in name or "`" in name:
            continue
        if path not in pieces:
            pieces[path] = written_in(path, texts)
        for key in ((n, end) for end in "{;" for n in dict.fromkeys((name, name.split("::")[-1]))):
            found = [(piece, whole) for piece in pieces[path] for whole in defined[piece].get(key, [])]
            if found:
                break
        if len(found) in (1, len(addrs)):
            for a, (piece, whole) in zip(addrs, found * (len(addrs) if len(found) == 1 else 1)):
                where[a] = piece
                if ("::" in name) == ("::" in whole.split("(")[0]):  # else it stands in its class, whose name it lacks
                    src_name[a] = whole
        elif len({piece for piece, _ in found}) == 1:
            where.update(dict.fromkeys(addrs, found[0][0]))
    return where, src_name


def write_site(out, funcs, lib, names, state, saga, total, by, pct, hist, who, paid, log):
    where, src_name = shown(names)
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
        "generated": datetime.datetime.now(datetime.timezone.utc).isoformat(timespec="seconds"), "sha": sha, "repo": REPO,
        "total": total, "pct": pct,
        "counts": {k: by[k][0] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        "bytes": {k: by[k][1] for k in (MATCHED, STUB, NAMED, UNKNOWN)},
        # a function row: addr, size, state (m s n u l), name, unit it is
        # in, saga body, how its name was paired, stub's fuzzy %,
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
        # [time, sha, PR, who, models, what changed], newest first
        "changes": log,
        # [name, url, functions, bytes]: code that was someone else's before we matched it
        "sources": paid[1],
    }
    data["exe"] = exe_progress(funcs, lib, by)
    data["exe"]["gog"] = exe_progress(funcs, lib, by, LINK_GOG)
    data["map"] = exe_map(units)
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


def write_todo_list(path, funcs, state, names, by):
    if by[STUB][0] + by[NAMED][0] + by[UNKNOWN][0]:
        write_todo(path, [
            "# todo",
            "",
            "Generated by `tools/progress.py` from `src/` on every push to main. A",
            "function disappears from here once it has a row in `config/symbols.csv`;",
            "`make new` picks from this list. Functions whose name is known",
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
        ], funcs, state, names)
        return
    path.write_text("\n".join([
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
    ]))


def main(argv):
    funcs, lib, names, state, total, by, pct = start(argv, lambda funcs, lib, by: [
        (name, *exe_progress(funcs, lib, by, link)["file"])
        for name, link in (("LEGOBatman.exe", LINK), ("LEGOBatmanGOG.exe", LINK_GOG))])
    if "--write" in argv:
        i = argv.index("--write") + 1
        out = Path(argv[i]) if i < len(argv) and not argv[i].startswith("--") else ROOT / "build/site"
        out.mkdir(parents=True, exist_ok=True)
        who = crew(argv[argv.index("--contributors") + 1] if "--contributors" in argv else None)
        accounts = authors(argv[argv.index("--authors") + 1] if "--authors" in argv else None)
        write_site(out, funcs, lib, names, state, saga_bodies(), total, by, pct, history(funcs, lib), who,
                   credits(funcs, lib, who[0], accounts), changes(who[0], accounts))
        write_todo_list(out / "todo.md", funcs, state, names, by)
        print(f"site: {out}/index.html, todo: {out}/todo.md")
    if "--complete" in argv and (left := unmatched(state)):
        sys.exit(f"progress: {len(left)} game functions are not matched: "
                 + ", ".join(f"{a:#010x}" for a in left[:10]) + (" ..." if left[10:] else ""))


if __name__ == "__main__":
    main(sys.argv[1:])

#!/usr/bin/env python3
"""Which build of the game is meant: the one place that decides it.

    tools/builds.py [--installed]   the build (steam or gog), its exe and its
                                    play directory, a line each (tools/play.sh)
    tools/builds.py --verify        "<exe>: OK (Steam)" (make verify)

Both fail unless the exe is that build's by orig/checksum.sha1. LB1_VERSION=
steam or gog (make VERSION=) asks for a build and EXE= names its file. Without
either it is that of orig/LEGOBatman.exe, or of orig/LEGOBatmanGOG.exe if only
that one is there. --installed, for playing, looks first at the game in
GAME_DIR (./game): its build, if orig/ has that exe too.
"""
import hashlib
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ORIG = Path(os.environ.get("ORIG") or ROOT / "orig")
EXES = {"steam": "LEGOBatman.exe", "gog": "LEGOBatmanGOG.exe"}  # as orig/checksum.sha1 names them
NAMES = {"steam": "Steam", "gog": "GOG"}


def build_of(path):
    """"steam" or "gog"; None for any other file, or none."""
    try:
        sha1 = hashlib.sha1(Path(path).read_bytes()).hexdigest()
    except OSError:
        return None
    known = dict(line.split("  ", 1) for line in (ROOT / "orig/checksum.sha1").read_text().splitlines())
    return next((build for build, name in EXES.items() if known.get(sha1) == f"orig/{name}"), None)


def exe_for(build):
    """Where orig/ has the exe of `build`. GOG's may go by either name."""
    own = ORIG / EXES[build]
    return own if own.exists() else ORIG / EXES["steam"]


def pick(installed=False):
    """(build, its exe). The exe need not exist or be right: see build_of()."""
    want = os.environ.get("LB1_VERSION")
    if want and want not in EXES:
        sys.exit(f"builds: LB1_VERSION={want}: it is steam or gog")
    if exe := os.environ.get("EXE"):
        return want or build_of(exe) or "steam", Path(exe)
    if want:
        return want, exe_for(want)
    if installed:
        game = build_of(Path(os.environ.get("GAME_DIR") or ROOT / "game") / EXES["steam"])
        if game and build_of(exe_for(game)) == game:
            return game, exe_for(game)
    for name in EXES.values():  # Steam's first
        if (ORIG / name).exists():
            return build_of(ORIG / name) or "steam", ORIG / name
    return "steam", ORIG / EXES["steam"]


def play_dir(build):
    """The copy of the game that is played, its wine prefix and its sessions."""
    return Path(os.environ.get("PLAY") or ROOT / ("play/gog" if build == "gog" else "play"))


def main(argv):
    build, exe = pick("--installed" in argv)
    if build_of(exe) != build:
        sys.exit(f"builds: {exe} is missing or is not the {NAMES[build]} exe (orig/checksum.sha1, orig/README.md)")
    if "--verify" in argv:
        print(f"{os.path.relpath(exe)}: OK ({NAMES[build]})")
    else:
        print(build, exe, play_dir(build), sep="\n")


if __name__ == "__main__":
    main(sys.argv[1:])

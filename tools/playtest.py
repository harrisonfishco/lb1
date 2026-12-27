#!/usr/bin/env python3
"""Run tools/hybrid.py's exe unattended, without a window, and say how it went.

    tools/playtest.py [--secs N] [--replay REC] [--bisect]
                      [--skip ADDR[,ADDR...]] [--no-stubs]

The game runs for --secs in gamescope's headless backend, fed the recording of
--replay (a play/logs/*.rec) and after it, or without one, a pad that taps
through menus and walks around. --secs is 240 without a recording (the first
level starts after about two minutes), else half as long again as the recorded
session, 120 at least. Verdict, from the session's log:

  crashed        a fault, with the function and its callers
  hung           no frame and no pad read for a minute; the function it stalls
                 in, or the nearest caller, and its callers
  alive          still running at the time limit
  exited early   the process ended by itself (see build/playtest.out)

Exits 0 only if alive. --bisect: if it is not, find the functions behind it by
leaving parts of them to the original, and print the lines that keep them out in
tools/hybrid-skip.txt. It looks at the linked STUBs, or, if it fails the same
way without them, at the moved matched functions. Only the first run's failure
counts, the same verdict in the same function. One culprit takes a run or two
for every doubling, each further one as much again.
"""
import argparse, os, pathlib, re, signal, subprocess, sys

import hybrid
import match

OUT = match.BUILD / "playtest.out"  # what wine and gamescope printed


def run(build, secs, replay, skip=(), no_stubs=False):
    """(verdict, the log's lines, log path, stubs linked in, matched moved) of one run."""
    log, linked, moved = hybrid.link_exe(build, skip, no_stubs, replay=replay, limit=secs, quiet=True)
    env = os.environ | {"HEADLESS": "1", "GAME_EXE": "LB1.exe"}
    # a first run makes the prefix: not on the game's time, and never killed halfway
    if subprocess.run([match.ROOT / "tools/play.sh", "prepare"], env=env).returncode:
        sys.exit("playtest: tools/play.sh prepare failed")
    with open(OUT, "wb") as out:
        game = subprocess.Popen([match.ROOT / "tools/play.sh", "run"], env=env, stdout=out,
                                stderr=subprocess.STDOUT, start_new_session=True)
        try:
            game.wait(secs + 120)  # the runtime ends itself; this is for wine not starting it
        except subprocess.TimeoutExpired:
            pass
        finally:  # also when this script is interrupted or terminated
            if game.poll() is None:
                os.killpg(game.pid, signal.SIGKILL)
                game.wait()
    lines = log.read_text(errors="replace").splitlines() if log.exists() else []
    for start, verdict in (("crash ", "crashed"), ("hang ", "hung"), ("end at ", "alive")):
        if any(line.startswith(start) for line in lines):
            return verdict, lines, log, linked, moved
    return "exited early", lines, log, linked, moved


def seconds_for(replay):
    """Time enough to get through `replay` (loading is slower some runs than
    others); without one, for the autopilot to reach the first level."""
    if not replay:
        return 240
    log = pathlib.Path(replay).with_suffix(".log")
    times = re.findall(r" t=([0-9.]+)", log.read_text(errors="replace")) if log.exists() else []
    return max(120, int(1.5 * float(times[-1])) + 30 if times else 0)


def report(verdict, lines, log):
    print(f"playtest: {verdict}")
    levels = [line for line in lines if line.startswith("level ")]
    if levels:
        print("  " + levels[-1])
    for i, line in enumerate(lines):
        if line.startswith(("crash ", "hang ", "end at ")):
            print("  " + line)
            for caller in lines[i + 1:]:
                if not caller.startswith("  from "):
                    break
                print("  " + caller)
    if verdict == "exited early":
        if not lines:
            print("  nothing logged: the exe did not start")
        for line in OUT.read_text(errors="replace").splitlines()[-10:]:
            print("  | " + line)
    print(f"  {os.path.relpath(log)} and .rec")


def failure(verdict, lines):
    """What a run failed as: the verdict and the function it happened in."""
    for line in lines:
        if line.startswith(("crash ", "hang ")):
            return f"{verdict} in {line.split()[1]}"
    return verdict


def minimize(fails, suspects, kept=()):
    """The fewest of `suspects` that, with `kept`, still fail. All of them do."""
    if len(suspects) == 1:
        return suspects
    a, b = suspects[:len(suspects) // 2], suspects[len(suspects) // 2:]
    for half in (a, b):
        if fails([*kept, *half]):
            return minimize(fails, half, kept)
    # culprits in both halves: find one half's with all of the other in, then back
    first = minimize(fails, a, [*kept, *b])
    return first + minimize(fails, b, [*kept, *first])


def bisect(build, secs, replay, skip, no_stubs, linked, moved, target):
    """Exit status: 0 if the functions behind the failure `target` were found."""
    def fails(off, what):
        verdict, lines = run(build, secs, replay, skip | off, no_stubs)[:2]
        got = failure(verdict, lines)
        print(f"playtest: {what}: {got}", flush=True)
        return got == target

    pool, out, kind = linked, set(), "stubs"
    if not linked or fails(linked, f"0 of {len(linked)} stubs linked"):  # none linked: straight to the matched
        pool, out, kind = moved, linked, "matched functions"
        if fails(linked | moved, "only the original's code"):
            print("playtest: fails with the original's code too: the harness, or the game itself")
            return 1
    culprits = minimize(lambda on: fails(out | (pool - set(on)), f"{len(on)} of {len(pool)} {kind} in"),
                        sorted(pool))
    # a failure that does not happen every time would have led anywhere
    if not fails(out | (pool - set(culprits)), f"only {', '.join(f'{a:08x}' for a in culprits)} in"):
        print("playtest: those alone do not fail: it does not repeat")
        return 1
    print(f"playtest: add to {os.path.relpath(hybrid.SKIP)} (one of them may be enough):")
    for addr in culprits:
        print(f"{addr:08x} {build.names.get(addr, f'FUN_{addr:08x}')}: <what it breaks>")
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description="Play tools/hybrid.py's exe unattended (see the top of this file).")
    ap.add_argument("--secs", type=int, help="how long the game runs")
    ap.add_argument("--replay", help="a play/logs/*.rec to feed it first")
    ap.add_argument("--bisect", action="store_true", help="find the function behind a failure")
    ap.add_argument("--skip", default="", help="addresses to leave to the original, comma separated")
    ap.add_argument("--no-stubs", action="store_true", help="run the original instead of every STUB")
    opts = ap.parse_args(argv)
    # the game has its own process group: unwind so that run() kills it
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    signal.signal(signal.SIGHUP, lambda *_: sys.exit(1))
    if opts.secs is None:
        opts.secs = seconds_for(opts.replay)
    if opts.secs <= 0:
        ap.error("--secs must be positive")
    skip = {int(a, 16) for a in opts.skip.split(",") if a}

    build = hybrid.load()
    verdict, lines, log, linked, moved = run(build, opts.secs, opts.replay, skip, opts.no_stubs)
    report(verdict, lines, log)
    if verdict == "alive":
        return 0
    if opts.bisect:
        return bisect(build, opts.secs, opts.replay, skip, opts.no_stubs, linked, moved,
                      failure(verdict, lines))
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))

#!/usr/bin/env python3
"""Show the compiler's own decisions for one function of our build: registers, stack slots, operand order.

    tools/c2trace.py registers 0x00456e00
    tools/c2trace.py registers 0x00456e00 --compare packet id
    tools/c2trace.py slots Action_BigJump --retail
    tools/c2trace.py operands 0x00456e00

The function's file is compiled with its own flags plus a /FAsc listing by a scratch copy of the compiler
in build/c2trace/ that runs under gdb and wibo. The copy's c2.dll differs from the pinned one in one byte
(an int3 at the start of each function's back end); its hash is checked against tools/compiler.sha256
first. The function is its address or name; it must be annotated FUNCTION or STUB in src/.

registers: the global register allocator. The allocator runs per register class (float values first,
  gf0.. are the float pseudo registers, then integer); each class has a first allocation and, when
  candidates were split, retry passes over the same list for the pieces. Every pass is printed with its
  kind and the line range of its blocks. One row per candidate in allocation order (priority, then the
  tie field, then the later candidate number): source name (parameter, local, global, static; a constant
  or address by its value; a compiler temporary by the tree that defines it, else `temporary #id`), the
  priority, uses, benefit (the candidate is coloured only if it is above 0), the register it got, and
  why not: benefit not above 0, deferred or put back on the list, spilled, split into pieces, no register
  left, and which candidates took the registers it could have had (`lost esi to index`). Each constant's
  benefit is broken down by use: line, whether the instruction has a memory operand the constant can
  replace, block weight, and the load subtracted. A table lists every constant that got a register.
  Candidates left in memory before ordering (SpillObvious) are counted, and listed with --all. The
  priority is the sum over basic blocks of `cost x pressure x weight` where the candidate is referenced
  (cost 2 per reference, a definition counts like a use) minus `pressure x weight` for each block it
  lives through unused. Last, for the instructions that differ from the original only in a register: what
  holds our register and retail's there, their priorities, and by how much the order would have to change
  (a split piece is compared by its candidate in the class's first pass, where the order was decided).
  `preference or cost, not priority` marks the ones no priority change explains.
  --compare A B: the blocks where A or B add or lose points, side by side with the running difference
  (--all-blocks: also blocks where both score 0); A and B are source names or candidate numbers (`#3c`);
  a name with several lifetimes must be given by number, and --pass N picks the pass (default: the first
  that has both). Blocks are named by the source lines of their instructions, the compiler's line
  numbers counted from the function's opening brace; lines of code inlined from another function are
  not checked and may be off.
  --brief NAME...: only these candidates, one short row per pass: priority, register, why. NAME is a name
  as the report prints it, `#3c`, NAME@LINE (its lifetime around that source line) or @LINE (everything
  referenced there); a struct's name stands for all its members.
  --scratch: the integer scratch temporaries in code order: line, what the temporary holds, and its turn
  in the rotation through EAX, ECX and EDX (`hint`: a preferred register, no turn).
slots: the stack slot colouring (colorElemental), value by value in the order it runs: the value, its
  source lines, size, reference count, the slots it tried and why each refused it (too large, or a
  lifetime overlap with a named user), and the slot it joined or the new slot it opened; then the sorted
  list (size ascending, then reference count descending) with the permutation of slot numbers, and our
  offsets from the listing (`_name$`, `tvNNN`; block locals keep their `$NNN` suffix), grouped by slot.
  Where the slots were sorted, the sort is replayed: does a model of it give our order, and each slot's
  count per byte, size and reference count. --swap A B (values as the report prints them; repeatable):
  which changes of one or two slots' reference counts, up to --max (2) each, would swap the two
  slots' places; --no-fewer tries only added references (when retail has as many operands per slot as
  we do). "moved": the slot was also made earlier or later, its first value passing another in count
  order. The model keeps which values share a slot, which a source change can alter: check the result.
  --retail: the original's stack operands of the same function (the exe, capstone) by offset next to
  ours, normalised to our frame base, with access counts; marks offsets with no counterpart and counts
  or sizes that differ. Its esp is tracked linearly: pushes, sub/add esp,
  calls (cdecl unless the name says the callee pops), and per jump target; an aligned frame (`and esp`)
  restarts the count and skips ebp operands. Code that branches with different depths, or a callee that
  pops without saying so, makes offsets after it unreliable; the check line says how many named
  operands land on their slot.
operands: the operand sort (OptCmpHashVal) of commutative operations, where the larger key is evaluated
  first (loaded; the other is the memory operand; the base of [a+b]). By default only the last phase's
  pairs on source lines whose instructions differ from the original: each side's key, the variables and
  table entries (tmp#N) it hashes, and which renumbering reverses it, with the other pairs that the same
  renumbering reverses. A variable's number follows its first mention in the function text (locals from
  1, globals from 0x20), an entry's the order HshBuildTable walks the source. Relational float compares
  are not sorted this way. A temporary with a single definition counts as that definition, so its own
  number turns nothing and has no row. The table has one row per number that can turn a pair: the number
  now (mod 4 where only that counts), what it has to be and the nearest shifts each way. Locals take their
  numbers in blocks of 32 between which other classes take theirs (#1 to #1f, then for instance #1e0), so one local
  fewer can move a number by hundreds; the shifts count along those blocks and stop where they end. A
  shift that crosses into another block can land a multiple of 32 off (the remainder is still right).
  --all: per pair its keys, what each number stands for and every shift that reverses it. --comparisons:
  every comparison of every phase, the symbol numbers and the table entries (brain/vc8/x87.md, "operand
  order by entry and symbol number").
--variants (any view): spellings of the function as tools/spell.py reads them from stdin (`<<<<`,
  `====`, `>>>>`): the report once as it is, then for each spelling its score and the report's lines that
  changed. Nothing in src/ is written.

Ported from saga-pc's tools/matching/c2trace.py (GPL-3.0, https://github.com/opensagadev/saga-pc):
the tracing and the reports are theirs. saga-pc runs cl under Wine; we run it under wibo.
"""
import argparse
import bisect
from collections import OrderedDict
import difflib
import gzip
import hashlib
import itertools
import json
import math
import os
from multiprocessing import util
from pathlib import Path
import pickle
import re
import shutil
import struct
import subprocess
import sys
import time

sys.path.insert(0, str(Path(__file__).resolve().parent))
import coff  # noqa: E402
import diffclass  # noqa: E402
import match  # noqa: E402
import reloccheck  # noqa: E402
import whyline  # noqa: E402

OUT = match.BUILD / "c2trace"
GDB_SCRIPT = Path(__file__).with_name("c2trace_gdb.py")
# Entry of dop2_GetInitialTuples in c2.dll (file offset = RVA): `push ecx`, replaced by int3.
PATCH_OFFSET, PATCH_OLD, PATCH_NEW = 0x106670, b"\x51", b"\xcc"
KINDS = {3: "temporary", 4: "local", 5: "parameter", 7: "global", 8: "static", 13: "constant"}
ALL_INTEGER = {"eax", "ecx", "edx", "ebx", "ebp", "esi", "edi"}


class TraceError(Exception):
    pass


# ---- running the compiler under gdb

def scratch_compiler():
    """A copy of the pinned compiler's Bin/ under build/c2trace/ with the patched c2.dll."""
    pin = (match.ROOT / "tools/compiler.sha256").read_text()
    expected = re.search(r"^([0-9a-f]{64}) +Bin/c2\.dll$", pin, re.M)[1]
    data = bytearray((match.VC8 / "Bin/c2.dll").read_bytes())
    if hashlib.sha256(data).hexdigest() != expected:
        raise TraceError(f"{match.VC8 / 'Bin/c2.dll'} is not the pinned c2.dll (tools/compiler.sha256)")
    data[PATCH_OFFSET:PATCH_OFFSET + len(PATCH_OLD)] = PATCH_NEW
    target = OUT / "bin"
    if not target.is_dir():  # landed by rename: traces may run side by side
        part = OUT / f"bin.{os.getpid()}"
        shutil.copytree(match.VC8 / "Bin", part)
        (part / "c2.dll").write_bytes(data)
        try:
            part.rename(target)
        except OSError:
            shutil.rmtree(part)
    return target


def run_dir():
    """This process's own files, removed when it ends: several runs, even of one function, share a worktree."""
    path = OUT / f"run.{os.getpid()}"
    if not path.is_dir():
        path.mkdir(parents=True)
        # unlike atexit, also run by the pool workers of tools/permute.py
        util.Finalize(None, shutil.rmtree, (path,), {"ignore_errors": True}, exitpriority=0)
    return path


# the events each view reads, of the "all" trace that holds every view's
VIEW_EVENTS = {
    "registers": {"benefit", "block", "choose", "cost", "cut", "idle", "insert", "note", "round", "scratch", "taken"},
    "slots": {"elements", "home", "place", "sort", "undo"},
    "operands": {"compare", "entry", "phase"},
}


def trace_key(src, symbol, copy=None):
    """Hash of what a trace depends on: the preprocessed source, the flags and the tracer. None: it does not build."""
    command = match.cl_command(src, "/E")
    if copy:
        command[-1:] = [f"/IZ:{src.parent}", f"Z:{copy}"]
    result = subprocess.run(command, capture_output=True, env={**os.environ, "TMPDIR": str(run_dir())})
    if result.returncode:
        return None  # the traced compile reports why
    digest = hashlib.sha256(re.sub(rb'(?m)^(#line \d+) ".*"', rb"\1", result.stdout))  # paths differ per copy
    digest.update(repr((symbol, match.cflags(src))).encode())
    digest.update(GDB_SCRIPT.read_bytes())
    return digest.hexdigest()


def trace(view, src, addr, symbol, copy=None, everything=False):
    """(events, listing text) of compiling `src` (or `copy`, another text of it) under gdb, from build/c2trace/cache/
    when the same preprocessed source was traced before. everything: a new trace records every view, so that the
    other views of this body cost nothing."""
    cache = OUT / "cache"
    key = trace_key(src, symbol, copy)
    built = run_dir() / f"{addr:08x}.obj"  # the reports compare its code with retail's
    if key:
        for held in (view, "all"):
            try:
                with gzip.open(cache / f"{key}.{held}.gz", "rb") as saved:
                    text, listing, code = pickle.load(saved)
            except FileNotFoundError:
                continue
            built.write_bytes(code)
            return read_events(view, text), listing
    traced = "all" if everything else view
    text, listing = run_trace(traced, src, addr, symbol, copy)
    if key:
        cache.mkdir(parents=True, exist_ok=True)
        for old in cache.iterdir():
            try:
                if time.time() - old.stat().st_mtime > 86400:
                    old.unlink()
            except FileNotFoundError:
                pass
        part = cache / f"{key}.{os.getpid()}"
        with gzip.open(part, "wb", compresslevel=1) as out:
            pickle.dump((text, listing, built.read_bytes()), out, pickle.HIGHEST_PROTOCOL)
        part.replace(cache / f"{key}.{traced}.gz")
    return read_events(view, text), listing


def read_events(view, text):
    keep = VIEW_EVENTS[view] | {"function", "error", "end"}
    parsed = [event for event in map(json.loads, text.splitlines()) if event["e"] in keep]
    errors = [event for event in parsed if event["e"] == "error"]
    if errors:
        print(f"c2trace: {len(errors)} events could not be read; the trace may be incomplete", file=sys.stderr)
    return parsed


def run_trace(view, src, addr, symbol, copy):
    """Compile under gdb; return (the events as JSON lines, listing text)."""
    if shutil.which("gdb") is None:
        raise TraceError("gdb is required (it is in the `nix develop` shell)")
    if match.vc8_bin(src) != match.VC8 / "Bin":
        raise TraceError(f"{src.name} is built with VC8 RTM (match.py RTM_SRCS); only SP1's c2.dll can be traced")
    stem = run_dir() / f"{addr:08x}"
    bin_dir = scratch_compiler()
    obj, listing, events = stem.with_suffix(".obj"), stem.with_suffix(".cod"), stem.with_suffix(f".{view}.json")
    for path in (obj, listing, events):
        path.unlink(missing_ok=True)
    tmp = match.ROOT / "build/tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    env = dict(os.environ, C2TRACE_OUT=str(events), C2TRACE_FUNCTION=symbol, C2TRACE_VIEW=view, TMPDIR=str(tmp))
    wibo, *arguments = match.cl_command(src, "/FAsc", f"/FaZ:{listing}", f"/FoZ:{obj}", compiler=bin_dir)
    if copy:
        arguments[-1:] = [f"/IZ:{src.parent}", f"Z:{copy}"]
    command = ["gdb", "-q", "-batch", "-nx", "-x", str(GDB_SCRIPT), "--args", shutil.which(wibo), *arguments]
    result = subprocess.run(command, env=env, capture_output=True, text=True, errors="replace", timeout=900)
    lines = events.read_text().splitlines() if events.is_file() else []
    if not obj.is_file() or not obj.stat().st_size or not lines or json.loads(lines[-1])["e"] != "end":
        # gdb reports every stop at the hooked int3, which buries the compiler's own message
        said = [line for line in (result.stdout + result.stderr).splitlines()
                if line and not re.match(r"(Program received signal SIGTRAP|(Breakpoint -?\d+, )?0x[0-9a-f]+ in \?\? \(\))",
                                         line)]
        raise TraceError("the traced compile failed:\n" + "\n".join(said)[-3000:])
    return "\n".join(lines), listing.read_text(errors="replace")


# ---- reading the events

def plain(name):
    """A C name without the leading underscore of its decorated form."""
    return name[1:] if name.startswith("_") and not name.startswith("__") else name


def describe(sym):
    """Readable name of a symbol record from the trace."""
    kind = sym.get("kind")
    if kind == 13:
        value = sym.get("value", "?")
        return "&" + plain(value[1:]) if value.startswith("&") else "const " + value
    if kind == 4 and not sym.get("name"):
        return f"unnamed local #{sym['id']:x}"
    if kind == 3:
        return f"temporary #{sym['id']:x}" + (f" = {sym['value']}" if sym.get("value") else "")
    name = sym.get("name")
    real = re.fullmatch(r"__real@([0-9a-f]{8}|[0-9a-f]{16})", name or "")
    if real:
        digits = real.group(1)
        value = struct.unpack("<f" if len(digits) == 8 else "<d", bytes.fromhex(digits)[::-1])[0]
        return f"{value!r}f" if len(digits) == 8 else repr(value)
    if name:
        return plain(name)
    return f"{KINDS.get(kind, f'kind {kind}')} #{sym['id']:x}"


def function_base(listing, symbol, name, source):
    """The source line the compiler counts as 1: the line of the function's opening brace.

    The listing's first line is that of the first instruction, which can lie further down (a function
    without a prologue starts with its first statement); from there the source is searched backwards
    for the function's name and forwards from the name for the brace."""
    entries = whyline.parse_listing(listing, symbol)
    if not entries:
        return 0
    first = entries[0][2][0]
    lines = source.splitlines()
    pattern = re.compile(r"(^|[^\w])" + re.escape(name) + r"\s*\(")
    for start in range(min(first, len(lines)), 0, -1):
        if pattern.search(lines[start - 1]):
            for line in range(start, first + 1):
                if "{" in lines[line - 1]:
                    return line
            break
    return first


def round_rows(events):
    """Allocation rounds of the trace: [{"blocks", "candidates", "cls", "kind", "of", "benefit"}].

    Color allocates each register class with one priority list. A class starts with a `first` round
    (Spillcosts, SpillObvious, the list); when a candidate is split, a `split` round costs the pieces
    and inserts them into the same list, and colouring goes on. So a choice or note during a split round
    can belong to a candidate of an earlier round of the class: rows are found by number within the
    class. A note before the round's list exists (SpillObvious) is a row of the round, not on the list."""
    passes, current, members, chosen, state = [], None, {}, None, "costing"

    def start(kind="first", cls=None):
        nonlocal current, members, state
        if kind == "first":
            members = {}
        current = {"blocks": [], "candidates": OrderedDict(), "cls": cls, "kind": kind, "benefit": {},
                   "of": passes[-1]["of"] if kind == "split" and passes else len(passes) + 1}
        passes.append(current)
        state = "costing"

    for event in events:
        kind = event["e"]
        if kind == "round":
            start(event["kind"], event["cls"])
            continue
        if current is None:
            if kind not in ("block", "insert", "note", "benefit"):
                continue
            start()
        if kind == "block":
            current["blocks"].append({"pressure": event["pressure"], "weight": event["weight"],
                                      "lines": event["lines"], "values": {}, "refs": set()})
        elif kind in ("cost", "idle") and current["blocks"]:
            block = current["blocks"][-1]
            value = event["value"] if kind == "cost" else -event["value"]
            block["values"][event["num"]] = block["values"].get(event["num"], 0) + value
            if kind == "cost":
                block["refs"].add(event["num"])
        elif kind == "benefit":
            current["benefit"].setdefault(event["num"], []).append(event)
        elif kind == "insert":
            row = members.get(event["num"])
            if state == "colouring" and row is not None and row["listed"]:
                row["notes"].append("put back on the list (better to defer)")
                continue
            state = "listed"
            fields = {"num": event["num"], "sym": event["sym"], "listed": True, "allowed": event["allowed"],
                      **{k: event[k] for k in ("priority", "tie", "uses", "benefit")}}
            row = current["candidates"].get(event["num"])
            if row is None:
                row = current["candidates"][event["num"]] = {"notes": [], "taken": [], **fields}
            else:
                row.update(fields)
            members[event["num"]] = row
        elif kind == "choose":
            state = "colouring"
            row = members.get(event["num"])
            if row is not None:
                row.update(reg=event["reg"], prefs=event["prefs"])
                chosen = row
        elif kind == "cut":
            row = members.get(event["num"])
            if row is not None and chosen is not None:
                row["notes"].append(f"split around {short_name(chosen)}")
        elif kind == "taken":
            row = members.get(event["num"])
            if row is not None and chosen is not None:
                row["taken"].append((event["reg"], chosen))
        elif kind == "note":
            row = members.get(event["num"]) if state != "costing" else None
            if state != "costing":
                state = "colouring"
            if row is None:
                row = current["candidates"].get(event["num"])
            if row is None:
                row = current["candidates"][event["num"]] = {
                    "num": event["num"], "sym": event["sym"], "notes": [], "listed": False, "taken": [],
                    **{k: event[k] for k in ("priority", "uses", "benefit")}}
            row["notes"].append(event["what"])
    for entry in passes:
        for row in entry["candidates"].values():
            row["blocks"] = {index: block["values"][row["num"]] for index, block in enumerate(entry["blocks"])
                             if row["num"] in block["values"]}
            row["lines"] = [line for block in entry["blocks"] if row["num"] in block["refs"]
                            for line in block["lines"]]
            row["parts"] = entry["benefit"].get(row["num"], [])
    return passes


def split_passes(events):
    """The rounds that have candidates, numbered from 1 as printed."""
    passes = [entry for entry in round_rows(events) if entry["candidates"]]
    numbers = {id(entry): number for number, entry in enumerate(passes, 1)}
    first = {}
    for entry in passes:
        entry["number"] = numbers[id(entry)]
        if entry["kind"] == "first":
            first[entry["of"]] = entry
        head = first.get(entry["of"], entry)
        entry["first"], entry["float"] = head["number"], is_float(head)
    return passes


def allocation_order(rows):
    """Candidates on the priority list in the order InsertInList keeps them, then the others."""
    listed = [r for r in rows if r["listed"]]
    listed.sort(key=lambda r: (-r["priority"], -r["tie"], -r["num"]))
    return listed + [r for r in rows if not r["listed"]]


SPLIT_NOTES = ("no register: split", "no register: split into single-block pieces", "no register left: split")


def outcome(row):
    if row.get("reg"):
        return row["reg"]
    if "memory" in row["notes"] or not row["listed"]:
        return "memory"
    if any(note in SPLIT_NOTES or note.startswith("split around") for note in row["notes"]):
        return "split"
    return "none"


def is_float(entry):
    return any(str(r.get("reg", "")).startswith("gf") or any(a.startswith("gf") for a in r.get("allowed", []))
               for r in entry["candidates"].values())


SUBSTITUTION = "one definition, one use: substitution tried"


def short_name(row):
    """A candidate in a reason: its source name, or #num for a temporary."""
    if not row["sym"] or row["sym"]["kind"] == 3:
        return f"#{row['num']:x}"
    return describe(row["sym"])


def notes_text(row):
    """The allocator's notes, each once (with a count), in the order they came."""
    counts, emptied = OrderedDict(), "no register left: split" in row["notes"]
    for note in row["notes"]:
        if note == "memory" or emptied and note.startswith("split around"):
            continue
        if note == "no register left: split" and row.get("taken"):
            reg, holder = row["taken"][-1]
            note = f"no register left ({reg}, the last, went to {short_name(holder)}): split"
        if note == SUBSTITUTION:
            note = "one definition, one use: not substituted" if row["listed"] else \
                "one definition, one use: substituted"
        counts[note] = counts.get(note, 0) + 1
    return [note + (f" (x{count})" if count > 1 else "") for note, count in counts.items()]


def why(row, base=0, most=3):
    parts = notes_text(row)
    allowed = row.get("allowed")
    if allowed and set(allowed) != ALL_INTEGER and not all(r.startswith("gf") for r in allowed):
        parts.append("allowed " + " ".join(allowed))
    if not row.get("reg") and row.get("taken"):
        lost = [f"{reg} to {short_name(holder)}" for reg, holder in row["taken"]]
        parts.append("lost " + ", ".join(lost[:most]) + (f" and {len(lost) - most} more" if len(lost) > most else ""))
    prefs = row.get("prefs") or {}
    if prefs:
        parts.append("preference " + " ".join(f"{reg}{weight:+d}" for reg, weight in prefs.items()))
    return "; ".join(parts)


def line_text(lines, base, most=None):
    """Absolute line numbers as a compact range list, with at most `most` ranges."""
    absolute = sorted({base + line - 1 for line in lines}) if base else sorted(set(lines))
    ranges, start, last = [], None, None
    for line in absolute:
        if start is None:
            start = last = line
        elif line == last + 1:
            last = line
        else:
            ranges.append((start, last))
            start = last = line
    if start is not None:
        ranges.append((start, last))
    text = ",".join(str(a) if a == b else f"{a}-{b}" for a, b in ranges[:most])
    if most is not None and len(ranges) > most:
        text += f",... {ranges[-1][1]}"
    return text or "-"


def span_text(lines, base):
    """First to last absolute line of a set of compiler line numbers."""
    lines = [line for line in lines if line]
    if not lines:
        return "-"
    low, high = base + min(lines) - 1 if base else min(lines), base + max(lines) - 1 if base else max(lines)
    return str(low) if low == high else f"{low}-{high}"


def table(rows, headers, out):
    """Print aligned columns; numbers are right-aligned, a None row is an empty line between groups."""
    body = [r for r in rows if r is not None]
    widths = [max([len(str(h))] + [len(str(r[i])) for r in body]) for i, h in enumerate(headers)]
    for values in [headers, *rows]:
        if values is None:
            print(file=out)
            continue
        cells = [str(v).rjust(w) if isinstance(v, int) and values is not headers else str(v).ljust(w)
                 for v, w in zip(values, widths)]
        print("  " + "  ".join(cells).rstrip(), file=out)


def row_name(row, base):
    if not row["sym"]:
        return f"#{row['num']:x}"
    name = describe(row["sym"])
    if row["sym"]["kind"] == 3 and not row["sym"].get("value") and row.get("lines"):
        name += f" (line {line_text(row['lines'], base, most=3)})"
    return name


def pass_title(entry, base, listed, unlisted, everything):
    kind = "float" if entry.get("float", is_float(entry)) else "integer"
    if entry["kind"] == "first":
        what = f"{kind} class {entry['cls']}, first allocation" if entry["cls"] is not None else kind
    else:
        what = f"{kind} class {entry['cls']}, retry after splitting (same list as pass {entry['first']})"
    lines = [line for block in entry["blocks"] for line in block["lines"]]
    return (f"pass {entry['number']} ({what}): {len(entry['blocks'])} blocks, lines {span_text(lines, base)}, "
            f"{listed} candidates on the list, {unlisted} left in memory before ordering"
            + ("" if everything or not unlisted else " (--all lists them)"))


def benefit_text(row, base, most=6):
    """The parts of a constant's benefit: each use adds cost x weight (1 where the instruction has a memory
    operand the constant can replace, 0 where an immediate is as good), the load of the constant into its
    register subtracts the weight. Uses that add 0 are only counted."""
    groups, zero, total = OrderedDict(), {"memory": 0, "register": 0}, 0
    for part in row["parts"]:
        total += part["value"]
        where = base + part["line"] - 1 if base and part["line"] else part["line"]
        if part["what"] in ("load", "store"):
            key = ("load", part["value"], part["weight"])
        elif part["value"] == 0:
            zero["memory" if part["memory"] else "register"] += 1
            continue
        else:
            key = ("memory" if part["memory"] else "register", part["value"], part["weight"])
        groups.setdefault(key, []).append(where)
    pieces = []
    for (what, value, weight), lines in groups.items():
        listed = ",".join(str(line) for line in lines[:most]) + (",..." if len(lines) > most else "")
        pieces.append(f"{value:+d}" + (f" x{len(lines)}" if len(lines) > 1 else "")
                      + f" ({what}{f' w{weight}' if weight != 1 else ''}: {listed})")
    if zero["memory"] or zero["register"]:
        pieces.append(f"0 x{zero['memory'] + zero['register']} ({zero['register']} register, "
                      f"{zero['memory']} memory operand)")
    rest = row.get("benefit", total) - total
    return f"benefit {row.get('benefit', total)} = " + " ".join(pieces) + (f" {rest:+d} counted elsewhere" if rest else "")


def print_registers(passes, base, out=sys.stdout, everything=False):
    for entry in passes:
        rows = allocation_order(list(entry["candidates"].values()))
        shown = [r for r in rows if everything or r["listed"]]
        listed = sum(r["listed"] for r in rows)
        print(pass_title(entry, base, listed, len(rows) - listed, everything), file=out)
        if not shown:
            print(file=out)
            continue
        table([(row_name(r, base), f"#{r['num']:x}", r.get("priority", "") if r["listed"] else "",
                r.get("uses", ""), r.get("benefit", ""), r.get("tie", "") if r["listed"] else "", outcome(r),
                why(r, base))
               for r in shown], ("name", "cand", "priority", "uses", "benefit", "tie", "register", "why"), out)
        constants = [r for r in shown if r["sym"] and r["sym"]["kind"] == 13 and r["parts"]]
        if constants:
            print("  benefit of the constants: +cost x weight per use (cost 1 where the instruction has a memory\n"
                  "  operand, 0 where an immediate is as good), -weight for the load; w: block weight:", file=out)
            for row in constants:
                print(f"    {row_name(row, base)} #{row['num']:x}: {benefit_text(row, base)}", file=out)
        print(file=out)
    print("  order: priority, then tie (larger first), then the later candidate. register: none: no register\n"
          "  (why: the notes of the allocator; lost REG to X: X took that register while this one waited),\n"
          "  split: cut into pieces that come back in a retry pass, memory: spilled. A class's retry passes\n"
          "  continue its list; lines: source lines of the blocks where a temporary is referenced", file=out)


def print_scratch(events, base, out=sys.stdout):
    """The integer scratch temporaries in code order, with the rotation turn each one took."""
    rows, turn = [], 0
    for index, event in enumerate(e for e in events if e["e"] == "scratch" and not e["reg"].startswith("gf")):
        if event["how"] == "turn":
            turn += 1
        rows.append((event["line"] or 0, index, str(base + event["line"] - 1 if base else event["line"])
                     if event["line"] else "-", f"#{event['id']:x}", event.get("holds") or "",
                     event["how"], turn if event["how"] == "turn" else "", event["reg"]))
    rows.sort(key=lambda r: (r[0], r[1]))
    print("scratch temporaries in code order (turn: number in the EAX, ECX, EDX rotation, which runs in\n"
          "layout order; hint: a preferred register, no turn):", file=out)
    table([r[2:] for r in rows], ("line", "temporary", "holds", "how", "turn", "register"), out)


def find_candidate(passes, name):
    """[(pass index, row)] of the candidates `name` (source name or #num) denotes."""
    found = []
    for index, entry in enumerate(passes):
        for row in entry["candidates"].values():
            if name.startswith("#"):
                hit = row["num"] == int(name[1:], 16)
            else:
                hit = row["sym"] is not None and describe(row["sym"]) == name
            if hit and row["listed"]:
                found.append((index, row))
    return found


def print_brief(passes, base, names, out=sys.stdout):
    """Only the candidates `names` denote: a printed name (a prefix up to `+` or ` (` is enough), #cand,
    NAME@LINE, or @LINE for every candidate referenced on that source line."""
    rows, missing = [], []
    for wanted in names:
        name, at, line = wanted.rpartition("@") if re.search(r"@\d+$", wanted) else (wanted, "", "")
        before = len(rows)
        for entry in passes:
            for row in allocation_order(list(entry["candidates"].values())):
                printed = row_name(row, base)
                if name and name not in (printed, f"#{row['num']:x}", re.split(r" [(=]|\+0x", printed)[0],
                                         printed.split(" (")[0]):
                    continue
                if at and int(line) - (base - 1 if base else 0) not in (row.get("lines") or ()):
                    continue
                cells = (entry["number"], printed, f"#{row['num']:x}", row.get("priority", "") if row["listed"] else "",
                         outcome(row), why(row, base))
                if cells not in rows:
                    rows.append(cells)
        if len(rows) == before and not any(wanted == cells[2] for cells in rows):
            missing.append(wanted)
    if rows:
        table(sorted(rows, key=lambda cells: cells[0]), ("pass", "name", "cand", "priority", "register", "why"), out)
    if missing:
        raise TraceError(f"{', '.join(missing)}: no such candidate (names as the full view prints them)")


def compare(passes, base, first, second, pass_number=None, out=sys.stdout, all_blocks=False):
    """Per-block contributions of two candidates of one pass, side by side."""
    picked = {}
    for name in (first, second):
        found = find_candidate(passes, name)
        if pass_number is not None:
            found = [(i, r) for i, r in found if i == pass_number - 1]
        if not found:
            raise TraceError(f"{name}: no candidate of that name" + (f" in pass {pass_number}" if pass_number else ""))
        picked[name] = found
    shared = sorted({i for i, _ in picked[first]} & {i for i, _ in picked[second]})
    if not shared:
        raise TraceError(f"{first} and {second} are in no common pass")
    index = shared[0]
    rows = []
    for name in (first, second):
        here = [r for i, r in picked[name] if i == index]
        if len(here) > 1:
            raise TraceError(f"{name} has {len(here)} candidates (lifetimes) in pass {index + 1}: "
                             + " ".join(f"#{r['num']:x}" for r in here) + "; name one")
        rows.append(here[0])
    a, b = rows
    blocks = passes[index]["blocks"]
    print(f"pass {index + 1}: A = {row_name(a, base)} (#{a['num']:x}) priority {a['priority']} -> {outcome(a)}; "
          f"B = {row_name(b, base)} (#{b['num']:x}) priority {b['priority']} -> {outcome(b)}; "
          f"A - B = {a['priority'] - b['priority']}", file=out)
    table_rows, running = [], 0
    for number, block in enumerate(blocks):
        if number not in a["blocks"] and number not in b["blocks"]:
            continue
        va, vb = a["blocks"].get(number), b["blocks"].get(number)
        if not va and not vb and not all_blocks:
            continue
        running += (va or 0) - (vb or 0)

        def cell(value, row):
            if value is None:
                return "."
            return f"{value:+d}" if row["num"] in block["refs"] else f"live {value:+d}"
        table_rows.append((number, line_text(block["lines"], base), block["pressure"], block["weight"],
                           2 * block["pressure"] * block["weight"], cell(va, a), cell(vb, b),
                           f"{(va or 0) - (vb or 0):+d}", f"{running:+d}"))
    table(table_rows, ("block", "lines", "pressure", "weight", "ref=2pw", "A", "B", "A-B", "running"), out)
    print("  A, B: cost x pressure x weight where referenced (cost 2 per reference, 0 or 1 for a constant),\n"
          "  live: -pressure x weight where it lives through unused, .: neither; blocks where both add 0 are\n"
          "  left out" + ("" if all_blocks else " (--all-blocks shows them: a +0 is a reference or a lifetime that "
                         "scores nothing)"), file=out)


def print_held_constants(passes, base, out=sys.stdout):
    """Every constant (or address) piece that got a register, with the lines of the blocks that use it."""
    rows = [(entry["number"], row) for entry in passes for row in entry["candidates"].values()
            if row["sym"] and row["sym"]["kind"] == 13 and row.get("reg")]
    if not rows:
        print("no constant or address got a register", file=out)
        return
    print("constants and addresses that got a register (a constant is one candidate per value and piece):",
          file=out)
    table([(describe(row["sym"]), f"#{row['num']:x}", number, row["reg"],
            line_text([part["line"] for part in row["parts"] if part["line"]] or row["lines"], base, most=4))
           for number, row in rows], ("constant", "cand", "pass", "register", "lines of its uses"), out)
    print("  a constant in a register that is not listed here comes from elsewhere: a variable or temporary the\n"
          "  compiler knows holds that value (its register is in the table above), or a scratch value in ESI,\n"
          "  EDI, EBX or EBP once EAX, ECX and EDX are taken (--scratch)", file=out)


# ---- slots

LISTING_SLOT = re.compile(r"^(\S+)\s*=\s*(-?\d+)\s*;\s*size\s*=\s*(\d+)")


def listing_slots(text, symbol):
    """[(name, offset, size)] of the `_name$ = offset ; size = n` table in front of `symbol`'s PROC."""
    table_, result = [], None
    for line in text.splitlines():
        if line.startswith(symbol + "\tPROC") or line.startswith(symbol + " PROC"):
            result = table_
            break
        found = LISTING_SLOT.match(line)
        if found:
            table_.append((found.group(1), int(found.group(2)), int(found.group(3))))
        elif not line.startswith(";") and line.strip() and "SEGMENT" not in line:
            table_ = []
    return result or []


LISTING_REFERENCE = re.compile(r"(_[A-Za-z_]\w*\$\d*|\btv\d+)\[")


def listing_references(text, symbol):
    """{listing name: [source lines]} of the stack operands (`_name$[esp+8]`, `tv812[esp+4]`) in the PROC."""
    result, line = {}, None
    for entry in function_text(text, symbol):
        found = whyline.SOURCE_LINE.match(entry)
        if found:
            line = int(found.group(1))
            continue
        if whyline.CODE_LINE.match(entry):
            for name in LISTING_REFERENCE.findall(entry):
                result.setdefault(name, []).append(line)
    return result


def function_text(text, symbol):
    """The listing lines from `symbol`'s PROC to its ENDP."""
    lines, inside = [], False
    for line in text.splitlines():
        if line.startswith((symbol + "\tPROC", symbol + " PROC")):
            inside = True
        elif line.startswith((symbol + "\tENDP", symbol + " ENDP")):
            break
        elif inside:
            lines.append(line)
    return lines


def element_name(element, names):
    """The listing's name of a stack element: `tvNNN`, `_name$NNN` for a block local, else `_name$`."""
    if element["kind"] == 3:
        return f"tv{element['id']}"
    name = element["name"] or "?"
    numbered = f"{name}${element.get('uid')}"
    return numbered if numbered in names else name + "$"


def label(name):
    return plain(name).rstrip("$")


def slot_history(events, names):
    """The last run of ColorStackElements: (elements, slots, steps, before, after).

    slots: [{"made": element, "members": [elements]}] in creation order (the parameters' homes first);
    steps: [(element, text of the slots it tried, result)]; before/after: the slot table around the sort."""
    starts = [i for i, event in enumerate(events) if event["e"] == "elements"]
    if not starts:
        return [], [], [], None, None
    run = events[starts[-1]:]
    elements = run[0]["list"]
    by_bit = {element["bit"]: element for element in elements}
    slots, steps, before, after = [], [], None, None

    def reset(with_parameters):
        slots.clear()
        if with_parameters:
            for element in elements:
                if element["kind"] == 5:
                    slots.append({"made": element, "members": [element], "parameter": True})
    reset(True)
    for event in run[1:]:
        kind = event["e"]
        if kind == "home":
            element = by_bit.get(event["bit"])
            if element and event["slot"] < len(slots):
                slots[event["slot"]]["members"].append(element)
                steps.append((element, "", f"home of parameter {label(element_name(slots[event['slot']]['made'], names))}"
                              f" (slot {event['slot']})"))
        elif kind == "undo":
            reset(False)
            steps.append((None, "", "frame 0x70 bytes or more: parameter homes given up, all slots made again"))
        elif kind == "place":
            element = by_bit.get(event["bit"])
            if element is None:
                continue
            tried = []
            for attempt in event["tried"]:
                index, reason = attempt[0], attempt[1]
                if len(attempt) > 2:
                    users = [label(element_name(by_bit[b], names)) for b in attempt[2] if b in by_bit]
                    reason = "overlaps " + (", ".join(users[:2]) + (" ..." if len(users) > 2 else "") or "a user")
                tried.append(f"{index}: {reason}")
            if len(tried) > 3:
                tried = tried[:3] + [f"{len(tried) - 3} more refused"]
            if event["joined"] is None:
                slots.append({"made": element, "members": [element], "parameter": False})
                result = f"new slot {len(slots) - 1}"
            else:
                slots[event["joined"]]["members"].append(element)
                others = [label(element_name(m, names)) for m in slots[event["joined"]]["members"][:-1]]
                result = f"slot {event['joined']} (with {', '.join(others[:3])}{' ...' if len(others) > 3 else ''})"
            steps.append((element, "; ".join(tried), result))
        elif kind == "sort":
            if event["when"] == "before":
                before = event["slots"]
            else:
                after = event["slots"]
    return elements, slots, steps, before, after


def print_slots(events, listing, symbol, out=sys.stdout, base=0):
    lists = [event["list"] for event in events if event["e"] == "elements"]
    elements = lists[-1] if lists else []
    slots = listing_slots(listing, symbol)
    names = {name for name, _, _ in slots}
    references = listing_references(listing, symbol)
    _, made, steps, before, after = slot_history(events, names)
    order = {}
    for position, element in enumerate(elements, 1):
        order.setdefault(element_name(element, names), (position, element))
    final = {}
    for index, slot in enumerate(after or []):
        for bit in slot["members"]:
            final[bit] = index
    if len(lists) > 1:
        print(f"the slot sort ran {len(lists)} times for this function; the last run is shown", file=out)

    def lines_of(name):
        lines = references.get(name, [])
        return "-" if not lines else (str(min(lines)) if min(lines) == max(lines) else f"{min(lines)}-{max(lines)}")

    if steps:
        print("slot history: values in the sort's order; each tries the newest slot first, back to the first\n"
              "slot after the parameters, and joins the first it may share (size at least half its own, no\n"
              "overlap of lifetimes), else makes a new slot:", file=out)
        rows = [(label(element_name(slot["made"], names)), "", slot["made"]["size"], slot["made"]["count"], "",
                 f"slot {index} (parameter)") for index, slot in enumerate(made) if slot["parameter"]]
        for element, tried, result in steps:
            if element is None:
                rows.append(("-", "", "", "", "", result))
                continue
            name = element_name(element, names)
            rows.append((label(name), lines_of(name), element["size"], element["count"], tried or "-", result))
        table(rows, ("value", "lines", "size", "refs", "tried (slot: why not)", "result"), out)
        print(file=out)
    rows, seen = [], set()
    for name, offset, size in slots:
        position, element = order.get(name, (None, None))
        if element is not None:
            seen.add(name)
        rows.append((offset, name, size, element, position))
    for name, (position, element) in order.items():
        if name not in seen:
            rows.append((None, name, element["size"], element, position))
    rows.sort(key=lambda r: (r[0] is None, r[0] if r[0] is not None else 0, r[4] or 0))
    printed, last = [], None
    for offset, name, size, element, position in rows:
        if printed and offset != last:
            printed.append(None)
        last = offset
        printed.append(("-" if offset is None else f"{offset:+d}", label(name), size,
                        KINDS.get(element["kind"], "?") if element else "", element["count"] if element else "",
                        position or "", final.get(element["bit"], "") if element else "", lines_of(name),
                        "address taken" if element and element["address_taken"] else ""))
    if not printed:
        print("  no stack values (everything in registers)", file=out)
        return
    table(printed, ("offset", "name", "size", "kind", "refs", "order", "slot", "lines", "note"), out)
    if before is not None and after is not None:
        moved = []
        for index, slot in enumerate(before):
            target = next((j for j, other in enumerate(after) if other["members"] == slot["members"]), None)
            moved.append(f"{index}->{target}" if target is not None else f"{index}->?")
        print("  the slots were sorted (count per byte descending; frame above 0x80 bytes or a /GS cookie):\n"
              "  slot before -> after: " + " ".join(moved), file=out)
    print("  order: position in the slot sort's list (size ascending, then refs descending); refs: operand\n"
          "  count the sort uses; slot: the slot's number when the frame is laid out; lines: first to last\n"
          "  source line with an operand of it in our listing (not the compiler's liveness); offset from the\n"
          "  listing (negative: locals, positive: parameter homes; -: no slot in the listing); rows with one\n"
          "  offset share a slot", file=out)


# ---- the slot sort, replayed

def quicksort(sequence, before):
    """QSortColors: the middle slot as pivot, every slot that sorts strictly before it swapped forward."""
    a = list(sequence)

    def sort(low, high):
        if low >= high:
            return
        middle = (low + high) // 2
        a[low], a[middle] = a[middle], a[low]
        last = low
        for i in range(low + 1, high + 1):
            if before(a[i], a[low]):
                last += 1
                a[last], a[i] = a[i], a[last]
        a[low], a[last] = a[last], a[low]
        sort(low, last - 1)
        sort(last + 1, high)
    sort(0, len(a) - 1)
    return a


def replay(sequence, slots, counts, level_sign):
    keys = {i: (level_sign * slots[i]["level"], counts[i] * 1000 // slots[i]["size"]) for i in sequence}
    return quicksort(sequence, lambda x, y: keys[x] > keys[y])


def print_slot_sort(events, listing, symbol, swaps=(), most=2, fewer=True, out=sys.stdout):
    """Replays the slot sort on the slots as they were before it; with `swaps` [(value, value)], says which
    reference count changes would have given the order with those slots exchanged."""
    names = {name for name, _, _ in listing_slots(listing, symbol)}
    elements, _, _, before, after = slot_history(events, names)
    cookie = any("___security_cookie" in line for line in function_text(listing, symbol))
    if before is None or after is None:
        if swaps:
            sys.exit("--swap: the slots of this function were not sorted (a frame of 0x80 bytes or less and no "
                     "/GS cookie): reference counts do not order them")
        return
    by_bit = {e["bit"]: e for e in elements}
    members = [[by_bit[b] for b in slot["members"] if b in by_bit] for slot in before]
    called = [[label(element_name(e, names)) for e in m] for m in members]
    counts = {i: slot["count"] for i, slot in enumerate(before)}
    index = {tuple(slot["members"]): i for i, slot in enumerate(before)}
    result = [index.get(tuple(slot["members"])) for slot in after]
    parameters = 0
    while parameters < len(before) and any(e["kind"] == 5 for e in members[parameters]):
        parameters += 1
    # the parameters' homes may stay where they are, and the levels may sort either way
    for skip, sign in ((s, g) for s in dict.fromkeys((parameters, 0)) for g in (1, -1)):
        sequence = list(range(skip, len(before)))
        if result[:skip] == list(range(skip)) and replay(sequence, before, counts, sign) == result[skip:]:
            break
    else:
        why = ("this function has a /GS cookie, and the replay does not handle its frame" if cookie else
               "the replay does not give our own order")
        if swaps:
            sys.exit(f"--swap: {why}: no answer")
        print(f"  replay: {why}", file=out)
        return
    ours = result[skip:]
    print(f"  replay: the model gives our order ({len(sequence)} slots, {skip} parameter slot(s) left out)",
          file=out)
    table([(counts[i] * 1000 // before[i]["size"], before[i]["size"], counts[i], i, ", ".join(called[i][:5]))
           for i in ours], ("refs per 1000 bytes", "size", "refs", "slot before", "values"), out)
    if not swaps:
        return

    def slot_of(value):
        hits = [i for i in sequence if value in called[i] or any(n.split("$")[0] == value for n in called[i])]
        if len(hits) != 1:
            sys.exit(f"--swap {value}: in {len(hits)} sorted slots; give the full name from the list above")
        return hits[0]
    wanted_order = list(ours)
    for pair in swaps:
        x, y = (wanted_order.index(slot_of(value)) for value in pair)
        wanted_order[x], wanted_order[y] = wanted_order[y], wanted_order[x]

    def orders(change):
        """The creation orders to try: as it is, and with each changed slot moved past those its first
        value passes."""
        yield "", sequence
        if all(members[i] for i in sequence):
            def by_count(change):
                # equal counts: the one that was raised comes after the ones already there
                return sorted(sequence, key=lambda i: (members[i][0]["size"],
                                                       -members[i][0]["count"] - change.get(i, 0), i))
            if by_count({}) == sequence and (moved := by_count(change)) != sequence:
                yield " (moved)", moved

    steps = [s for n in range(1, most + 1) for s in ((n, -n) if fewer else (n,))]
    found, enough = False, set()
    print("\n  reference count changes that give the swapped order:", file=out)
    for width in (1, 2):
        for picked in itertools.combinations(sequence, width):
            for by in itertools.product(steps, repeat=width):
                change = dict(zip(picked, by))
                new = {i: counts[i] + change.get(i, 0) for i in counts}
                # a pair one of whose changes is an answer by itself says nothing new
                if enough & set(change.items()) or min(new[i] for i in picked) < 1:
                    continue
                for note, order in orders(change):
                    if replay(order, before, new, sign) == wanted_order:
                        print("  " + ", ".join(f"{'/'.join(called[i][:3])} {d:+d}" for i, d in change.items())
                              + note, file=out)
                        found = True
                        if width == 1:
                            enough.add((picked[0], by[0]))
    if not found:
        print("  none: no change of one or two slots gives that order", file=out)


# ---- retail's frame

def callee_pops(name):
    """Bytes of arguments a call's target removes itself, from its decorated name: None when it is not
    known (an undecorated C name is cdecl: 0)."""
    if not name:
        return None
    stdcall = re.fullmatch(r"_\w+@(\d+)", name)
    if stdcall:
        return int(stdcall.group(1))
    if name.startswith("?") and "@@" in name:
        code = name.split("@@", 1)[1]
        convention = code[1:2] if code[:1] in "YSKCDL" else code[2:3]
        return None if convention in ("E", "G", "I") else 0  # thiscall, stdcall, fastcall pop their own
    return 0


def decode(code, va):
    """Instructions before the first in-function jump table (data, not code)."""
    from capstone.x86 import X86_OP_MEM
    instructions = list(match.MD.disasm(bytes(code), va))
    tables = [op.mem.disp & 0xffffffff for i in instructions for op in i.operands
              if op.type == X86_OP_MEM and op.mem.base == 0 and va <= op.mem.disp & 0xffffffff < va + len(code)]
    if tables:
        end = min(tables)
        instructions = [i for i in instructions if i.address + i.size <= end]
    return instructions


def stack_operands(code, va, name_of=lambda address: None):
    """([(address, offset, size)], notes): the stack operands of one function body, offset from esp at
    the entry (the return address at 0); size 0 for a `lea`.

    esp is followed through the code in address order: push, pop, sub/add esp, a callee that pops its
    arguments (by its decorated name; an imported function the pushes since the previous call when no
    `add esp` follows; any other is taken for cdecl). After a `jmp` or `ret` the next instruction takes the depth of the first jump seen to it,
    else (behind a `ret`) the depth before the epilogue. An operand based on ebp counts once ebp is set
    from esp."""
    from capstone import CS_AC_WRITE
    from capstone.x86 import X86_OP_IMM, X86_OP_MEM, X86_OP_REG, X86_REG_EBP, X86_REG_ESP
    instructions = decode(code, va)
    found, notes, depths = [], [], {}
    delta, frame, pushed, run, prologue, after_jump, aligned = 0, None, 0, None, True, False, False
    for index, i in enumerate(instructions):
        mnemonic, operands = i.mnemonic, i.operands
        if frame is not None and X86_REG_EBP in i.regs_access()[1] and mnemonic != "push" and \
                [op.reg for op in operands] != [X86_REG_EBP, X86_REG_ESP]:
            frame = None  # ebp becomes a register of the function's own
        if after_jump:
            if i.address in depths:
                delta = depths[i.address]
            elif after_jump == "ret" and run is not None:
                delta = run
            after_jump = False
        for operand in operands:
            if operand.type != X86_OP_MEM or i.reg_name(operand.mem.segment) in ("fs", "gs"):
                continue
            mem = operand.mem
            if mem.base == X86_REG_ESP and delta is not None:
                if mem.disp < pushed and mnemonic != "lea":
                    continue  # an argument being written for the next call
                offset = mem.disp + delta
            elif mem.base == X86_REG_EBP and frame is not None:
                offset = mem.disp + frame
            else:
                continue
            found.append((i.address, offset, operand.size if mnemonic != "lea" else 0))
        is_esp = bool(operands) and operands[0].type == X86_OP_REG and operands[0].reg == X86_REG_ESP
        epilogue = mnemonic == "pop" or (mnemonic in ("add", "mov", "lea") and is_esp)
        if epilogue and run is None:
            run = delta
        elif not epilogue and not mnemonic.startswith("ret"):
            run = None
        if prologue and not (mnemonic == "push" or (mnemonic == "sub" and is_esp)
                             or (mnemonic == "mov" and [op.reg for op in operands] == [X86_REG_EBP, X86_REG_ESP])):
            prologue, pushed = False, 0
        if mnemonic.startswith("ret"):
            after_jump = "ret"
            continue
        if mnemonic.startswith(("j", "loop")) and operands and operands[0].type == X86_OP_IMM:
            if delta is not None:
                depths.setdefault(operands[0].imm & 0xFFFFFFFF, delta)
            after_jump = mnemonic == "jmp"
            continue
        if mnemonic == "jmp":
            after_jump = True
            continue
        if delta is None:
            continue
        if mnemonic == "push":
            delta -= 4
            pushed += 4
        elif mnemonic == "pop":
            delta += 4
        elif mnemonic in ("sub", "add") and is_esp and operands[1].type == X86_OP_IMM:
            delta += operands[1].imm if mnemonic == "add" else -operands[1].imm
            if mnemonic == "sub" and not prologue and operands[1].imm <= 16:
                pushed += operands[1].imm  # room for arguments (a double), not the frame
        elif mnemonic == "and" and is_esp:
            notes.append(f"esp aligned at 0x{i.address:x}: offsets count from the aligned esp, and the "
                         "operands through ebp (the parameters) are left out")
            delta, frame, aligned = 0, None, True
        elif mnemonic == "mov" and [op.reg for op in operands] == [X86_REG_EBP, X86_REG_ESP]:
            frame = None if aligned else delta
        elif mnemonic == "mov" and [op.reg for op in operands] == [X86_REG_ESP, X86_REG_EBP] and frame is not None:
            delta = frame
        elif mnemonic == "call":
            following = instructions[index + 1] if index + 1 < len(instructions) else None
            cleans = following is not None and following.mnemonic == "add" and following.operands and \
                following.operands[0].type == X86_OP_REG and following.operands[0].reg == X86_REG_ESP
            target = operands[0].imm & 0xFFFFFFFF if operands and operands[0].type == X86_OP_IMM else None
            imported = bool(operands) and operands[0].type == X86_OP_MEM and not operands[0].mem.base \
                and not operands[0].mem.index
            if target is not None:
                pops = callee_pops(name_of(target)) or 0
            else:  # through the import table: a Windows function pops its arguments; others are cdecl
                pops = 0 if cleans or not imported else pushed
            delta += pops
            pushed = 0
    return found, notes


def listing_operands(text, symbol):
    """{code offset: [listing names]} of the stack operands named in the listing."""
    result = {}
    for line in function_text(text, symbol):
        found = whyline.CODE_LINE.match(line)
        if found:
            names = LISTING_REFERENCE.findall(line)
            if names:
                result[int(found.group(1), 16)] = names
    return result


def listing_shift(operands, va, named, slots):
    """(shift, agreeing, total): the listing's offset of a slot minus our entry-relative offset, as most
    named operands give it, and how many named operands agree with it (the check of the esp tracking)."""
    where = {name: (offset, size) for name, offset, size in slots}
    votes, by_address, pairs = {}, {}, []
    for address, offset, _ in operands:
        by_address.setdefault(address - va, []).append(offset)
    for code_offset, names in named.items():
        offsets = by_address.get(code_offset, [])
        for name in names:
            if name in where and offsets:
                pairs.append((where[name], offsets))
                for offset in set(offsets):
                    votes[where[name][0] - offset] = votes.get(where[name][0] - offset, 0) + 1
    if not votes:
        return 0, 0, 0
    shift = max(votes, key=lambda k: votes[k])
    agreeing = sum(any(start <= offset + shift < start + max(size, 1) for offset in offsets)
                   for (start, size), offsets in pairs)
    return shift, agreeing, len(pairs)


def frame_rows(ours, theirs, slots, shift):
    """Rows (offset, size, our names, our count, retail count, mark) of both frames by offset."""
    names, spans = {}, []
    for name, offset, size in slots:
        names.setdefault(offset, []).append(label(name))
        spans.append((offset, size, label(name)))

    def inside(offset):
        """`name+k` for an offset inside a slot that does not start there."""
        return ", ".join(sorted({f"{name}+{offset - start}" for start, size, name in spans
                                 if start < offset < start + size}))

    def by_offset(found):
        result = {}
        for _, offset, size in found:
            entry = result.setdefault(offset + shift, [set(), 0])
            if size:
                entry[0].add(size)
            entry[1] += 1
        return result
    mine, retail = by_offset(ours), by_offset(theirs)
    rows = []
    for offset in sorted(set(mine) | set(retail) | set(names)):
        a, b = mine.get(offset, [set(), 0]), retail.get(offset, [set(), 0])
        sizes = "/".join(str(x) for x in sorted(a[0] | b[0])) or "lea"
        if offset in names and not b[1]:
            mark = "no counterpart in retail"
        elif not a[1] and b[1]:
            mark = "retail only"
        elif a[1] != b[1]:
            mark = "count differs"
        elif a[0] != b[0]:
            mark = "size differs"
        else:
            mark = ""
        rows.append((f"{offset:+d}", sizes, ", ".join(names.get(offset, [])) or inside(offset) or "-", a[1] or "-",
                     b[1] or "-", mark))
    return rows


def print_retail_frame(src, addr, name, listing, out=sys.stdout):
    """Our frame next to retail's, both read from the code with the same esp tracking."""
    tu = reloccheck.TU(src, match.compile_tu(src))
    record = tu.symbol(addr, name)
    section = tu.secs[record.section_idx - 1]
    code = bytearray(section.content[record.value:])
    # Bind what the esp tracking and the table scan read: calls to a stand-in address per callee name,
    # references into the function itself (jump tables) to where the original has the function.
    callees = {}
    for reloc in section.relocations:
        at = reloc.address - record.value
        if not 0 <= at <= len(code) - 4:
            continue
        if reloc.type == coff.REL32:
            stand_in = 0x0F000000 + 16 * len(callees)
            callees[stand_in] = reloc.symbol.name
            struct.pack_into("<i", code, at, stand_in - (addr + at + 4))
        elif reloc.type == coff.DIR32 and reloc.symbol.section_idx == record.section_idx:
            addend = struct.unpack_from("<I", code, at)[0]
            struct.pack_into("<I", code, at, addr + reloc.symbol.value - record.value + addend)
    original = diffclass.Original()
    theirs_code = original.pe.get_data(addr - original.base, original.size(addr, len(code))).rstrip(diffclass.PAD)
    names = {a: mangled for s in reloccheck.sources() if match.annotations(s) and match.obj_path(s).exists()
             for a, _, mangled in reloccheck.TU(s, match.obj_path(s)).mangled()}
    ours, our_notes = stack_operands(code, addr, callees.get)
    theirs, their_notes = stack_operands(theirs_code, addr, names.get)
    symbol = record.name
    slots = listing_slots(listing, symbol)
    if not any("$[ebp" in line for line in function_text(listing, symbol)):
        # Without a frame pointer the listing counts locals from esp at the entry but parameters from
        # a saved ebp that is not there: 4 too high.
        slots = [(n, offset - 4 if offset > 0 else offset, size) for n, offset, size in slots]
    shift, agreeing, total = listing_shift(ours, addr, listing_operands(listing, symbol), slots)
    print(f"retail frame at 0x{addr:08x}: stack operands by offset, both sides read from the code and put on\n"
          f"our listing's offsets (tracked offset {shift:+d}); lea: an address taken; count: operands:", file=out)
    table(frame_rows(ours, theirs, slots, shift), ("offset", "size", "ours", "our count", "retail count", "mark"),
          out)
    for note in our_notes + [f"retail: {note}" for note in their_notes]:
        print("  " + note, file=out)
    print(f"  check of the esp tracking on our code: {agreeing} of {total} named operands fall on their slot"
          + ("" if agreeing == total else "; the others (and retail's operands near them) are misplaced"), file=out)


# ---- operands

def symbol_numbers(events):
    """[(kind, number, name)] of the function's parameters, locals, globals and statics, by number."""
    found = {}
    for event in events:
        if event["e"] == "phase":
            for kind, number, name in event.get("symbols", []):
                found[(kind, number)] = name
        elif event["e"] == "compare":
            for kind, number, name in event["syms"]:
                if kind != 3:
                    found.setdefault((kind, number), name)
    return sorted(((kind, number, name) for (kind, number), name in found.items()), key=lambda r: r[1])


def print_operands(events, out=sys.stdout, constants=False, base=0):
    for event in events:
        if event["e"] == "entry" and event["line"]:
            print(f"entry {event['number']} (tmp#{event['number']:x}, mod 4 = {event['number'] % 4}) line "
                  f"{base + event['line'] - 1} op{event['opcode']:x}({', '.join(event['sources'])})", file=out)
    numbers = symbol_numbers(events)
    if numbers:
        print("symbol numbers of the function (a plain variable's key is 0x10000 | number << 5). They follow the\n"
              "first reference in the function, not the declaration order: the parameters from the last one,\n"
              "then the locals, the globals from 0x20:", file=out)
        table([(KINDS.get(kind, kind), f"#{number:x}", describe({"kind": kind, "id": number, "name": name}),
                f"{0x10000 | number << 5:#x}") for kind, number, name in numbers],
              ("kind", "number", "name", "key"), out)
        print(file=out)
    phases, phase, hidden, entries = OrderedDict(), "start", {}, OrderedDict()
    for event in events:
        if event["e"] == "phase":
            phase = event["name"]
            entries[phase] = OrderedDict()
        elif event["e"] == "compare":
            a, ka, b, kb = event["a"], event["ka"], event["b"], event["kb"]
            if kb > ka:
                a, ka, b, kb = b, kb, a, ka
            pairs = phases.setdefault(phase, OrderedDict())
            line = event.get("line") or 0
            where = (base + line - 1 if base else line) if line else None
            table_entries = entries.setdefault(phase, OrderedDict())
            for name in re.findall(r"tmp#([0-9a-f]+)", a + " " + b):
                entry = table_entries.setdefault(int(name, 16), {"line": where, "definition": None})
                entry["line"] = entry["line"] or where
            for kind, number, text in event["syms"]:
                if kind == 3 and number in table_entries and "?" not in text:
                    table_entries[number]["definition"] = text
            if kb < 0x10000 and not constants:
                hidden[phase] = hidden.get(phase, 0) + 1
                continue
            key = (a, ka, b, kb)
            if key not in pairs:
                pairs[key] = [0, where]
            pairs[key][0] += 1
    for number, (phase, pairs) in enumerate(phases.items(), 1):
        last = number == len(phases)
        skipped = f", {hidden[phase]} against a constant not shown (--constants)" if hidden.get(phase) else ""
        print(f"phase: {phase}{' (decides the code)' if last else ''}, {sum(c for c, _ in pairs.values())} "
              f"comparisons{skipped}", file=out)
        rows = [(str(where or "-"), a, f"{ka:#x}", "=" if ka == kb else ">", b, f"{kb:#x}", f"x{count}" if count > 1 else "")
                for (a, ka, b, kb), (count, where) in pairs.items()]
        table(rows, ("line", "first", "key", "", "second", "key", "seen"), out)
        if last and entries.get(phase):
            print("  table entries (tmp#N, numbered in the order the optimiser makes them; the key of *(tmp) uses\n"
                  "  only the number mod 4):", file=out)
            table([(f"tmp#{n:x}", n % 4, entry["definition"] or "not observable",
                    str(entry["line"] or "-")) for n, entry in sorted(entries[phase].items())],
                  ("entry", "mod 4", "stands for", "first line"), out)
        print(file=out)
    print("  first: the operand evaluated first (the larger key); =: equal keys, the written order stays;\n"
          "  line: the source line of the comparison (of the instruction the optimiser works on where the\n"
          "  tree has none); cvt: the conversion around a float operand", file=out)


def differing_lines(src, addr, name, listing, symbol):
    """(lines of our file with a differing instruction, those among them with an x87 compare)."""
    obj = run_dir() / f"{addr:08x}.obj"
    (code, relocs), _ = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))
    target, base, _ = diffclass.Original().sides(addr, code, relocs)
    target, base = whyline.without_tables(target, base, addr, relocs)
    entries = whyline.parse_listing(listing, symbol)
    lines, compares = set(), set()
    spots = whyline.spots([i[1:3] for i in target], [i[1:3] for i in base], True) + whyline.jumps(target, base, addr)
    for _, i1, i2, j1, j2 in spots:
        offsets = [base[j][0] for j in range(j1, j2)] or [base[min(j1, len(base) - 1)][0]]
        found = {line for offset in offsets for file, at in [whyline.lines_at(entries, offset)]
                 if file is None or file.replace("\\", "/").lower().endswith(src.name.lower()) for line in at}
        lines |= found
        if any(i[1].startswith(("fcom", "fucom")) for i in target[i1:i2] + base[j1:j2]):
            compares |= found
    return lines, compares


# the order the allocator takes the first free register in: values not live across a call, and across one
FREE_ORDER = ("eax", "ecx", "edx", "esi", "edi", "ebx", "ebp")
REGISTER = re.compile(r"\b(?:(e?)([abcd])[xlh]|(e?)(si|di|bp)l?)\b")


def registers_in(operands):
    """The full registers an operand text names, in order."""
    return [f"e{m[2]}x" if m[2] else f"e{m[4]}" for m in REGISTER.finditer(operands)]


def register_swaps(src, addr, name, listing, symbol):
    """{(our register, retail's register): [instruction count, our source lines]} where the two differ only
    in which register holds a value."""
    obj = run_dir() / f"{addr:08x}.obj"
    (code, relocs), _ = match.find(match.functions_in_obj(obj), name, match.SIG.get((src, addr)))
    target, base, _ = diffclass.Original().sides(addr, code, relocs)
    target, base = whyline.without_tables(target, base, addr, relocs)
    entries = whyline.parse_listing(listing, symbol)
    swaps = {}
    for _, i1, i2, j1, j2 in whyline.spots([i[1:3] for i in target], [i[1:3] for i in base], True):
        if i2 - i1 != j2 - j1:
            continue
        for theirs, ours in zip(target[i1:i2], base[j1:j2]):
            left, right = registers_in(ours[2]), registers_in(theirs[2])
            if theirs[1] != ours[1] or len(left) != len(right):
                continue
            lines = {line for file, at in [whyline.lines_at(entries, ours[0])]
                     if file is None or file.replace("\\", "/").lower().endswith(src.name.lower()) for line in at}
            for pair in dict.fromkeys(zip(left, right)):
                if pair[0] != pair[1]:
                    swap = swaps.setdefault(pair, [0, set()])
                    swap[0] += 1
                    swap[1] |= lines
    return swaps


def holders(passes, register, lines, base):
    """[(pass number, row)] of the candidates that have `register` in a block on one of `lines`."""
    found = []
    for entry in passes:
        for row in entry["candidates"].values():
            if row.get("reg") == register and any(base + line - 1 in lines
                                                  for index in row["blocks"]
                                                  for line in entry["blocks"][index]["lines"]):
                found.append((entry["number"], row))
    return found


def reference_values(passes, number, row):
    """What one more reference of `row` adds, per block it is referenced in: 2 x pressure x weight."""
    blocks = passes[number - 1]["blocks"]
    return sorted({2 * blocks[i]["pressure"] * blocks[i]["weight"]
                   for i in row["blocks"] if row["num"] in blocks[i]["refs"]})


def whole_value(passes, number, row):
    """A split piece's candidate in the class's first pass, where its place in the order was decided."""
    head = passes[number - 1]["first"]
    if head != number and row["sym"]:
        for other in passes[head - 1]["candidates"].values():
            if other["listed"] and other["sym"] and describe(other["sym"]) == describe(row["sym"]):
                return head, other
    return number, row


def wrong_register(passes, ours, retail, lines, base):
    """What the priority order says about an instruction on `lines` where retail has `retail` for our `ours`."""
    said = []
    values, rivals = ([whole_value(passes, *held) for held in holders(passes, register, lines, base)]
                      for register in (ours, retail))
    if not values:
        return [f"no candidate holds {ours} there: a scratch temporary or a constant's copy (--scratch)"]
    for number, value in values:
        have = f"{row_name(value, base)} (#{value['num']:x}, pass {number}, priority {value['priority']})"
        if value.get("prefs") and any(p.startswith(ours) for p in str(value["prefs"]).split()):
            have += f", which prefers {ours}"
        here = [(n, r) for n, r in rivals if passes[n - 1]["first"] == passes[number - 1]["first"]]
        if not here:
            if FREE_ORDER.index(retail) < FREE_ORDER.index(ours):
                said.append(f"{have}: {retail} is free there in our build and comes before {ours}, so the value "
                            f"passed it over (preference or cost, not priority)")
            else:
                said.append(f"{have}: nothing holds {retail} there; retail gives {ours} to a value ordered before "
                            f"this one (a candidate we do not have, or one now ordered after it)")
            continue
        for theirs, rival in here:
            gap = rival["priority"] - value["priority"]
            other = f"{row_name(rival, base)} (#{rival['num']:x}, priority {rival['priority']})"
            if theirs != number:
                said.append(f"{have} and {other} of pass {theirs}: one exists only as a split piece, so the order "
                            f"between them follows the split, not the priorities")
            elif gap >= 0:
                adds = "/".join(str(v) for v in reference_values(passes, number, value)) or "?"
                said.append(f"{have} is ordered after {other}, which took {retail}: raise the first by more than "
                            f"{gap} or lower the second as much (a reference of the first adds {adds})")
            elif FREE_ORDER.index(retail) < FREE_ORDER.index(ours):
                said.append(f"{have} chose before {other} and passed {retail} over: preference or cost, "
                            f"not priority")
            else:
                adds = "/".join(str(v) for v in reference_values(passes, theirs, rival)) or "?"
                said.append(f"{have} chose {ours} before {other}: order the second first, more than {-gap} "
                            f"points (a reference of it adds {adds}), so that it takes {ours}")
    return said


def print_wrong_registers(passes, swaps, base, out=sys.stdout):
    """Every (our register, retail register) pair of the instructions that differ only in registers."""
    if not swaps:
        return
    print("\nwrong registers (instructions that differ from the original only in a register), what holds them,\n"
          "and what the priority order would have to be (--compare A B: where the two score):", file=out)
    for (ours, retail), (count, lines) in sorted(swaps.items(), key=lambda s: -s[1][0]):
        lines = {line for line in lines if line}
        text = ", ".join(map(str, sorted(lines)[:6])) + ("..." if len(lines) > 6 else "")
        print(f"  retail has {retail} where we have {ours}: {count} instruction(s), lines {text}", file=out)
        for said in wrong_register(passes, ours, retail, lines, base):
            print(f"    {said}", file=out)


def demangled(tree):
    return re.sub(r"\?(\w+)@@[\w@$]+", r"\1", tree)


SHIFTS = 600  # the furthest renumbering print_operand_pairs tries, each way


def class_numbers(events):
    """{class: the numbers it takes, in order}. A class takes numbers in blocks of 32 and the blocks of all
    classes interleave, so its numbers jump: a function's locals run #1 to #1f and go on at, say, #1e0.
    "temporary": those made before the optimiser's table; "entry": the table's own, which come last, from
    blocks nobody interrupts."""
    blocks = [event["blocks"] for event in events if event["e"] == "phase"]
    start = min((event["number"] for event in events if event["e"] == "entry"), default=1 << 15)
    order = {name: [number for first, owner in (blocks[-1] if blocks else []) if owner == name
                    for number in range(first or 1, first + 32) if name != "temporary" or number < start]
             for name in ("local", "global", "temporary")}
    return {**order, "entry": range(start, 1 << 16)}


def class_of(kinds, number, numbers):
    if 3 in kinds:
        return "entry" if number >= numbers["entry"].start else "temporary"
    return "local" if 4 in kinds else "global"


def moved(key, leaves, kinds, start, step, numbers):
    """The key after `step` more numbers of one class (`kinds`) have been taken before number `start`, or None
    where that runs past the blocks the class has (where the next one starts is not known)."""
    low = key
    of = class_of(kinds, start, numbers)
    order = numbers[of]
    for kind, number, weight in leaves:
        if kind not in kinds or number < start or class_of(kinds, number, numbers) != of:
            continue
        at = bisect.bisect_left(order, number) + step
        if not 0 <= at < len(order):
            return None
        low += weight * (order[at] - number)
    return key & ~0xFFFF | low & 0xFFFF


def repositioned(key, leaves, numbers):
    """The key after the parameters are renumbered ({old: new}), as writing them in another order does."""
    low = key + sum(weight * (numbers.get(number, number) - number)
                    for kind, number, weight in leaves if kind == 5)
    return key & ~0xFFFF | low & 0xFFFF


def operand_pairs(events, base=0):
    """The last phase's sorted pairs, and the line and the meaning of every entry."""
    where, meaning, pairs = {}, {}, {}
    for event in events:
        if event["e"] == "phase":
            pairs = {}
        elif event["e"] == "entry" and event["line"]:
            where[event["number"]] = base + event["line"] - 1
            meaning[event["number"]] = f"op{event['opcode']:x}({', '.join(map(demangled, event['sources']))})"
        elif event["e"] == "compare" and min(event["ka"], event["kb"]) >= 0x10000:
            first, second = [(demangled(event[s]), event["k" + s], event["l" + s]) for s in "ab"]
            if second[1] > first[1]:
                first, second = second, first
            pair = pairs.setdefault(frozenset((first[0], second[0])), {"at": set()})
            pair["sides"] = first, second
            if event.get("line"):
                pair["at"].add(base + event["line"] - 1)
    return pairs, where, meaning


def pairs_near(pairs, where, meaning, lines):
    """{key: lines} of the pairs that bear on `lines`: sorted there, or (c2 keeps one entry for a value used
    twice, filed under its first line) built only of entries an expression there is made from."""
    todo, fed = [number for number, line in where.items() if line in lines], set()
    while todo:
        number = todo.pop()
        if number not in fed:
            fed.add(number)
            todo += [int(used, 16) for used in re.findall(r"tmp#([0-9a-f]+)", meaning.get(number, ""))]
    found = {}
    for key, pair in pairs.items():
        entries = {number for _, _, leaves in pair["sides"] for kind, number, _ in leaves if kind == 3}
        at = pair["at"] & lines or (pair["at"] if entries and entries <= fed else set())
        if at:
            found[key] = at
    return found


def print_operand_pairs(events, lines, compares, out=sys.stdout, base=0, detailed=False):
    """The last phase's pairs on the lines that differ from the original, and what would reverse each: a table
    with the nearest shifts, or (`detailed`) every number and every range."""
    class_order = class_numbers(events)
    names = {(kind, number): demangled(plain(name or "?")) for kind, number, name in symbol_numbers(events)}
    pairs, where, meaning = operand_pairs(events, base)

    def known(leaf):
        kind, number, _ = leaf
        if kind != 3:
            return f"{names.get((kind, number), '?')} = {KINDS.get(kind, kind)} #{number:x}"
        made = f", {meaning[number]}, line {where[number]}" if number in where else ""
        return f"tmp#{number:x} = entry {number} (mod 4 = {number % 4}{made})"

    def reversed_by(pair, shift, *move):
        (_, ka, la), (_, kb, lb) = pair["sides"]
        ka, kb = shift(ka, la, *move), shift(kb, lb, *move)
        return None not in (ka, kb) and kb > ka

    # parameters are numbered from the last one, referenced or not
    signature = sorted((number for kind, number in names if kind == 5), reverse=True)

    def reordered(number, position):
        order = [other for other in signature if other != number]
        order.insert(position, number)
        return {old: len(order) - at for at, old in enumerate(order)}

    def side_effects(key, shift, *move):
        return sorted({(line, line in near) for other, p in pairs.items()
                       if other != key and reversed_by(p, shift, *move) for line in p["at"]})

    def also_reverses(key, label, shift, *move):
        also = side_effects(key, shift, *move)
        return "".join(f"; {label} also reverses {', '.join(map(str, at))}{note}" for at, note in (
            ([line for line, differs in also if differs], ""),
            ([line for line, differs in also if not differs], ", which match now")) if at)

    def runs(steps):
        """"+68..+579" for each stretch of consecutive steps."""
        spans = []
        for step in steps:
            if spans and abs(step - spans[-1][1]) == 1:
                spans[-1][1] = step
            else:
                spans.append([step, step])
        return [f"{a:+}" if a == b else f"{a:+}..{b:+}" for a, b in spans]

    def mention_order(pair):
        """(first, second) names where both sides are a variable as such: the one mentioned later in the
        function has the larger number."""
        (a, _, la), (b, _, lb) = pair["sides"]
        if len(la) == 1 and len(lb) == 1 and la[0][2] == lb[0][2] == 0x20 and la[0][0] == lb[0][0] in (4, 7, 8):
            return names.get(tuple(la[0][:2]), a), names.get(tuple(lb[0][:2]), b)
        return None

    def renumberings(pair):
        """(kinds, number, shifts that reverse the pair, period) for each number its keys hash."""
        (_, _, la), (_, _, lb) = pair["sides"]
        for number, kinds in sorted({(number, {3: (3,), 4: (4,)}.get(kind, (7, 8)))
                                     for kind, number, _ in la + lb if kind in (3, 4, 7, 8)},
                                    key=lambda m: (m[1], m[0])):
            # the shift wraps with the 16 bits of the key
            period = 0x10000 // math.gcd(0x10000, *(weight for kind, _, weight in la + lb if kind in kinds))
            steps = [step for step in range(-SHIFTS, SHIFTS + 1)
                     if step and reversed_by(pair, moved, kinds, number, step, class_order)]
            if steps:
                yield kinds, number, steps, period

    def name_of(kinds, number):
        return f"tmp#{number:x}" if 3 in kinds else \
            next((names[kind, number] for kind in kinds if (kind, number) in names), "?")

    def spelled(text, depth=0):
        """`text` with every entry as what it stands for: `a + 4` for a member's address, else the operator
        and its operands. An entry whose making was not seen, or that gets too long, stays tmp#N."""
        text = re.sub(r"op2a5\(([^(),]+), ([^(),]+)\)", r"\1 + \2", text)
        text = re.sub(r"op291\(([^(),]+)\)", r"cvt \1", text)

        def stands_for(found):
            number = int(found[1], 16)
            inner = spelled(meaning[number], depth + 1) if number in meaning and depth < 3 else found[0]
            return inner if len(inner) <= 40 else found[0]
        return re.sub(r"tmp#([0-9a-f]+)", stands_for, text)

    def rows_of(key, pair, at):
        """The short table's rows for one pair: one per number that can move."""
        (a, ka, _), (b, kb, _) = pair["sides"]
        head = ", ".join(map(str, at)), f"{spelled(a)}  >  {spelled(b)}"
        if ka == kb:
            return [(*head, "", "", "", "equal keys: swap in the source")]
        if order := mention_order(pair):
            return [(*head, "", "", "", f"mention {order[0]} before {order[1]}")]
        rows = []
        for kinds, number, steps, period in renumberings(pair):
            up, down = [s for s in steps if s > 0], [s for s in steps if s < 0]
            nearest = [*up[:1], *down[-1:]]
            if period <= 8:
                now, needed = f"{number % period} mod {period}", \
                    f"{' or '.join(map(str, sorted({(number + s) % period for s in steps})))} mod {period}"
            else:
                order = class_order[class_of(kinds, number, class_order)]
                place = bisect.bisect_left(order, number)
                now, needed = str(number), " or ".join(str(order[place + s]) for s in nearest)
            best = min(nearest, key=lambda s: (abs(s), s < 0))
            breaks = [line for line, differs in side_effects(key, moved, kinds, number, best, class_order)
                      if not differs]
            rows.append((*(head if not rows else ("", "")),
                         f"{class_of(kinds, number, class_order)} {spelled(name_of(kinds, number))}"
                         + (f" ({where[number]})" if 3 in kinds and number in where else ""),
                         now, needed, " or ".join(f"{s:+}" for s in nearest)
                         + (f"  ({best:+} also turns {', '.join(map(str, breaks[:4]))}"
                            f"{',...' if len(breaks) > 4 else ''})" if breaks else "")))
        return rows or [(*head, "", "", "", "parameter order (--all)" if any(
            leaf[0] == 5 for _, _, leaves in pair["sides"] for leaf in leaves) else "no renumbering")]

    def advice(key, pair):
        (a, ka, la), (b, kb, lb) = pair["sides"]
        if ka == kb:
            return ["equal keys: the written order stays, swap the operands in the source"]
        if order := mention_order(pair):
            return [f"mention `{order[0]}` earlier in the function text than `{order[1]}` (a dead mention counts)"]
        found, small = [], False
        for kinds, start, steps, period in renumberings(pair):
            what = f"more {'entries' if start in class_order['entry'] else 'temporaries'} numbered before " \
                f"tmp#{start:x}" if 3 in kinds else \
                f"more {'locals' if 4 in kinds else 'globals'} mentioned before the first `{name_of(kinds, start)}`"
            nearest = min(steps, key=lambda step: (abs(step), step < 0))
            side = also_reverses(key, f"{nearest:+}", moved, kinds, start, nearest, class_order)
            small |= abs(nearest) <= (3 if 3 in kinds else 7)
            if period <= 8:
                shift = (f"a shift of {' or '.join(str(r) for r in sorted({step % period for step in steps}))} "
                         f"(mod {period}) in the")
                what = what.removeprefix("more ")
            else:
                shift = " or ".join(", ".join(runs(part)[:3]) for part in (
                    [s for s in steps if s > 0], [s for s in steps if s < 0][::-1]) if part)
            found.append(f"{shift} {what}{side}")
        for number in sorted({number for kind, number, _ in la + lb if kind == 5}, reverse=True):
            now = signature.index(number)
            positions = [at for at in range(len(signature))
                         if at != now and reversed_by(pair, repositioned, reordered(number, at))]
            if positions:
                at = min(positions, key=lambda at: abs(at - now))
                side = also_reverses(key, f"{at + 1}", repositioned, reordered(number, at))
                found.append(f"parameter `{names.get((5, number), '?')}` (now {now + 1} of {len(signature)}) written "
                             f"as number {', '.join(str(p + 1) for p in positions)}, in the definition and every "
                             f"call (a guess anyway for a static with a register convention){side}")
                small = True
        if not found:
            return ["no renumbering of its entries, variables or parameters reverses it"]
        if not small:
            found.append("a large shift comes from anywhere earlier in the function: one `for (i32 i = 0; ...)` "
                         "counter per loop instead of a shared one (or the reverse), an inline helper or a macro "
                         "such as MAX against the written-out test, a local against the repeated expression")
        return found

    # the optimiser can file a comparison under the statement after the instructions'
    near = lines | {line + 1 for line in lines}
    shown, sized, short, same = 0, 0, [], 0
    for key, at in sorted(pairs_near(pairs, where, meaning, near).items(), key=lambda item: min(item[1])):
        pair, at = pairs[key], sorted(at)
        (a, ka, la), (b, kb, lb) = pair["sides"]
        if ka >> 16 != kb >> 16:
            sized += 1
            continue
        if a == b:
            same += 1  # a square: both orders are the same code
            continue
        shown += 1
        if not detailed:
            short += rows_of(key, pair, at)
            continue
        print(f"line {', '.join(map(str, at))}: ours evaluates  {a} [{ka:#x}]  before  {b} [{kb:#x}]", file=out)
        for leaf in {tuple(leaf): None for leaf in la + lb}:
            print(f"    {known(leaf)}", file=out)
        for text in advice(key, pair):
            print(f"  reverse: {text}", file=out)
    if not lines:
        print("no instruction differs from the original: nothing to reorder", file=out)
        return
    if short:
        table(short, ("line", "ours: first > second", "number (its line)", "now", "needed", "shift that reverses it"),
              out)
    if same:
        print(f"{same} square(s) on these lines not shown: both orders are the same", file=out)
    if compares:
        print(f"x87 compare on line {', '.join(map(str, sorted(compares)))}: a relational float compare is not "
              "sorted by key; only the written operands can move it (brain/vc8/x87.md)", file=out)
    if sized:
        print(f"{sized} pair(s) on these lines differ in size or depth, which orders them whatever the numbers "
              "are (--all)", file=out)
    if not shown and not compares:
        print(f"no operand sort on the lines that differ ({', '.join(map(str, sorted(lines)))}): the order there "
              "has another cause (registers view, statement order)", file=out)
    elif shown and not detailed:
        print("  (leave a pair the original has the same way round. shift: that many more entries, locals or globals\n"
              "   made before this one; mod 4: any shift with that remainder. Code before the table only moves it by\n"
              "   32s. `--variants` tries spellings, `--all` has every range; what adds an entry or a local:\n"
              "   brain/vc8/x87.md)", file=out)
    elif shown:
        print("  (ours: the first is loaded, or is the base of [a+b]; if the original has it that way round, leave "
              "the pair.\n   Entries: one per operator, cast or compare, three per load or store through a pointer, "
              "in code on any earlier line)", file=out)

def compare_variants(src, addr, name, arguments, given):
    """One traced compile per spelling: the report as it is, then what each spelling changes in it."""
    import spell

    _, texts, said = spell.variants(given, src.read_text(encoding="latin-1"), addr)
    work = OUT / f"variants.{os.getpid()}"  # concurrent runs share one worktree
    arguments = [a for a in arguments if a != "--variants"]
    first = None
    try:
        for number, (text, pick) in enumerate(sorted(texts.items(), key=lambda item: any(item[1]))):
            copy = work / str(number) / src.name
            copy.parent.mkdir(parents=True, exist_ok=True)
            copy.write_text(text, encoding="latin-1")
            run = subprocess.run([sys.executable, __file__, *arguments, "--copy", str(copy)],
                                 capture_output=True, text=True, errors="replace")
            if run.returncode:
                print(f"\n== {said(pick)}: {(run.stderr or run.stdout).strip()[-600:]}")
                continue
            scored = spell.score((src, addr, name, text, copy.with_suffix(".obj")))
            score = "EXACT" if scored.get("exact") else scored.get("score", scored.get("error"))
            report = [re.sub(r" {2,}", "  ", line) for line in run.stdout.splitlines()]  # column widths differ
            if first is None:
                first = report
                print(f"== {said(pick)}: {score}", *report, sep="\n")
                continue
            changed = list(difflib.unified_diff(first, report, lineterm="", n=0))[2:]
            print(f"\n== {said(pick)}: {score}" + ("" if changed else "  (same report)"), *changed, sep="\n")
    finally:
        shutil.rmtree(work, ignore_errors=True)
        shutil.rmtree(spell.WORK, ignore_errors=True)
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("view", choices=("registers", "slots", "operands"))
    parser.add_argument("function", help="0xADDR or name of a FUNCTION or STUB in src/")
    parser.add_argument("--brief", nargs="+", metavar="NAME",
                        help="registers: only these candidates (NAME, #cand, NAME@LINE, or @LINE)")
    parser.add_argument("--compare", nargs=2, metavar=("A", "B"), help="registers: two candidates block by block")
    parser.add_argument("--pass", dest="pass_number", type=int, help="registers: the pass for --compare")
    parser.add_argument("--all-blocks", action="store_true",
                        help="registers --compare: also blocks where both candidates score 0")
    parser.add_argument("--scratch", action="store_true", help="registers: also the scratch temporaries")
    parser.add_argument("--retail", action="store_true",
                        help="slots: also retail's stack operands by offset next to ours")
    parser.add_argument("--swap", nargs=2, action="append", default=[], metavar=("A", "B"),
                        help="slots: which reference count changes would swap the slots of these values")
    parser.add_argument("--max", type=int, default=2, help="slots --swap: largest change tried per slot")
    parser.add_argument("--no-fewer", action="store_true", help="slots --swap: only added references")
    parser.add_argument("--constants", action="store_true",
                        help="operands --comparisons: also those against a constant (which always goes last)")
    parser.add_argument("--all", action="store_true",
                        help="registers: also candidates left in memory before ordering; operands: for each pair the "
                             "keys, what each number stands for and every shift that reverses it")
    parser.add_argument("--comparisons", action="store_true",
                        help="operands: every comparison of every phase, the symbol numbers and the table entries")
    parser.add_argument("--variants", action="store_true",
                        help="read <<<< ==== >>>> spellings (as tools/spell.py takes them) from stdin and show "
                             "each one's score and the report's lines it changes")
    parser.add_argument("--copy", type=Path, help=argparse.SUPPRESS)
    args = parser.parse_args()
    found = diffclass.targets([args.function])
    if len(found) != 1:
        parser.error(f"{args.function}: " + ("no FUNCTION or STUB in src/" if not found else
                     "several functions, give the address: " + ", ".join(f"0x{a:08x} {n}" for _, a, n, _ in found)))
    src, addr, name, _ = found[0]
    unit = src.relative_to(match.ROOT)
    began = time.time()
    if args.variants:
        return compare_variants(src, addr, name, sys.argv[1:], sys.stdin.read())
    try:
        symbol = reloccheck.TU(src, match.compile_tu(src)).symbol(addr, name).name
        events, listing = trace(args.view, src, addr, symbol, copy=args.copy, everything=not args.copy)
        if not any(event["e"] == "function" for event in events):
            raise TraceError(f"{symbol} was not compiled in {unit} (inlined?)")
        print(f"{symbol} in {unit}")
        base = function_base(listing, symbol, name.split("::")[-1], (args.copy or src).read_text(errors="replace"))
        if args.view == "registers":
            passes = split_passes(events)
            if args.brief:
                print_brief(passes, base, args.brief)
            elif args.compare:
                compare(passes, base, *args.compare, pass_number=args.pass_number, all_blocks=args.all_blocks)
            else:
                print_registers(passes, base, everything=args.all)
                print_held_constants(passes, base)
                print_wrong_registers(passes, register_swaps(src, addr, name, listing, symbol), base)
                if args.scratch:
                    print_scratch(events, base)
        elif args.view == "slots":
            print_slots(events, listing, symbol, base=base)
            print_slot_sort(events, listing, symbol, args.swap, args.max, not args.no_fewer)
            if args.retail:
                print()
                print_retail_frame(src, addr, name, listing)
        elif args.comparisons or args.constants:
            print_operands(events, constants=args.constants, base=base)
        else:
            print_operand_pairs(events, *differing_lines(src, addr, name, listing, symbol), base=base,
                                detailed=args.all)
    except TraceError as error:
        print(f"c2trace: {error}", file=sys.stderr)
        return 1
    print(f"({time.time() - began:.1f} s)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())

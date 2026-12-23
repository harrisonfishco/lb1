"""What an open claim (#6: an issue labelled `claim`, or titled so) covers.
Shared by tools/progress.py (map, todo list, make next) and tools/alfred.py,
whose workflows check out these two files alone: nothing here may need more.

Only the issue title and the form's first answer ("What are you taking?")
count, so an address mentioned in a note claims nothing. A claim names, as
many as it likes:
  0x6dc300             the function containing it
  0x5ae000-0x5b2000    a range, end exclusive, on one line
  src/a/b.cpp          the functions of that file nobody has listed by address
A claim is a notice, not a lock: it blocks no PR. The oldest claim that lists
a function by address or range has it, whatever files anyone claims; failing
that, the oldest that names its file.
"""
import re

# [ \t], not \s: the dash of the next list item is not a range.
SPAN = re.compile(r"\b0x([0-9a-fA-F]{5,8})(?:[ \t]*(?:-|\.\.|to)[ \t]*0x([0-9a-fA-F]{5,8}))?")
FILE = re.compile(r"\bsrc/[\w./-]+\.(?:cpp|c)\b")


def is_claim(issue):
    """The `claim` label, or a title that starts with the word: GitHub drops the form's label from an issue that
    someone without write access opens through `gh` or the API."""
    return (any(l["name"] == "claim" for l in issue["labels"])
            or re.match(r"claim\b", issue["title"], re.I) is not None)


def text_of(issue):
    """The part of an issue ({title, body}) that claims something."""
    parts = re.split(r"^### ", issue["body"] or "", flags=re.M)
    return issue["title"] + "\n" + (parts[1] if len(parts) > 1 else parts[0])


def spans(text):
    """[(first, end)] of the addresses and ranges it lists."""
    return [(int(lo, 16), int(hi, 16) if hi else int(lo, 16) + 1) for lo, hi in SPAN.findall(text)]


def files(text):
    return set(FILE.findall(text))


def holder(claims, addr, path):
    """The (issue, login, text) that has the function at addr in file path, or None."""
    claims = sorted(claims)
    return next((c for c in claims if any(lo <= addr < hi for lo, hi in spans(c[2]))),
                next((c for c in claims if path in files(c[2])), None))

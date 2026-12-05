"""
Changes of the reference manual for the DJGPP port of Hanla Pro 3.0.

The manual text in orig/ is the original one.  What is said about the port
(left out, changed, added) is in portdata.py and applied here before the
pages are made, so the original text stays as it was and every change is in
one place.

  EDITS     per part, a list of changes of the text, applied in order:

    ("cut", begin, end, new)      the lines from the one containing begin
                                  (it must be the only one) to the first
                                  one from there containing end are
                                  replaced by the lines of new
    ("cutto", begin, stop, new)   the same, but up to the line containing
                                  stop, which is kept
    ("cutfirst", begin, end, new) as cut, at the first line with begin
    ("cuttofirst", begin, stop, new)  as cutto, at the first line
    ("cutall", begin, end, new)   as cut, wherever begin is found
    ("line", text, new)           the only line containing text is
                                  replaced by the lines of new
    ("rep", old, new)             old, found exactly once in the whole
                                  text, is replaced by new
    ("repall", old, new)          every old is replaced by new

            new == "" leaves the lines out.  A paragraph of new may be one
            long line: mkdoc.py wraps nothing.

  DROP      entries left out, by title
  NOTES     a "DJGPP 판" section added to an entry

After the edits, code lines lose the far and near keywords and farmalloc,
farfree become malloc, free: the port is a 32-bit flat model program, and
hlcompat.h defines those words away only so that old sources compile.
"""
import re

from portdata import EDITS, DROP, NOTES


def _fail(key, msg):
    raise SystemExit("portedit %s: %s" % (key, msg))


def _new(new):
    return [] if new == "" else new.strip("\n").split("\n")


def _end(lines, b, end, key, begin):
    e = b
    while end not in lines[e]:
        e += 1
        if e >= len(lines):
            _fail(key, "no %r after %r" % (end, begin))
    return e


def _apply(op, lines, key):
    kind = op[0]
    if kind in ("cut", "cutto", "cutfirst", "cuttofirst", "cutall"):
        _, begin, end, new = op
        found = [i for i, l in enumerate(lines) if begin in l]
        if not found or (kind in ("cut", "cutto") and len(found) != 1):
            _fail(key, "%r is on %d lines" % (begin, len(found)))
        if kind != "cutall":
            found = found[:1]
        for b in reversed(found):
            e = _end(lines, b, end, key, begin)
            if kind.startswith("cutto"):
                e -= 1
            lines = lines[:b] + _new(new) + lines[e + 1:]
        return lines
    if kind == "line":
        _, text, new = op
        found = [i for i, l in enumerate(lines) if text in l]
        if len(found) != 1:
            _fail(key, "%r is on %d lines" % (text, len(found)))
        b = found[0]
        return lines[:b] + _new(new) + lines[b + 1:]
    if kind in ("rep", "repall"):
        _, old, new = op
        text = "\n".join(lines)
        n = text.count(old)
        if n == 0 or (kind == "rep" and n != 1):
            _fail(key, "found %d times: %r" % (n, old[:60]))
        return text.replace(old, new).split("\n")
    _fail(key, "bad edit %r" % (op,))


FAR = [
    (re.compile(r"\((far|near)\s+\*"), "(*"),
    (re.compile(r"(?<![(\w])(far|near|huge)\s+(?=[*A-Za-z_])(?!pointer)"),
     ""),
    (re.compile(r"\bfarmalloc\b"), "malloc"),
    (re.compile(r"\bfarcalloc\b"), "calloc"),
    (re.compile(r"\bfarrealloc\b"), "realloc"),
    (re.compile(r"\bfarfree\b"), "free"),
]


def unfar(line):
    for rx, new in FAR:
        line = rx.sub(new, line)
    return line


def edit_part(key, lines):
    for op in EDITS.get(key, []):
        lines = _apply(op, lines, key)
    return [unfar(l) for l in lines]


def edit_entries(key, chapters):
    drop = set(DROP.get(key, []))
    found = set()
    for ch in chapters:
        keep = []
        for e in ch["entries"]:
            if e["title"] in drop:
                found.add(e["title"])
                continue
            keep.append(e)
        ch["entries"] = keep
    if drop - found:
        _fail(key, "no entry %s" % sorted(drop - found))
    notes = dict(NOTES.get(key, {}))
    for ch in chapters:
        for e in ch["entries"]:
            if e["title"] in notes:
                e["sections"].append(["DJGPP 판", _new(notes.pop(e["title"]))])
    if notes:
        _fail(key, "no entry %s" % sorted(notes))

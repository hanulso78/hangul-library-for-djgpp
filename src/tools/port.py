#!/usr/bin/env python3
"""
Mechanical first pass of the Hanla Pro 3.0 -> DJGPP port.

Copies the portable C sources and headers of the original library into the
src tree with lower-case names and applies byte-level (encoding-neutral)
rewrites.  The original files are written in Johab (KSSM) and contain Johab
string literals that the library needs at run time, so the bytes are never
decoded.

Files that need real rewriting (device drivers, BIOS/DOS access, mouse and
keyboard low level) are NOT produced here; they live in the tree as
hand-written sources and are listed in skip.txt so that a re-run never
clobbers them.

usage: python port.py <HLIBSRC dir> <src dir>
       python port.py --examples <EXAMPLES dir> <demo dir>
"""
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
LIBDIRS = ["HANOUT", "HANIN", "HANMOU", "HANWOUT"]

# Original sources that are replaced by hand-written DJGPP code.
# Paths are relative to HLIBSRC, upper case, forward slashes; a trailing
# slash skips a whole directory.
SKIP = [x.strip() for x in open(os.path.join(HERE, "skip.txt"))
        if x.strip() and not x.startswith("#")]


def skipped(rel):
    for s in SKIP:
        if rel == s or (s.endswith("/") and rel.startswith(s)):
            return True
    return False


SCALAR = (rb'(\s+(?:unsigned\s+long|unsigned|int|bool|word|long|byte|'
          rb'window_t|wincoord_t)\s+\w+(?:\s*=[^;{,]*)?'
          rb'(?:\s*,\s*\w+(?:\s*=[^;{,]*)?)*\s*;)')

SUBS = [
    (rb'#include\s*<alloc\.h>', b'#include <stdlib.h>'),
    (rb'#include\s*<mem\.h>', b'#include <string.h>'),
    (rb'#include\s*<io\.h>', b'#include <io.h>\r\n#include <unistd.h>'),
    (rb'#include\s*"handetect\.h"', b'#include "handetec.h"'),
    # Scalar variables that are read-only for users: the library writes them
    # through casts, which GCC is entitled to optimise away for const
    # objects.  Constant tables keep their qualifier.
    (rb'\bconst' + SCALAR, rb'/*const*/\1'),
]

# Per-file fixes: (relative lower-case path) -> [(old, new), ...]
PATCHES = {}
exec(open(os.path.join(HERE, "patches.py"), "rb").read().decode("latin-1"))


def convert(data, rel):
    data = data.replace(b'\x1a', b'')
    for pat, rep in SUBS:
        data = re.sub(pat, rep, data)
    for patch in PATCHES.get(rel, []):
        if len(patch) == 3:             # ("re", pattern, replacement)
            data, n = re.subn(patch[1], patch[2], data, flags=re.S | re.M)
            if n == 0:
                raise SystemExit("patch does not apply: %s: %r"
                                 % (rel, patch[1]))
        else:
            old, new = patch
            if old not in data:
                raise SystemExit("patch does not apply: %s: %r" % (rel, old))
            data = data.replace(old, new)
    return data


def copy(src, dst, rel):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    with open(src, "rb") as fp:
        data = fp.read()
    with open(dst, "wb") as fp:
        fp.write(convert(data, rel))


# Examples that are not part of the port:
#   - BGI Modes (the Borland Graphics Interface does not exist in DJGPP)
#   - programs built around real mode interrupt service routines
EXAMPLES_SKIP = set("""EX_CMOD.C EX_CMOD2.C EX_CMOD3.C EX_CMOD4.C EX_CMOD5.C
EX_MOU.C EX_PIE.C HELLOBGI.C HELLOENG.C
EX_TIMER.C HANTERM.C HANVT100.C TEXTTERM.C""".split())


def examples(srcdir, dstdir):
    """Convert the example programs (python port.py --examples SRC DST)"""
    n = 0
    for f in sorted(os.listdir(srcdir)):
        if os.path.splitext(f)[1].upper() not in (".C", ".H", ".INC"):
            continue
        if f.upper() in EXAMPLES_SKIP:
            continue
        copy(os.path.join(srcdir, f), os.path.join(dstdir, f.lower()),
             "examples/" + f.lower())
        n += 1
    print("converted", n, "example files")


def main():
    if sys.argv[1] == "--examples":
        examples(sys.argv[2], sys.argv[3])
        return
    srcroot, dstroot = sys.argv[1], sys.argv[2]
    n = 0
    for lib in LIBDIRS:
        for d, _, files in os.walk(os.path.join(srcroot, lib)):
            for f in files:
                if not f.upper().endswith(".C"):
                    continue
                rel = os.path.relpath(os.path.join(d, f), srcroot)
                rel = rel.replace("\\", "/").upper()
                if skipped(rel):
                    continue
                copy(os.path.join(d, f), os.path.join(dstroot, rel.lower()),
                     rel.lower())
                n += 1
    inc = os.path.join(srcroot, "INCLUDE")
    for f in os.listdir(inc):
        rel = "INCLUDE/" + f.upper()
        if not f.upper().endswith(".H") or skipped(rel):
            continue
        copy(os.path.join(inc, f),
             os.path.join(dstroot, "include", f.lower()), rel.lower())
        n += 1
    fix_headers(os.path.join(dstroot, "include"))
    print("converted", n, "files")


def fix_headers(inc):
    """hanget.h uses enum charkind_t before hanin.h defines it.  Turbo C
    accepted the forward reference, GCC needs the complete type, so the
    definition moves to hanget.h (which hanin.h includes)."""

    def rd(name):
        with open(os.path.join(inc, name), "rb") as fp:
            return fp.read()

    def wr(name, data):
        with open(os.path.join(inc, name), "wb") as fp:
            fp.write(data)

    hanin, hanget = rd("hanin.h"), rd("hanget.h")
    m = re.search(rb'enum charkind_t \{.*?\};\r?\n', hanin, re.S)
    if m and b'enum charkind_t {' not in hanget:
        block = m.group(0)
        hanin = hanin.replace(block,
                              b'/* enum charkind_t: see hanget.h */\r\n')
        mark = b'/* Key input buffer */'
        assert mark in hanget
        hanget = hanget.replace(mark, block + b'\r\n' + mark, 1)
        wr("hanin.h", hanin)
        wr("hanget.h", hanget)


if __name__ == "__main__":
    main()

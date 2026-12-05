#!/usr/bin/env python3
"""
Convert a UTF-8 text file to Johab (the Hangul code of the Hanla Pro
library and of its sources).  ASCII, including the backslash, is copied
unchanged; lines end with CR LF.

A Johab trail byte can be 0x5C (backslash), which a C compiler would take
for an escape inside a string literal.  The script refuses such text so
that the problem is noticed; reword the string or write the character with
hexadecimal escapes.

usage: python u2johab.py input.utf8 output
"""
import sys


def main():
    with open(sys.argv[1], encoding="utf-8") as fp:
        text = fp.read()
    out = bytearray()
    for lineno, line in enumerate(text.split("\n"), 1):
        for ch in line:
            if ord(ch) < 0x80:
                out.append(ord(ch))
                continue
            code = ch.encode("johab")
            if code[1:] == b"\\":
                raise SystemExit("%s:%d: the Johab code of %r ends in a "
                                 "backslash" % (sys.argv[1], lineno, ch))
            out += code
        out += b"\r\n"
    if out.endswith(b"\r\n\r\n"):
        del out[-2:]
    with open(sys.argv[2], "wb") as fp:
        fp.write(out)


if __name__ == "__main__":
    main()

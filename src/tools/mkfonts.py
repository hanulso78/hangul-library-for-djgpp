#!/usr/bin/env python3
"""
Make the linked-in fonts of the Hanla Pro library.

The original distribution linked the fonts from HANFONT.LIB, HANFNT24.LIB
and HANFNTSG.LIB, which were the font files of the FONTS directory turned
into object modules.  This script turns the same font files into C arrays.

    *.FNT   16 dot bitmap fonts          -> _NAME_font
    *.F24   24 dot bitmap fonts          -> _NAME_font24
    *.FSG   font segment files           -> _NAME_fontseg
            (without the 128 byte file header, like a loaded font)

Only the fonts that the headers declare are generated; the others (Hanja
and the fonts meant to be loaded at run time) stay files.

usage: python mkfonts.py <FONTS dir> <output dir>
"""
import os
import sys

FNT = """HAN10MD1 HAN8MD1 HAN8MD2 HAN8GD1 HAN8GS1 HAN8GD2 HAN8GS2 HAN8GD3
HAN412GS1 HAN213GD1 HAN212MD1 HAN212GD1 HAN113GD1 HAN121GD1
ENGMD1 ENGMD2 ENGMD3 ENGMD4 ENGGD5 ENGMD6 ENGGS6
ENGAUX1 ENGAUX2 ENGAUX3 ENGAUX4 ENGAUX5 ENGAUX6
HGR1 ISPC EGR1 EGR2 EGR3 EGR4 EGR5 EGR6 KSS1 IKS""".split()

F24 = """HAN7MD1 HAN7GD1 HAN5GD1
ENGAUX1 ENGAUX2 ENGAUX3 ENGAUX4 ENGAUX5 ENGAUX6 ISPC IKS""".split()

FSG = """HGMJ16 HGGT16 HGSM16 HGPG16 HGMJ24 HGGT24 HGSM24 HGPG24
ENMJ16 ENGT16 ENSS16 ENPG16 ENMJ24 ENGT24 ENSS24 ENPG24""".split()

SEGHEADERSIZE = 0x80


def prepare_hangul_segment(data):
    """A linked-in Hangul font segment is used as it is, without the loader
    (loadhanfontseg in hanout/font/ldhg.c) that turns the table of font
    counts of the composition table into a table of font indices.  Do here
    what the loader does: count -> index of the first font, 0 -> -1."""
    data = bytearray(data)
    segheader = 22                      # sizeof(segheader_t)
    nfonts = segheader + 2 + 2 + 4      # ByteSize, TableID, NChars[4]
    index = 0
    for i in range(3 * 32):             # NFonts[3][MAXHANCHARS]
        off = nfonts + i * 2
        n = data[off] | (data[off + 1] << 8)
        if n >= 0x8000:
            raise SystemExit("invalid Hangul font segment")
        v = 0xffff if n == 0 else index
        index += n
        data[off] = v & 0xff
        data[off + 1] = v >> 8
    return bytes(data)


def emit(outdir, cname, symbol, source, data):
    path = os.path.join(outdir, cname)
    with open(path, "w", newline="\n") as fp:
        fp.write("/* %s: made from %s by mkfonts.py, do not edit */\n\n"
                 % (cname, source))
        fp.write("unsigned char %s[%d] = {\n" % (symbol, len(data)))
        for i in range(0, len(data), 12):
            fp.write("    " + " ".join("0x%02x," % b for b in data[i:i + 12])
                     + "\n")
        fp.write("};\n")


def main():
    fontdir, outdir = sys.argv[1], sys.argv[2]
    os.makedirs(outdir, exist_ok=True)
    jobs = ([(n, ".FNT", "_%s_font", "f16", 0) for n in FNT] +
            [(n, ".F24", "_%s_font24", "f24", 0) for n in F24] +
            [(n, ".FSG", "_%s_fontseg", "fsg", SEGHEADERSIZE) for n in FSG])
    for name, ext, symfmt, prefix, skip in jobs:
        # DOS file names: at most 8 characters
        source = name[:8] + ext
        with open(os.path.join(fontdir, source), "rb") as fp:
            data = fp.read()[skip:]
        if ext == ".FSG" and name.startswith("HG"):
            data = prepare_hangul_segment(data)
        emit(outdir, "%s_%s.c" % (prefix, name.lower()), symfmt % name,
             source, data)
    print("made", len(jobs), "fonts")


if __name__ == "__main__":
    main()

/*
 *      File FONTATTR.C
 *      Make the attributes of a font image
 *
 *      DJGPP port of A16*.C and A24*.C, which were inline assembly: bold,
 *      outline, three-dimensional, faint, shadow, underline, frame, block
 *      and reverse for the 8x16, 16x16, 12x24 and 24x24 fonts.
 *
 *      A font image is a sequence of rows; a row is 1, 2 or 3 bytes with
 *      the leftmost pixel in the most significant bit.  The 12x24 font
 *      uses the upper 12 bits of 2 bytes.
 */


#include "hanfdef.h"
#include "_hanout.h"

extern int _blockheight;

#define MAXROWS 24


/** Row access *************************************************************/

/* Read and write a row as a number, leftmost pixel in the highest bit */

static __inline__ unsigned long getrow(const byte *p, int bpr)
{
    unsigned long v = p[0];

    if (bpr > 1) v = (v << 8) | p[1];
    if (bpr > 2) v = (v << 8) | p[2];
    return v;
}

static __inline__ void putrow(byte *p, int bpr, unsigned long v)
{
    if (bpr > 2) p[2] = (byte)v, v >>= 8;
    if (bpr > 1) p[1] = (byte)v, v >>= 8;
    p[0] = (byte)v;
}

#define ROWMASK(bpr) ((1UL << ((bpr) * 8)) - 1)


/** Attribute makers *******************************************************/

static void makebold(byte *f, int bpr, int rows)
{
    int i;

    for (i = 0; i < rows; i++, f += bpr) {
        unsigned long v = getrow(f, bpr);

        putrow(f, bpr, v | (v >> 1));
    }
}

static void makeoutline(byte *f, int bpr, int rows)
{
    unsigned long t[MAXROWS], v[MAXROWS];
    unsigned long mask = ROWMASK(bpr);
    int i;

    for (i = 0; i < rows; i++) t[i] = getrow(f + i * bpr, bpr);
    for (i = 0; i < rows; i++)
        v[i] = t[i] | (t[i] >> 1) | ((t[i] << 1) & mask);
    for (i = 1; i < rows; i++) v[i] |= t[i - 1];
    for (i = 1; i < rows; i++) v[i - 1] |= t[i];
    for (i = 0; i < rows; i++) putrow(f + i * bpr, bpr, v[i] ^ t[i]);
}

static void makethreed(byte *f, int bpr, int rows)
{
    unsigned long t[MAXROWS];
    int i;

    for (i = 0; i < rows; i++) t[i] = getrow(f + i * bpr, bpr);
    for (i = rows - 1; i > 0; i--)
        putrow(f + i * bpr, bpr, (t[i] | (t[i - 1] >> 1)) ^ t[i]);
    putrow(f, bpr, 0);
}

/* The dot pattern of faint and shadow: aa.. on even rows, 55.. on odd */
/* rows, limited to the width of the font                              */

static unsigned long dotpattern(int row, int bpr, int width)
{
    unsigned long v = (row & 1) ? 0x555555UL : 0xaaaaaaUL;

    v &= ROWMASK(bpr);
    v &= ~((1UL << (bpr * 8 - width)) - 1);
    return v;
}

static void makefaint(byte *f, int bpr, int rows, int width)
{
    int i;

    for (i = 0; i < rows; i++, f += bpr)
        putrow(f, bpr, getrow(f, bpr) & dotpattern(i, bpr, width));
}

static void makeshadow(byte *f, int bpr, int rows, int width)
{
    int i;

    for (i = 0; i < rows; i++, f += bpr)
        putrow(f, bpr, getrow(f, bpr) | dotpattern(i, bpr, width));
}

static void makeunder(byte *f, int bpr, int rows)
{
    memset(f + (rows - 1) * bpr, 0xff, bpr);
}

static void makeframe(byte *f, int bpr, int rows, int width)
{
    unsigned long sides = (1UL << (bpr * 8 - 1)) | (1UL << (bpr * 8 - width));
    int i;

    for (i = 0; i < bpr; i++) {
        f[i] = ~f[i];
        f[(rows - 1) * bpr + i] = ~f[(rows - 1) * bpr + i];
    }
    for (i = 1; i < rows - 1; i++)
        putrow(f + i * bpr, bpr, getrow(f + i * bpr, bpr) ^ sides);
}

static void makeblock(byte *f, int bpr, int rows)
{
    int n = _blockheight, i;

    if (n <= 0) return;
    if (n > rows) n = rows;
    f += (rows - n) * bpr;
    for (i = 0; i < n * bpr; i++) f[i] = ~f[i];
}

static void makereverse(byte *f, int bpr, int rows)
{
    int i;

    for (i = 0; i < rows * bpr; i++) f[i] = ~f[i];
}


/** Entries ****************************************************************/

#define ATTRIBUTES(SIZE, BPR, ROWS, WIDTH)                                    \
void _makebold##SIZE(void far *fontbuf)                                       \
{                                                                             \
    makebold((byte *)fontbuf, BPR, ROWS);                                     \
}                                                                             \
void _makeoutline##SIZE(void far *fontbuf)                                    \
{                                                                             \
    makeoutline((byte *)fontbuf, BPR, ROWS);                                  \
}                                                                             \
void _makethreed##SIZE(void far *fontbuf)                                     \
{                                                                             \
    makethreed((byte *)fontbuf, BPR, ROWS);                                   \
}                                                                             \
void _makefaint##SIZE(void far *fontbuf)                                      \
{                                                                             \
    makefaint((byte *)fontbuf, BPR, ROWS, WIDTH);                             \
}                                                                             \
void _makeshadow##SIZE(void far *fontbuf)                                     \
{                                                                             \
    makeshadow((byte *)fontbuf, BPR, ROWS, WIDTH);                            \
}                                                                             \
void _makeunder##SIZE(void far *fontbuf)                                      \
{                                                                             \
    makeunder((byte *)fontbuf, BPR, ROWS);                                    \
}                                                                             \
void _makeframe##SIZE(void far *fontbuf)                                      \
{                                                                             \
    makeframe((byte *)fontbuf, BPR, ROWS, WIDTH);                             \
}                                                                             \
void _makeblock##SIZE(void far *fontbuf)                                      \
{                                                                             \
    makeblock((byte *)fontbuf, BPR, ROWS);                                    \
}                                                                             \
void _makereverse##SIZE(void far *fontbuf)                                    \
{                                                                             \
    makereverse((byte *)fontbuf, BPR, ROWS);                                  \
}

ATTRIBUTES(8x16, 1, 16, 8)
ATTRIBUTES(16x16, 2, 16, 16)
ATTRIBUTES(12x24, 2, 24, 12)
ATTRIBUTES(24x24, 3, 24, 24)

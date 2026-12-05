/*
 *      File DEVPLAN.C
 *      Device drivers for the 16 color planar modes
 *
 *        EGA   640x350, 640x400, 640x480 (standard VGA), 800x600
 *        E1K   1024x768, 1280x1024 (more than 64K per plane)
 *
 *      Rewritten in C for the DJGPP port (originals: HANDEV\EGA, E1K).
 *      Bank switching is hidden in hl_vaddr(), so both devices share one
 *      implementation.  Data formats seen by the caller are unchanged:
 *
 *        fonts    one bit per pixel, rows padded to bytes, MSB first
 *        images   word px % 8, word bytes per row, then the planes 3, 2,
 *                 1, 0; each plane is height rows of display memory bytes
 *        sprites  shape = stream of 4-bit pixels (high nibble first),
 *                 mask = stream of bits (MSB first), no row padding
 *
 *      Every function leaves the VGA registers in the BIOS default state
 *      (write mode 0, read mode 0, all planes and bits enabled).
 */


#include "hanclip.h"
#include "hancoord.h"
#include "handev.h"
#include "hlvideo.h"
#include "_hanout.h"


/** VGA registers **********************************************************/

#define SEQ  0x3c4      /* Sequencer                      */
#define GDC  0x3ce      /* Graphics controller            */

#define SEQ_MAPMASK   0x02
#define GDC_SETRESET  0x00
#define GDC_ENABLESR  0x01
#define GDC_FUNCTION  0x03
#define GDC_READMAP   0x04
#define GDC_MODE      0x05
#define GDC_BITMASK   0x08

#define setseq(index, value) outportw(SEQ, ((value) << 8) | (index))
#define setgdc(index, value) outportw(GDC, ((value) << 8) | (index))

#define MAXLINEBYTES (2048 / 8 + 2)

#define VOFF(x, y) ((unsigned long)(y) * _bpsl + ((x) >> 3))


/** Register set up ********************************************************/

/* Draw with a solid color through the bit mask */

static void beginsolid(int color)
{
    setgdc(GDC_MODE, 0x00);
    setgdc(GDC_FUNCTION, 0x00);
    setgdc(GDC_ENABLESR, 0x0f);
    setgdc(GDC_SETRESET, color & 0x0f);
}

static void resetregs(void)
{
    setgdc(GDC_SETRESET, 0x00);
    setgdc(GDC_ENABLESR, 0x00);
    setgdc(GDC_FUNCTION, 0x00);
    setgdc(GDC_READMAP, 0x00);
    setgdc(GDC_MODE, 0x00);
    setgdc(GDC_BITMASK, 0xff);
    setseq(SEQ_MAPMASK, 0x0f);
}

/* Write the current set/reset color to the masked bits of a byte */

static __inline__ void solidbits(unsigned long off, unsigned mask)
{
    unsigned long a;

    if (mask == 0) return;
    a = hl_vaddr(off);
    setgdc(GDC_BITMASK, mask);
    if (mask != 0xff) (void)_farpeekb(hl_video.sel, a);   /* Load latches */
    _farpokeb(hl_video.sel, a, 0xff);
}


/** Clipping ***************************************************************/

static bool cliprect(int *left, int *top, int *right, int *bottom)
{
    int l = 0, t = 0, r = _pxmax, b = _pymax;

    if (_isclip) {
        wincoord_t *w = *_CCWp;

        if (w->left > l) l = w->left;
        if (w->top > t) t = w->top;
        if (w->right < r) r = w->right;
        if (w->bottom < b) b = w->bottom;
    }
    *left = l, *top = t, *right = r, *bottom = b;
    return (l <= r && t <= b);
}

static bool cliparea(int *px, int *py, int *width, int *height)
{
    int l, t, r, b;
    int x2 = *px + *width - 1, y2 = *py + *height - 1;

    if (*width <= 0 || *height <= 0) return false;
    if (!cliprect(&l, &t, &r, &b)) return false;
    if (*px < l) *px = l;
    if (*py < t) *py = t;
    if (x2 > r) x2 = r;
    if (y2 > b) y2 = b;
    *width = x2 - *px + 1;
    *height = y2 - *py + 1;
    return (*width > 0 && *height > 0);
}

/* Bit masks of the first and the last byte of the span x0..x1 */

#define LEFTMASK(x0)  (0xff >> ((x0) & 7))
#define RIGHTMASK(x1) ((0xff << (7 - ((x1) & 7))) & 0xff)


/** Fonts ******************************************************************/

static void putfont(int px, int py, const byte *font, int fw, int fh,
                    int forecolor, int backcolor, int xmag, int ymag,
                    bool overlap)
{
    static byte bits[MAXLINEBYTES];
    int l, t, r, b;
    int rowbytes = (fw + 7) / 8;
    int x0, x1, bc0, bc1, nbytes;
    int x, y, row, rep, i;

    if (xmag < 1) xmag = 1;
    if (ymag < 1) ymag = 1;
    if (!cliprect(&l, &t, &r, &b)) return;
    x0 = (px < l) ? l : px;
    x1 = px + fw * xmag - 1;
    if (x1 > r) x1 = r;
    if (x0 > x1) return;
    bc0 = x0 >> 3;
    bc1 = x1 >> 3;
    nbytes = bc1 - bc0 + 1;
    if (nbytes > MAXLINEBYTES) return;

    /*
     * The usual case, text in the character grid: the font covers whole
     * bytes of display memory, so nothing has to be read back and no
     * register has to be set for each byte.
     *
     *   overwrite  The planes are written in up to four groups: those
     *              where only the foreground color has a bit get the font,
     *              those where only the background has one get the
     *              inverted font, the others all ones or all zeros.
     *   overlap    Write mode 3: the font byte is the mask of the bits
     *              that take the foreground color.
     */

    if (xmag == 1 && ymag == 1 && px == x0 && x1 == px + fw - 1 &&
        (px & 7) == 0 && (fw & 7) == 0) {
        int y0 = (py < t) ? t : py;
        int y1 = (py + fh - 1 > b) ? b : py + fh - 1;
        const byte *f0 = font + (y0 - py) * rowbytes;
        const byte *f;

        if (y0 > y1) return;
        setgdc(GDC_FUNCTION, 0x00);
        setgdc(GDC_BITMASK, 0xff);
        if (!overlap) {
            unsigned fg = forecolor & 0x0f, bg = backcolor & 0x0f;
            int pass;

            setgdc(GDC_MODE, 0x00);
            setgdc(GDC_ENABLESR, 0x00);
            for (pass = 0; pass < 4; pass++) {
                unsigned planes = (pass == 0) ? (fg & ~bg)
                                : (pass == 1) ? (~fg & bg)
                                : (pass == 2) ? (fg & bg) : (~fg & ~bg);

                planes &= 0x0f;
                if (planes == 0) continue;
                setseq(SEQ_MAPMASK, planes);
                for (y = y0, f = f0; y <= y1; y++, f += rowbytes) {
                    unsigned long off = VOFF(x0, y);

                    for (i = 0; i < rowbytes; i++)
                        hl_vpokeb(off + i, (pass == 0) ? f[i]
                                         : (pass == 1) ? (byte)~f[i]
                                         : (pass == 2) ? 0xff : 0x00);
                }
            }
        } else {
            setgdc(GDC_ENABLESR, 0x0f);
            setgdc(GDC_SETRESET, forecolor & 0x0f);
            setgdc(GDC_MODE, 0x03);
            for (y = y0, f = f0; y <= y1; y++, f += rowbytes) {
                unsigned long off = VOFF(x0, y);

                for (i = 0; i < rowbytes; i++) {
                    unsigned long a;

                    if (f[i] == 0) continue;
                    a = hl_vaddr(off + i);
                    (void)_farpeekb(hl_video.sel, a);   /* Load latches */
                    _farpokeb(hl_video.sel, a, f[i]);
                }
            }
        }
        resetregs();
        return;
    }

    setgdc(GDC_MODE, 0x00);
    setgdc(GDC_FUNCTION, 0x00);
    setgdc(GDC_ENABLESR, 0x0f);

    y = py;
    for (row = 0; row < fh; row++, font += rowbytes) {
        unsigned long fbits = 0;

        if (y > b) break;
        if (y + ymag - 1 < t) {
            y += ymag;
            continue;
        }
        for (i = 0; i < rowbytes; i++) fbits = (fbits << 8) | font[i];
        fbits <<= (4 - rowbytes) * 8;    /* Left-align: bit 31 = pixel 0 */

        /* The font row, aligned to the bytes of display memory */

        if (xmag == 1 && px == x0 && x1 == px + fw - 1) {
            unsigned long long v = (unsigned long long)fbits << 8;

            v >>= (px & 7);              /* 40 bits: byte bc0 at the top */
            for (i = 0; i < nbytes; i++) bits[i] = (byte)(v >> (32 - i * 8));
        } else {
            memset(bits, 0, nbytes);
            for (x = x0; x <= x1; x++)
                if (fbits & (0x80000000UL >> ((x - px) / xmag)))
                    bits[(x >> 3) - bc0] |= 0x80 >> (x & 7);
        }

        for (rep = 0; rep < ymag; rep++, y++) {
            unsigned long off;

            if (y < t) continue;
            if (y > b) break;
            off = VOFF(x0, y);
            if (!overlap) {
                setgdc(GDC_SETRESET, backcolor & 0x0f);
                for (i = 0; i < nbytes; i++) {
                    unsigned span = 0xff;

                    if (i == 0) span &= LEFTMASK(x0);
                    if (i == nbytes - 1) span &= RIGHTMASK(x1);
                    solidbits(off + i, span & ~bits[i]);
                }
            }
            setgdc(GDC_SETRESET, forecolor & 0x0f);
            for (i = 0; i < nbytes; i++) {
                unsigned span = 0xff;

                if (i == 0) span &= LEFTMASK(x0);
                if (i == nbytes - 1) span &= RIGHTMASK(x1);
                solidbits(off + i, span & bits[i]);
            }
        }
    }
    resetregs();
}


/** Pixels, lines and areas ************************************************/

static void fillarea(int px, int py, int width, int height, int color)
{
    int x1, bc0, bc1, i;

    if (!cliparea(&px, &py, &width, &height)) return;
    x1 = px + width - 1;
    bc0 = px >> 3;
    bc1 = x1 >> 3;

    beginsolid(color);
    for (; height > 0; height--, py++) {
        unsigned long off = (unsigned long)py * _bpsl + bc0;

        if (bc0 == bc1) {
            solidbits(off, LEFTMASK(px) & RIGHTMASK(x1));
            continue;
        }
        solidbits(off, LEFTMASK(px));
        if (bc1 - bc0 > 1) {
            setgdc(GDC_BITMASK, 0xff);
            for (i = 1; i < bc1 - bc0; i++) hl_vpokeb(off + i, 0xff);
        }
        solidbits(off + (bc1 - bc0), RIGHTMASK(x1));
    }
    resetregs();
}

static void putpixel(int px, int py, int color)
{
    int l, t, r, b;

    if (!cliprect(&l, &t, &r, &b)) return;
    if (px < l || px > r || py < t || py > b) return;
    beginsolid(color);
    solidbits(VOFF(px, py), 0x80 >> (px & 7));
    resetregs();
}

static int getpixel(int px, int py)
{
    unsigned long off;
    unsigned mask = 0x80 >> (px & 7);
    int plane, color = 0;

    if (px < 0 || px > _pxmax || py < 0 || py > _pymax) return 0;
    off = VOFF(px, py);
    setgdc(GDC_MODE, 0x00);
    for (plane = 3; plane >= 0; plane--) {
        setgdc(GDC_READMAP, plane);
        color <<= 1;
        if (hl_vpeekb(off) & mask) color |= 1;
    }
    setgdc(GDC_READMAP, 0x00);
    return color;
}


/** Images *****************************************************************/

static void getimage(int px, int py, int width, int height, byte *dest)
{
    int bytewidth, plane, y, i;

    if (width <= 0 || height <= 0) return;
    bytewidth = ((px + width - 1) >> 3) - (px >> 3) + 1;
    dest[0] = px & 7;
    dest[1] = 0;
    dest[2] = (byte)bytewidth;
    dest[3] = (byte)(bytewidth >> 8);
    dest += 4;

    setgdc(GDC_MODE, 0x00);
    for (plane = 3; plane >= 0; plane--) {
        setgdc(GDC_READMAP, plane);
        for (y = py; y < py + height; y++, dest += bytewidth) {
            if (y < 0 || y > _pymax || px < 0 || px + width - 1 > _pxmax) {
                /* Read only what is on the screen */
                int x;

                memset(dest, 0, bytewidth);
                if (y < 0 || y > _pymax) continue;
                for (x = px; x < px + width; x++) {
                    if (x < 0 || x > _pxmax) continue;
                    if (hl_vpeekb(VOFF(x, y)) & (0x80 >> (x & 7)))
                        dest[(x >> 3) - (px >> 3)] |= 0x80 >> (x & 7);
                }
                continue;
            }
            if (!hl_video.banked) {
                hl_vread(VOFF(px, y), dest, bytewidth);
            } else {
                unsigned long off = VOFF(px, y);

                for (i = 0; i < bytewidth; i++) dest[i] = hl_vpeekb(off + i);
            }
        }
    }
    setgdc(GDC_READMAP, 0x00);
}

static void putimage(int px, int py, int width, int height,
                     const byte *source)
{
    static byte bits[MAXLINEBYTES];
    int srcmod, bytewidth;
    int x0 = px, y0 = py, w = width, h = height;
    int x1, bc0, bc1, nbytes, plane, y, i;
    const byte *planes;

    if (width <= 0 || height <= 0) return;
    srcmod = source[0] & 7;
    bytewidth = source[2] | (source[3] << 8);
    planes = source + 4;

    if (!cliparea(&x0, &y0, &w, &h)) return;
    x1 = x0 + w - 1;
    bc0 = x0 >> 3;
    bc1 = x1 >> 3;
    nbytes = bc1 - bc0 + 1;
    if (nbytes > MAXLINEBYTES) return;

    setgdc(GDC_MODE, 0x00);
    setgdc(GDC_FUNCTION, 0x00);
    setgdc(GDC_ENABLESR, 0x00);

    for (plane = 3; plane >= 0; plane--, planes += (long)bytewidth * height) {
        setseq(SEQ_MAPMASK, 1 << plane);
        for (y = y0; y < y0 + h; y++) {
            const byte *row = planes + (long)(y - py) * bytewidth;
            const byte *p;
            unsigned long off = (unsigned long)y * _bpsl + bc0;

            if ((px & 7) == srcmod) {
                /* Same bit alignment: the bytes can be used as they are */
                p = row + (bc0 - (px >> 3));
            } else {
                /* Shift the row to the alignment of the destination */
                int sbit = srcmod + (x0 - px);
                int x;

                memset(bits, 0, nbytes);
                for (x = x0; x <= x1; x++, sbit++)
                    if (row[sbit >> 3] & (0x80 >> (sbit & 7)))
                        bits[(x >> 3) - bc0] |= 0x80 >> (x & 7);
                p = bits;
            }
            for (i = 0; i < nbytes; i++) {
                unsigned span = 0xff;
                unsigned long a;

                if (i == 0) span &= LEFTMASK(x0);
                if (i == nbytes - 1) span &= RIGHTMASK(x1);
                a = hl_vaddr(off + i);
                if (span != 0xff) {
                    setgdc(GDC_BITMASK, span);
                    (void)_farpeekb(hl_video.sel, a);
                    _farpokeb(hl_video.sel, a, p[i]);
                    setgdc(GDC_BITMASK, 0xff);
                } else _farpokeb(hl_video.sel, a, p[i]);
            }
        }
    }
    resetregs();
}


/** Sprites ****************************************************************/

static void putsprite(int px, int py, int width, int height,
                      const byte *shape, const byte *bitmask)
{
    int l, t, r, b;
    int x, y;
    unsigned long idx = 0;      /* Index of the pixel in both streams */

    if (width <= 0 || height <= 0) return;
    if (!cliprect(&l, &t, &r, &b)) return;

    setgdc(GDC_FUNCTION, 0x00);
    setgdc(GDC_MODE, 0x02);     /* Write mode 2: the byte is the color */
    for (y = py; y < py + height; y++) {
        if (y < t || y > b) {
            idx += width;
            continue;
        }
        for (x = px; x < px + width; x++, idx++) {
            unsigned color;
            unsigned long a;

            if (x < l || x > r) continue;
            if (!(bitmask[idx >> 3] & (0x80 >> (idx & 7)))) continue;
            color = shape[idx >> 1];
            color = (idx & 1) ? (color & 0x0f) : (color >> 4);
            a = hl_vaddr(VOFF(x, y));
            setgdc(GDC_BITMASK, 0x80 >> (x & 7));
            (void)_farpeekb(hl_video.sel, a);
            _farpokeb(hl_video.sel, a, color);
        }
    }
    resetregs();
}


/** Scrolling **************************************************************/

/*
 * Copy n bytes of display memory inside the selector sel with REP MOVSB.
 * In write mode 1 every byte read loads the latches of all four planes
 * and the write stores them, so this copies all planes at once.  (MOVSD
 * would not do: the latches hold only one byte per plane.)
 */

static __inline__ void vmovsb(int sel, unsigned long src, unsigned long dst,
                              unsigned long n)
{
    __asm__ __volatile__(
        "pushl %%ds\n\t"
        "pushl %%es\n\t"
        "movw %w3, %%ds\n\t"
        "movw %w3, %%es\n\t"
        "cld\n\t"
        "rep\n\t"
        "movsb\n\t"
        "popl %%es\n\t"
        "popl %%ds"
        : "+S" (src), "+D" (dst), "+c" (n)
        : "r" (sel)
        : "memory", "cc");
}

/* True if the bytes off..off+n-1 lie in one 64K bank (always true */
/* without banks)                                                   */

static __inline__ bool onebank(unsigned long off, unsigned long n)
{
    return !hl_video.banked || (off >> 16) == ((off + n - 1) >> 16);
}

/*
 * Copy the pixels x0..x1 of count rows: row srcy + k to row desty + k,
 * k going up (dir > 0) or down (dir < 0).  The whole bytes of all rows go
 * first, all planes at once through the latches; then the partial bytes
 * at the two edges, plane by plane through the bit mask.  The two sets of
 * columns do not overlap, so the order between them does not matter, and
 * the VGA registers are set only a few times for the whole area.
 */

static void copyrows(int desty, int srcy, int count, int dir, int x0, int x1)
{
    int bc0 = x0 >> 3, bc1 = x1 >> 3;
    unsigned lmask = LEFTMASK(x0), rmask = RIGHTMASK(x1);
    int first = bc0, last = bc1;
    int plane, i, k, pass;

    if (bc0 == bc1) lmask &= rmask, rmask = 0xff;
    if (lmask != 0xff) first++;
    if (rmask != 0xff) last--;

    /* Whole bytes (write mode 1) */

    if (first <= last) {
        unsigned long n = last - first + 1;

        setgdc(GDC_MODE, 0x01);
        for (k = 0; k < count; k++) {
            int r = (dir > 0) ? k : count - 1 - k;
            unsigned long src = (unsigned long)(srcy + r) * _bpsl + first;
            unsigned long dst = (unsigned long)(desty + r) * _bpsl + first;

            if (!hl_video.banked) {
                vmovsb(hl_video.sel, hl_video.base + src,
                       hl_video.base + dst, n);
            } else if (onebank(src, n) && onebank(dst, n) &&
                       (src >> 16) == (dst >> 16)) {
                unsigned long a = hl_vaddr(src);

                vmovsb(hl_video.sel, a, a + (dst - src), n);
            } else {
                for (i = 0; i < (int)n; i++) {
                    (void)hl_vpeekb(src + i);
                    hl_vpokeb(dst + i, 0);
                }
            }
        }
        setgdc(GDC_MODE, 0x00);
    }

    /* Partial bytes at the edges (write mode 0, one plane at a time) */

    setgdc(GDC_ENABLESR, 0x00);
    for (pass = 0; pass < 2; pass++) {
        unsigned mask = (pass == 0) ? lmask : rmask;
        int bc = (pass == 0) ? bc0 : bc1;

        if (mask == 0xff) continue;
        setgdc(GDC_BITMASK, mask);
        for (plane = 0; plane < 4; plane++) {
            setgdc(GDC_READMAP, plane);
            setseq(SEQ_MAPMASK, 1 << plane);
            if (!hl_video.banked) _farsetsel(hl_video.sel);
            for (k = 0; k < count; k++) {
                int r = (dir > 0) ? k : count - 1 - k;
                unsigned long src = (unsigned long)(srcy + r) * _bpsl + bc;
                unsigned long dst = (unsigned long)(desty + r) * _bpsl + bc;
                unsigned v;

                if (!hl_video.banked) {
                    src += hl_video.base;
                    dst += hl_video.base;
                    v = _farnspeekb(src);
                    (void)_farnspeekb(dst);     /* Load the latches */
                    _farnspokeb(dst, v);
                } else {
                    v = hl_vpeekb(src);
                    (void)hl_vpeekb(dst);
                    hl_vpokeb(dst, v);
                }
            }
        }
    }
    setgdc(GDC_BITMASK, 0xff);
    setseq(SEQ_MAPMASK, 0x0f);
}

static void scroll(int px, int py, int width, int height, int line)
{
    if (!cliparea(&px, &py, &width, &height)) return;
    if (line <= 0 || height <= line) return;
    copyrows(py, py + line, height - line, +1, px, px + width - 1);
    resetregs();
}

static void backscroll(int px, int py, int width, int height, int line)
{
    if (!cliparea(&px, &py, &width, &height)) return;
    if (line <= 0 || height <= line) return;
    copyrows(py + line, py, height - line, -1, px, px + width - 1);
    resetregs();
}


/** Devices ****************************************************************/

#define PLANAR_DEVICE(P)                                                      \
void P##_hbackscroll(int px, int py, int width, int height, int line)         \
{                                                                             \
    _hldevbusy++;                                                             \
    backscroll(px, py, width, height, line);                                  \
    hl_devleave();                                                            \
}                                                                             \
void P##_hclrscr(int px, int py, int width, int height, int color)            \
{                                                                             \
    _hldevbusy++;                                                             \
    fillarea(px, py, width, height, color);                                   \
    hl_devleave();                                                            \
}                                                                             \
void P##_hgetimage(int px, int py, int width, int height, void *destin)       \
{                                                                             \
    _hldevbusy++;                                                             \
    getimage(px, py, width, height, (byte *)destin);                          \
    hl_devleave();                                                            \
}                                                                             \
int P##_hgetpixel(int px, int py)                                             \
{                                                                             \
    _hldevbusy++;                                                             \
    {                                                                         \
        int r_ = getpixel(px, py);                                            \
        hl_devleave();                                                        \
        return r_;                                                            \
    }                                                                         \
}                                                                             \
void P##_hhline(int px, int py, int length, int color)                        \
{                                                                             \
    _hldevbusy++;                                                             \
    fillarea(px, py, length, 1, color);                                       \
    hl_devleave();                                                            \
}                                                                             \
void P##_hloadregs(void)                                                      \
{                                                                             \
    _hldevbusy++;                                                             \
    resetregs();                                                              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont8x16(int px, int py, void *font, int forecolor,              \
                      int backcolor)                                          \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 8, 16, forecolor, backcolor, 1, 1, false);  \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont16x16(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 16, 16, forecolor, backcolor, 1, 1, false); \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont12x24(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 12, 24, forecolor, backcolor, 1, 1, false); \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont24x24(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 24, 24, forecolor, backcolor, 1, 1, false); \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont8nx16m(int px, int py, void *font, int forecolor,            \
                        int backcolor, int xmag, int ymag)                    \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 8, 16, forecolor, backcolor, xmag, ymag,    \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont16nx16m(int px, int py, void *font, int forecolor,           \
                         int backcolor, int xmag, int ymag)                   \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 16, 16, forecolor, backcolor, xmag, ymag,   \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputimage(int px, int py, int width, int height, void *source)       \
{                                                                             \
    _hldevbusy++;                                                             \
    putimage(px, py, width, height, (byte *)source);                          \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont8x16(int px, int py, void *font, int color)                \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 8, 16, color, 0, 1, 1, true);               \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont16x16(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 16, 16, color, 0, 1, 1, true);              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont12x24(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 12, 24, color, 0, 1, 1, true);              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont24x24(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(px, py, (byte *)font, 24, 24, color, 0, 1, 1, true);              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont8nx16m(int px, int py, void *font, int color,              \
                          int _color, int xmag, int ymag)                     \
{                                                                             \
    _hldevbusy++;                                                             \
    (void)_color;                                                             \
    putfont(px, py, (byte *)font, 8, 16, color, 0, xmag, ymag, true);         \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont16nx16m(int px, int py, void *font, int color,             \
                           int _color, int xmag, int ymag)                    \
{                                                                             \
    _hldevbusy++;                                                             \
    (void)_color;                                                             \
    putfont(px, py, (byte *)font, 16, 16, color, 0, xmag, ymag, true);        \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputpixel(int px, int py, int color)                                 \
{                                                                             \
    _hldevbusy++;                                                             \
    putpixel(px, py, color);                                                  \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputsprite(int px, int py, int width, int height, void *shape,       \
                    void *bitmask)                                            \
{                                                                             \
    _hldevbusy++;                                                             \
    putsprite(px, py, width, height, (byte *)shape, (byte *)bitmask);         \
    hl_devleave();                                                            \
}                                                                             \
void P##_hsaveregs(void)                                                      \
{                                                                             \
    _hldevbusy++;                                                             \
    hl_devleave();                                                            \
}                                                                             \
void P##_hscroll(int px, int py, int width, int height, int line)             \
{                                                                             \
    _hldevbusy++;                                                             \
    scroll(px, py, width, height, line);                                      \
    hl_devleave();                                                            \
}                                                                             \
void P##_hvline(int px, int py, int length, int color)                        \
{                                                                             \
    _hldevbusy++;                                                             \
    fillarea(px, py, 1, length, color);                                       \
    hl_devleave();                                                            \
}

PLANAR_DEVICE(EGA)
PLANAR_DEVICE(E1K)

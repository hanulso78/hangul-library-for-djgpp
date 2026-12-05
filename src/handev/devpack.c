/*
 *      File DEVPACK.C
 *      Device drivers for the packed pixel modes
 *
 *        V32   256 colors, 320x200 (BIOS mode 13h)
 *        VGA   256 colors, Super VGA
 *        HIC   32K/64K colors (2 bytes per pixel)
 *        TRC   16M colors (3 bytes per pixel)
 *        XTR   16M colors (4 bytes per pixel)
 *
 *      Rewritten in C for the DJGPP port.  The originals were one assembly
 *      module per device and function (HANDEV\V32, VGA, HIC, TRC); here a
 *      single implementation is parameterised by the pixel size.  Data
 *      formats seen by the caller are unchanged:
 *
 *        fonts    one bit per pixel, rows padded to bytes, MSB first
 *        images   raw rows of pixels, no padding
 *        sprites  shape = stream of pixels, mask = stream of bits (MSB
 *                 first), both without any row padding
 *
 *      In the 16M color modes an image or sprite pixel is 3 bytes (blue,
 *      green, red) whatever the size of a pixel in display memory.
 *
 *      Unlike the originals every function also clips to the screen, so a
 *      stray coordinate cannot write outside the frame buffer.
 */


#include "hanclip.h"
#include "hancoord.h"
#include "handev.h"
#include "hlvideo.h"
#include "_hanout.h"


/** Types and tables *******************************************************/

enum {PK_INDEX, PK_HICOLOR, PK_TRUECOLOR};

typedef struct {
    int kind;   /* How a color number becomes a pixel       */
    int vbpp;   /* Bytes per pixel in display memory        */
    int ibpp;   /* Bytes per pixel in images and sprites    */
} packdev_t;

static const packdev_t dev_v32 = {PK_INDEX, 1, 1};
static const packdev_t dev_vga = {PK_INDEX, 1, 1};
static const packdev_t dev_hic = {PK_HICOLOR, 2, 2};
static packdev_t dev_trc = {PK_TRUECOLOR, 3, 3};
static packdev_t dev_xtr = {PK_TRUECOLOR, 4, 3};

/*
 * Many VESA BIOSes offer the 16M color modes in only one of the two pixel
 * sizes.  The mode setting function then takes the other one and tells the
 * drivers here, so that TRC and XTR both work with what the card has.
 */

void hl_settruecolorbytes(int bytes)
{
    if (bytes == 3 || bytes == 4) dev_trc.vbpp = dev_xtr.vbpp = bytes;
}

#define MAXLINEPIXELS 2048

static byte linebuf[MAXLINEPIXELS * 4];
static byte runbuf[MAXLINEPIXELS * 4];

extern long _truecolors[];
extern long _forecolor24, _backcolor24, _getcolor24;


/** Colors *****************************************************************/

/*
 * A color number of the 16M color modes is a 16-bit code:
 *   0x0000 - 0x7fff  a 15-bit Hi-Color value, expanded to 24 bits
 *   0xfff0 - 0xffff  ~code is an index to the _truecolors table
 *   other negative   even: _forecolor24, odd: _backcolor24
 */

static unsigned long truecolor(int color)
{
    unsigned c = (unsigned)color & 0xffffU;
    unsigned r, g, b;

    if (c & 0x8000U) {
        if (c >= 0xfff0U) return (unsigned long)_truecolors[~c & 0x000fU];
        return (unsigned long)((c & 1) ? _backcolor24 : _forecolor24);
    }
    r = (c >> 10) & 0x1f;
    g = (c >> 5) & 0x1f;
    b = c & 0x1f;
    r = (r << 3) | ((r >> 1) & 7);
    g = (g << 3) | ((g >> 1) & 7);
    b = (b << 3) | ((b >> 1) & 7);
    return ((unsigned long)r << 16) | (g << 8) | b;
}

/* Store the display memory form of a color, return the pixel size */

static void encode(const packdev_t *d, int color, byte *pix)
{
    unsigned long c;

    switch (d->kind) {
    case PK_INDEX:
        pix[0] = (byte)color;
        break;
    case PK_HICOLOR:
        pix[0] = (byte)color;
        pix[1] = (byte)(color >> 8);
        break;
    default:
        c = truecolor(color);
        pix[0] = (byte)c;
        pix[1] = (byte)(c >> 8);
        pix[2] = (byte)(c >> 16);
        pix[3] = 0;
        break;
    }
}

static void fillpixels(const packdev_t *d, byte *buf, const byte *pix, int n)
{
    int i;

    switch (d->vbpp) {
    case 1:
        memset(buf, pix[0], n);
        break;
    case 2:
        for (i = 0; i < n; i++, buf += 2) buf[0] = pix[0], buf[1] = pix[1];
        break;
    case 3:
        for (i = 0; i < n; i++, buf += 3)
            buf[0] = pix[0], buf[1] = pix[1], buf[2] = pix[2];
        break;
    default:
        for (i = 0; i < n; i++, buf += 4)
            buf[0] = pix[0], buf[1] = pix[1], buf[2] = pix[2], buf[3] = 0;
        break;
    }
}

#define VOFF(d, x, y) ((unsigned long)(y) * _bpsl + (unsigned long)(x) * (d)->vbpp)


/** Clipping ***************************************************************/

/* The clipping rectangle: the screen, narrowed by the clipping window */
/* if clipping is on.  Returns false if nothing is visible.            */

static bool cliprect(int *left, int *top, int *right, int *bottom)
{
    int l = 0, t = 0, r = _pxmax, b = _pymax;

    if (r >= MAXLINEPIXELS) r = MAXLINEPIXELS - 1;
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

/* Clip the area (px, py, width, height) like the original _cliparea */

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


/** Fonts ******************************************************************/

/*
 * The usual case first: no magnification, a font 4 to 24 pixels wide
 * (a multiple of 4) lying whole inside the clipping rectangle sideways.
 * A row of the font is expanded four pixels at a time from a table of the
 * 16 patterns of a nibble, built again only when the colors change, and
 * written to display memory with 32-bit stores.
 */

static struct {
    const packdev_t *dev;
    byte fore[4], back[4];
    unsigned long pat[16][4];   /* 4 pixels: vbpp longs */
} ftab;

static void maketable(const packdev_t *d, const byte *fpix, const byte *bpix)
{
    byte tmp[16];
    int nib, i, k;

    if (ftab.dev == d && memcmp(ftab.fore, fpix, 4) == 0 &&
        memcmp(ftab.back, bpix, 4) == 0)
        return;
    for (nib = 0; nib < 16; nib++) {
        byte *q = tmp;

        for (i = 0; i < 4; i++) {
            const byte *pix = (nib & (8 >> i)) ? fpix : bpix;

            for (k = 0; k < d->vbpp; k++) *q++ = pix[k];
        }
        memcpy(ftab.pat[nib], tmp, 4 * d->vbpp);
    }
    ftab.dev = d;
    memcpy(ftab.fore, fpix, 4);
    memcpy(ftab.back, bpix, 4);
}

/* Write one pixel of the color fl (vbpp bytes, little endian) at addr */
/* of the selector set with _farsetsel                                 */

static __inline__ void pokepixel(int vbpp, unsigned long addr,
                                 unsigned long fl)
{
    switch (vbpp) {
    case 1:
        _farnspokeb(addr, (byte)fl);
        break;
    case 2:
        _farnspokew(addr, (unsigned short)fl);
        break;
    case 3:
        _farnspokew(addr, (unsigned short)fl);
        _farnspokeb(addr + 2, (byte)(fl >> 16));
        break;
    default:
        _farnspokel(addr, fl);
        break;
    }
}

static void fastfont(const packdev_t *d, int px, int py, const byte *font,
                     int fw, int fh, int t, int b, const byte *fpix,
                     const byte *bpix, bool overlap)
{
    int rowbytes = (fw + 7) / 8, nibbles = fw / 4, vbpp = d->vbpp;
    int nlongs = nibbles * vbpp, rowlen = nlongs * 4;
    unsigned long row[24], fl;
    int y, i, k;

    maketable(d, fpix, bpix);
    fl = fpix[0] | (fpix[1] << 8) | ((unsigned long)fpix[2] << 16) |
         ((unsigned long)fpix[3] << 24);

    if (py < t) {
        font += (t - py) * rowbytes;
        fh -= t - py;
        py = t;
    }
    if (py + fh - 1 > b) fh = b - py + 1;

    for (y = py; y < py + fh; y++, font += rowbytes) {
        unsigned long off = VOFF(d, px, y), addr;
        bool split = hl_video.banked && (off & 0xffffUL) + rowlen > 0x10000UL;

        if (!overlap) {
            unsigned long *q = row;

            for (k = 0; k < nibbles; k++) {
                int nib = (k & 1) ? (font[k >> 1] & 15) : (font[k >> 1] >> 4);
                const unsigned long *p = ftab.pat[nib];

                switch (vbpp) {
                case 4: *q++ = *p++;
                case 3: *q++ = *p++;
                case 2: *q++ = *p++;
                default: *q++ = *p;
                }
            }
            if (split) {
                hl_vwrite(off, row, rowlen);
                continue;
            }
            addr = hl_vaddr(off);
            _farsetsel(hl_video.sel);
            for (i = 0; i < nlongs; i++, addr += 4) _farnspokel(addr, row[i]);
            continue;
        }

        /* Transparent: only the pixels of set bits are written */

        if (split) {
            for (k = 0; k < fw; k++)
                if (font[k >> 3] & (0x80 >> (k & 7)))
                    hl_vwrite(off + k * vbpp, fpix, vbpp);
            continue;
        }
        addr = hl_vaddr(off);
        _farsetsel(hl_video.sel);
        for (k = 0; k < nibbles; k++, addr += 4 * vbpp) {
            int nib = (k & 1) ? (font[k >> 1] & 15) : (font[k >> 1] >> 4);

            if (nib == 0) continue;
            if (nib == 15) {
                const unsigned long *p = ftab.pat[15];

                for (i = 0; i < vbpp; i++) _farnspokel(addr + i * 4, p[i]);
                continue;
            }
            for (i = 0; i < 4; i++)
                if (nib & (8 >> i)) pokepixel(vbpp, addr + i * vbpp, fl);
        }
    }
}

/*
 * Put a one-bit-per-pixel font image.
 *   fw, fh       size of the font in pixels
 *   xmag, ymag   magnification
 *   overlap      true: draw only the foreground pixels
 */

static void putfont(const packdev_t *d, int px, int py, const byte *font,
                    int fw, int fh, int forecolor, int backcolor,
                    int xmag, int ymag, bool overlap)
{
    int l, t, r, b;
    int rowbytes = (fw + 7) / 8;
    int x0, x1, x, y, row, rep, n;
    byte fpix[4], bpix[4];

    if (xmag < 1) xmag = 1;
    if (ymag < 1) ymag = 1;
    if (!cliprect(&l, &t, &r, &b)) return;

    if (xmag == 1 && ymag == 1 && (fw & 3) == 0 && fw <= 24 &&
        px >= l && px + fw - 1 <= r) {
        memset(fpix, 0, 4);
        memset(bpix, 0, 4);
        encode(d, forecolor, fpix);
        if (overlap) memcpy(bpix, fpix, 4);
        else encode(d, backcolor, bpix);
        fastfont(d, px, py, font, fw, fh, t, b, fpix, bpix, overlap);
        return;
    }

    x0 = (px < l) ? l : px;
    x1 = px + fw * xmag - 1;
    if (x1 > r) x1 = r;
    if (x0 > x1) return;
    n = x1 - x0 + 1;

    encode(d, forecolor, fpix);
    if (overlap) fillpixels(d, runbuf, fpix, n);
    else encode(d, backcolor, bpix);

    y = py;
    for (row = 0; row < fh; row++, font += rowbytes) {
        unsigned long bits = 0;
        int i;

        if (y > b) break;
        if (y + ymag - 1 < t) {
            y += ymag;
            continue;
        }
        for (i = 0; i < rowbytes; i++) bits = (bits << 8) | font[i];
        bits <<= (4 - rowbytes) * 8;    /* Left-align: bit 31 = pixel 0 */

        if (!overlap) {
            byte *p = linebuf;

            for (x = x0; x <= x1; x++) {
                const byte *pix =
                    (bits & (0x80000000UL >> ((x - px) / xmag))) ? fpix
                                                                 : bpix;
                for (i = 0; i < d->vbpp; i++) *p++ = pix[i];
            }
        }
        for (rep = 0; rep < ymag; rep++, y++) {
            if (y < t) continue;
            if (y > b) break;
            if (!overlap) {
                hl_vwrite(VOFF(d, x0, y), linebuf, n * d->vbpp);
            } else {
                int start = -1;

                for (x = x0; x <= x1 + 1; x++) {
                    bool on = (x <= x1) &&
                        (bits & (0x80000000UL >> ((x - px) / xmag)));

                    if (on) {
                        if (start < 0) start = x;
                    } else if (start >= 0) {
                        hl_vwrite(VOFF(d, start, y), runbuf,
                                  (x - start) * d->vbpp);
                        start = -1;
                    }
                }
            }
        }
    }
}


/** Pixels and lines *******************************************************/

static void putpixel(const packdev_t *d, int px, int py, int color)
{
    int l, t, r, b;
    byte pix[4];

    if (!cliprect(&l, &t, &r, &b)) return;
    if (px < l || px > r || py < t || py > b) return;
    encode(d, color, pix);
    hl_vwrite(VOFF(d, px, py), pix, d->vbpp);
}

static int getpixel(const packdev_t *d, int px, int py)
{
    byte pix[4];

    if (px < 0 || px > _pxmax || py < 0 || py > _pymax) return 0;
    hl_vread(VOFF(d, px, py), pix, d->vbpp);
    switch (d->kind) {
    case PK_INDEX:
        return pix[0];
    case PK_HICOLOR:
        return pix[0] | (pix[1] << 8);
    default:
        _getcolor24 = pix[0] | (pix[1] << 8) | ((long)pix[2] << 16);
        return ((pix[2] >> 3) << 10) | ((pix[1] >> 3) << 5) | (pix[0] >> 3);
    }
}

static void fillrect(const packdev_t *d, int px, int py, int width,
                     int height, int color)
{
    byte pix[4];

    if (!cliparea(&px, &py, &width, &height)) return;
    encode(d, color, pix);
    fillpixels(d, linebuf, pix, width);
    for (; height > 0; height--, py++)
        hl_vwrite(VOFF(d, px, py), linebuf, width * d->vbpp);
}


/** Images and sprites *****************************************************/

static void getimage(const packdev_t *d, int px, int py, int width,
                     int height, byte *dest)
{
    int x0, x1, n, i;

    if (width <= 0 || height <= 0) return;
    x0 = (px < 0) ? 0 : px;
    x1 = px + width - 1;
    if (x1 > _pxmax) x1 = _pxmax;
    if (x1 >= x0 + MAXLINEPIXELS) x1 = x0 + MAXLINEPIXELS - 1;
    n = x1 - x0 + 1;

    for (; height > 0; height--, py++, dest += width * d->ibpp) {
        if (n <= 0 || py < 0 || py > _pymax) {
            memset(dest, 0, width * d->ibpp);
            continue;
        }
        if (n < width) memset(dest, 0, width * d->ibpp);
        if (d->vbpp == d->ibpp) {
            hl_vread(VOFF(d, x0, py), dest + (x0 - px) * d->ibpp,
                     n * d->vbpp);
        } else {
            byte *q = dest + (x0 - px) * d->ibpp;
            const byte *p = linebuf;

            hl_vread(VOFF(d, x0, py), linebuf, n * d->vbpp);
            for (i = 0; i < n; i++, p += d->vbpp, q += d->ibpp)
                q[0] = p[0], q[1] = p[1], q[2] = p[2];
        }
    }
}

/* Convert n image pixels to display memory form; returns the data to write */

static const byte *imagepixels(const packdev_t *d, const byte *src, int n)
{
    byte *q = linebuf;
    int i;

    if (d->vbpp == d->ibpp) return src;
    for (i = 0; i < n; i++, src += d->ibpp, q += d->vbpp)
        q[0] = src[0], q[1] = src[1], q[2] = src[2], q[3] = 0;
    return linebuf;
}

static void putimage(const packdev_t *d, int px, int py, int width,
                     int height, const byte *source)
{
    int x0 = px, y0 = py, w = width, h = height;
    int y;

    if (!cliparea(&x0, &y0, &w, &h)) return;
    source += (unsigned long)(y0 - py) * width * d->ibpp +
              (x0 - px) * d->ibpp;
    for (y = y0; y < y0 + h; y++, source += width * d->ibpp)
        hl_vwrite(VOFF(d, x0, y), imagepixels(d, source, w), w * d->vbpp);
}

static void putsprite(const packdev_t *d, int px, int py, int width,
                      int height, const byte *shape, const byte *bitmask)
{
    int l, t, r, b;
    int x, y, i;
    unsigned long idx = 0;      /* Index of the pixel in both streams */

    if (width <= 0 || height <= 0) return;
    if (!cliprect(&l, &t, &r, &b)) return;

    for (y = py; y < py + height; y++) {
        int start = -1, len = 0;

        if (y < t || y > b) {
            idx += width;
            continue;
        }
        for (x = px; x <= px + width; x++, idx++) {
            bool on = false;

            if (x < px + width) {
                on = (x >= l && x <= r) &&
                     (bitmask[idx >> 3] & (0x80 >> (idx & 7)));
            } else idx--;       /* The extra pass only flushes the run */

            if (on) {
                const byte *p = shape + idx * d->ibpp;
                byte *q = runbuf + len * d->vbpp;

                if (start < 0) start = x;
                for (i = 0; i < d->ibpp; i++) q[i] = p[i];
                if (d->vbpp > d->ibpp) q[3] = 0;
                len++;
            } else if (start >= 0) {
                hl_vwrite(VOFF(d, start, y), runbuf, len * d->vbpp);
                start = -1;
                len = 0;
            }
        }
    }
}


/** Scrolling **************************************************************/

/* Move the area up by line pixels; the uncovered rows keep their contents */

static void scroll(const packdev_t *d, int px, int py, int width, int height,
                   int line)
{
    int i;

    if (!cliparea(&px, &py, &width, &height)) return;
    if (line <= 0 || height <= line) return;
    for (i = 0; i < height - line; i++) {
        hl_vread(VOFF(d, px, py + line + i), linebuf, width * d->vbpp);
        hl_vwrite(VOFF(d, px, py + i), linebuf, width * d->vbpp);
    }
}

/* Move the area down by line pixels */

static void backscroll(const packdev_t *d, int px, int py, int width,
                       int height, int line)
{
    int i;

    if (!cliparea(&px, &py, &width, &height)) return;
    if (line <= 0 || height <= line) return;
    for (i = height - line - 1; i >= 0; i--) {
        hl_vread(VOFF(d, px, py + i), linebuf, width * d->vbpp);
        hl_vwrite(VOFF(d, px, py + line + i), linebuf, width * d->vbpp);
    }
}


/** Register save and restore **********************************************/

/* The only state of these drivers is the current bank */

static int savedbank = -1;

static void saveregs(void)
{
    savedbank = hl_video.curbank;
}

static void loadregs(void)
{
    if (hl_video.banked && savedbank >= 0 && savedbank != hl_video.curbank)
        hl_setbank(savedbank);
}


/** Devices ****************************************************************/

#define PACKED_DEVICE(P, D)                                                   \
void P##_hbackscroll(int px, int py, int width, int height, int line)         \
{                                                                             \
    _hldevbusy++;                                                             \
    backscroll(&D, px, py, width, height, line);                              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hclrscr(int px, int py, int width, int height, int color)            \
{                                                                             \
    _hldevbusy++;                                                             \
    fillrect(&D, px, py, width, height, color);                               \
    hl_devleave();                                                            \
}                                                                             \
void P##_hgetimage(int px, int py, int width, int height, void *destin)       \
{                                                                             \
    _hldevbusy++;                                                             \
    getimage(&D, px, py, width, height, (byte *)destin);                      \
    hl_devleave();                                                            \
}                                                                             \
int P##_hgetpixel(int px, int py)                                             \
{                                                                             \
    _hldevbusy++;                                                             \
    {                                                                         \
        int r_ = getpixel(&D, px, py);                                        \
        hl_devleave();                                                        \
        return r_;                                                            \
    }                                                                         \
}                                                                             \
void P##_hhline(int px, int py, int length, int color)                        \
{                                                                             \
    _hldevbusy++;                                                             \
    fillrect(&D, px, py, length, 1, color);                                   \
    hl_devleave();                                                            \
}                                                                             \
void P##_hloadregs(void)                                                      \
{                                                                             \
    _hldevbusy++;                                                             \
    loadregs();                                                               \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont8x16(int px, int py, void *font, int forecolor,              \
                      int backcolor)                                          \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 8, 16, forecolor, backcolor, 1, 1,      \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont16x16(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 16, 16, forecolor, backcolor, 1, 1,     \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont12x24(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 12, 24, forecolor, backcolor, 1, 1,     \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont24x24(int px, int py, void *font, int forecolor,             \
                       int backcolor)                                         \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 24, 24, forecolor, backcolor, 1, 1,     \
            false);                                                           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont8nx16m(int px, int py, void *font, int forecolor,            \
                        int backcolor, int xmag, int ymag)                    \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 8, 16, forecolor, backcolor, xmag,      \
            ymag, false);                                                     \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputfont16nx16m(int px, int py, void *font, int forecolor,           \
                         int backcolor, int xmag, int ymag)                   \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 16, 16, forecolor, backcolor, xmag,     \
            ymag, false);                                                     \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputimage(int px, int py, int width, int height, void *source)       \
{                                                                             \
    _hldevbusy++;                                                             \
    putimage(&D, px, py, width, height, (byte *)source);                      \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont8x16(int px, int py, void *font, int color)                \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 8, 16, color, 0, 1, 1, true);           \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont16x16(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 16, 16, color, 0, 1, 1, true);          \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont12x24(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 12, 24, color, 0, 1, 1, true);          \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont24x24(int px, int py, void *font, int color)               \
{                                                                             \
    _hldevbusy++;                                                             \
    putfont(&D, px, py, (byte *)font, 24, 24, color, 0, 1, 1, true);          \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont8nx16m(int px, int py, void *font, int color,              \
                          int _color, int xmag, int ymag)                     \
{                                                                             \
    _hldevbusy++;                                                             \
    (void)_color;                                                             \
    putfont(&D, px, py, (byte *)font, 8, 16, color, 0, xmag, ymag, true);     \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputORfont16nx16m(int px, int py, void *font, int color,             \
                           int _color, int xmag, int ymag)                    \
{                                                                             \
    _hldevbusy++;                                                             \
    (void)_color;                                                             \
    putfont(&D, px, py, (byte *)font, 16, 16, color, 0, xmag, ymag, true);    \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputpixel(int px, int py, int color)                                 \
{                                                                             \
    _hldevbusy++;                                                             \
    putpixel(&D, px, py, color);                                              \
    hl_devleave();                                                            \
}                                                                             \
void P##_hputsprite(int px, int py, int width, int height, void *shape,       \
                    void *bitmask)                                            \
{                                                                             \
    _hldevbusy++;                                                             \
    putsprite(&D, px, py, width, height, (byte *)shape, (byte *)bitmask);     \
    hl_devleave();                                                            \
}                                                                             \
void P##_hsaveregs(void)                                                      \
{                                                                             \
    _hldevbusy++;                                                             \
    saveregs();                                                               \
    hl_devleave();                                                            \
}                                                                             \
void P##_hscroll(int px, int py, int width, int height, int line)             \
{                                                                             \
    _hldevbusy++;                                                             \
    scroll(&D, px, py, width, height, line);                                  \
    hl_devleave();                                                            \
}                                                                             \
void P##_hvline(int px, int py, int length, int color)                        \
{                                                                             \
    _hldevbusy++;                                                             \
    fillrect(&D, px, py, 1, length, color);                                   \
    hl_devleave();                                                            \
}

PACKED_DEVICE(V32, dev_v32)
PACKED_DEVICE(VGA, dev_vga)
PACKED_DEVICE(HIC, dev_hic)
PACKED_DEVICE(TRC, dev_trc)
PACKED_DEVICE(XTR, dev_xtr)

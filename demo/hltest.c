/* File HLTEST.C: Self test of the DJGPP port of the Hanla Pro library
 *
 * Draws the same test screen in every graphics mode it is asked for and,
 * with the option -d, saves each screen as a BMP file (HLTnn.BMP, where nn
 * is the Hangul mode number) by reading the pixels back from the display.
 * The results are also written to HLTEST.LOG.
 *
 *   hltest            all modes, wait for a key after each screen
 *   hltest -d         all modes, save the screens, do not wait
 *   hltest 3 11 21    only the modes 3, 11 and 21
 */

#include <stdio.h>
#include <stdlib.h>
#include "hanlib.h"
#include "hanin.h"

typedef struct {
    int hanmode;
    initmode_t initmode;
    linkerptr_t *linktable;
    char *name;
} testmode_t;

static testmode_t modes[] = {
    { HANVGA640X400,    initfixreshan,   FIXRESMODE_HANVGA640X400_ALL,
      "640x400x16 (fixed resolution)" },
    { HANEGA,           initstdhan,      STDMODE_HANEGA_ALL,
      "640x350x16" },
    { HANVGA,           initstdhan,      STDMODE_HANVGA_ALL,
      "640x480x16" },
    { HANVGA320HI,      initstdhan,      STDMODE_HANVGA320HI_ALL,
      "320x200x256" },
    { HANSVGA640X400HI, inithiresstdhan, HIRESSTDMODE_HANSVGA640X400HI_ALL,
      "640x400x256" },
    { HANSVGA640HI,     inithiresstdhan, HIRESSTDMODE_HANSVGA640HI_ALL,
      "640x480x256" },
    { HANSVGA800LO,     inithiresstdhan, HIRESSTDMODE_HANSVGA800LO_ALL,
      "800x600x16" },
    { HANSVGA800HI,     inithiresstdhan, HIRESSTDMODE_HANSVGA800HI_ALL,
      "800x600x256" },
    { HANSVGA1024LO,    inithiresstdhan, HIRESSTDMODE_HANSVGA1024LO_ALL,
      "1024x768x16" },
    { HANSVGA1024HI,    inithiresstdhan, HIRESSTDMODE_HANSVGA1024HI_ALL,
      "1024x768x256" },
    { HANHICOL640LO,    inithicolstdhan, HICOLSTDMODE_HANHICOL640LO_ALL,
      "640x480x32K" },
    { HANHICOL640HI,    inithicolstdhan, HICOLSTDMODE_HANHICOL640HI_ALL,
      "640x480x64K" },
    { HANHICOL800HI,    inithicolstdhan, HICOLSTDMODE_HANHICOL800HI_ALL,
      "800x600x64K" },
    { HANTRUE640LO,     inittruestdhan,  TRUESTDMODE_HANTRUE640LO_ALL,
      "640x480x16M (3 bytes)" },
    { HANTRUE640HI,     inittruestdhan,  TRUESTDMODE_HANTRUE640HI_ALL,
      "640x480x16M (4 bytes)" },
    { 0, NULL, NULL, NULL }
};

extern bool _usevesalfb;
extern bool _vesalfbactive;
extern word _vesamode;
extern long _getcolor24;
extern int _bpsl;

static FILE *logfp;
static bool dump;

/* A color that looks alike in every mode: n is a 16 color number */

static int color(int n)
{
    static int hi15[16] = {
        0x0000, 0x0015, 0x02a0, 0x02b5, 0x5400, 0x5415, 0x5540, 0x56b5,
        0x294a, 0x295f, 0x2bea, 0x2bff, 0x7d4a, 0x7d5f, 0x7fea, 0x7fff
    };
    int c = hi15[n & 15];

    if (_hmaxcolor <= MAXMIDCOLOR) return n & 15;
    if (_hmaxcolor == MAXHICOLOR16)  /* 5:5:5 -> 5:6:5 */
        return ((c & 0x7fe0) << 1) | (c & 0x001f);
    return c;
}

/* The red, green and blue of a pixel */

static void pixelrgb(int px, int py, byte rgb[3])
{
    static rgbpalette_t pal[256];
    static int palmode = -1;
    int c = hgetpixel(px, py);

    if (_hmaxcolor24 == MAXTRUECOLOR) {
        rgb[0] = (byte)(_getcolor24 >> 16);
        rgb[1] = (byte)(_getcolor24 >> 8);
        rgb[2] = (byte)_getcolor24;
    } else if (_hmaxcolor == MAXHICOLOR16) {
        rgb[0] = ((c >> 11) & 0x1f) << 3;
        rgb[1] = ((c >> 5) & 0x3f) << 2;
        rgb[2] = (c & 0x1f) << 3;
    } else if (_hmaxcolor == MAXHICOLOR) {
        rgb[0] = ((c >> 10) & 0x1f) << 3;
        rgb[1] = ((c >> 5) & 0x1f) << 3;
        rgb[2] = (c & 0x1f) << 3;
    } else {
        if (palmode != _hanmode) {
            int i;

            palmode = _hanmode;
            if (_hmaxcolor == MAXLOCOLOR)
                for (i = 0; i < 16; i++)
                    hgetrgbpalette(hgetpalette(i), pal[i]);
            else hgetallrgbpalette(0, 256, pal);
        }
        rgb[0] = pal[c & 255][RGB_RED];
        rgb[1] = pal[c & 255][RGB_GREEN];
        rgb[2] = pal[c & 255][RGB_BLUE];
    }
}

static void put16(FILE *fp, unsigned v)
{
    fputc(v & 255, fp);
    fputc((v >> 8) & 255, fp);
}

static void put32(FILE *fp, unsigned long v)
{
    put16(fp, (unsigned)(v & 0xffff));
    put16(fp, (unsigned)(v >> 16));
}

/* Save the screen as a 24-bit BMP file */

static void savescreen(char *filename)
{
    FILE *fp = fopen(filename, "wb");
    int width = hgetmaxpx() + 1, height = hgetmaxpy() + 1;
    int rowsize = (width * 3 + 3) & ~3;
    int x, y, pad;
    byte rgb[3];

    if (fp == NULL) return;
    fputc('B', fp);
    fputc('M', fp);
    put32(fp, 54L + (long)rowsize * height);
    put32(fp, 0);
    put32(fp, 54);
    put32(fp, 40);
    put32(fp, width);
    put32(fp, height);
    put16(fp, 1);
    put16(fp, 24);
    put32(fp, 0);
    put32(fp, (long)rowsize * height);
    put32(fp, 2835);
    put32(fp, 2835);
    put32(fp, 0);
    put32(fp, 0);
    for (y = height - 1; y >= 0; y--) {
        for (x = 0; x < width; x++) {
            pixelrgb(x, y, rgb);
            fputc(rgb[2], fp);
            fputc(rgb[1], fp);
            fputc(rgb[0], fp);
        }
        for (pad = width * 3; pad < rowsize; pad++) fputc(0, fp);
    }
    fclose(fp);
}

/* A 12x12 sprite: a filled diamond with a border */

static void putdiamond(int px, int py)
{
    static byte shape[12 * 12 * 3];
    static byte mask[(12 * 12 + 7) / 8];
    int x, y, n = 0, i;
    int inner = color(LIGHTRED), border = color(WHITE);
    int size = (_hmaxcolor24 == MAXTRUECOLOR) ? 3
               : (_hmaxcolor > MAXMIDCOLOR) ? 2 : 1;

    memset(shape, 0, sizeof(shape));
    memset(mask, 0, sizeof(mask));
    for (y = 0; y < 12; y++)
        for (x = 0; x < 12; x++, n++) {
            int d = abs(2 * x - 11) + abs(2 * y - 11);
            int c = (d >= 10) ? border : inner;

            if (d > 12) continue;
            mask[n >> 3] |= 0x80 >> (n & 7);
            if (_hmaxcolor == MAXLOCOLOR) {
                shape[n >> 1] |= (n & 1) ? c : (c << 4);
            } else if (size == 3) {
                /* 5:5:5 to blue, green, red */
                shape[n * 3] = (c & 0x1f) << 3;
                shape[n * 3 + 1] = ((c >> 5) & 0x1f) << 3;
                shape[n * 3 + 2] = ((c >> 10) & 0x1f) << 3;
            } else for (i = 0; i < size; i++)
                shape[n * size + i] = (byte)(c >> (i * 8));
        }
    hputsprite(px, py, px + 11, py + 11, shape, mask);
}

static void drawscreen(testmode_t *m)
{
    int i, w = hgetmaxpx() + 1, h = hgetmaxpy() + 1;
    int bar = w / 16;
    void *image;
    long size;

    hsetbkcolor(color(BLUE));
    hclrscr();

    /* Text */

    hsetcolor(color(YELLOW));
    hputsxy(1, 1, "ÐeœaÏa¡ 3.0 DJGPP Í¡Ë·");
    hsetcolor(color(WHITE));
    hprintfxy(1, 2, "%s  %dx%d  bpsl=%d", m->name, w, h, _bpsl);
    hsetcolor(color(LIGHTCYAN));
    hputsxy(1, 3, "ˆaa”aœa a¤a¬a ABC abc 123");

    /* Attributes */

    if (h >= 350) {
        hgotoxy(1, 5);
        hsetcolor(color(WHITE));
        hsetbold(ON);     hputs("»¥Ða‰A ");    hsetbold(OFF);
        hsetoutline(ON);  hputs("¶A‰Â¬å ");    hsetoutline(OFF);
        hsetshadow(ON);   hputs("‹aŸ±¸a ");    hsetshadow(OFF);
        hsetunder(ON);    hputs("£»º‰ ");      hsetunder(OFF);
        hsetreverse(ON);  hputs("¤e¸å");       hsetreverse(OFF);
        hnormattr();

        /* Enlarged characters */

        hsetoutputmode(OVERWRITE_ENLARGE);
        hsetenlarge(2, 2);
        hsetcolor(color(LIGHTGREEN));
        hputsxy(1, 7, "ÑÂ” ¢…¸a 2x2");
        hsetenlarge(1, 1);
        hsetoutputmode(OVERWRITE);
    }

    /* Color bars, lines and a rectangle */

    for (i = 0; i < 16; i++)
        hsolidbarpxy(i * bar, h - 40, i * bar + bar - 1, h - 21, color(i));
    hhline(0, h - 44, w, color(WHITE));
    hvline(w - 1, 0, h, color(LIGHTRED));
    hvline(0, 0, h, color(LIGHTRED));
    hrectangle(3, h - 18, w - 4, h - 3, color(LIGHTMAGENTA));
    for (i = 0; i < 16; i++) hputpixel(10 + i * 3, h - 10, color(15 - i));

    /* Image: copy the title to the right, unaligned on purpose */

    size = himagesize(0, 0, 199, 15);
    image = malloc((size_t)size);
    if (image != NULL && w >= 640) {
        hgetimage(0, 0, 199, 15, image);
        hputimage(w - 213, h - 70, image);
    }
    if (image != NULL) free(image);

    /* Sprites, one of them partly outside of the screen */

    putdiamond(w / 2, h - 66);
    putdiamond(w / 2 + 21, h - 66);
    putdiamond(w - 7, h - 66);

    /* Scroll: three lines, moved up by one text line */

    if (h >= 400) {
        hsetcolor(color(WHITE));
        hputsxy(41, 10, "scroll: line 1");
        hputsxy(41, 11, "scroll: line 2");
        hputsxy(41, 12, "scroll: line 3");
        hscrollxy(41, 10, 60, 12, 16);
    }
}

static void testmode(testmode_t *m)
{
    char filename[20];

    linkhan(m->linktable);
    inithan(m->initmode, m->hanmode, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR) {
        fprintf(logfp, "mode %2d  %-30s  not available (%d)\n",
                m->hanmode, m->name, hgraphresult());
        return;
    }
    selecthan(SELECT_ALL, AUTOSELECT);
    drawscreen(m);
    fprintf(logfp, "mode %2d  %-30s  ok  bpsl=%d vesa=%03x %s\n",
            m->hanmode, m->name, _bpsl, _vesamode,
            (m->hanmode < 10) ? "vga" : _vesalfbactive ? "lfb" : "banked");
    fflush(logfp);
    if (dump) {
        sprintf(filename, "HLT%02d%s.BMP", m->hanmode,
                (m->hanmode >= 10 && !_vesalfbactive) ? "B" : "");
        savescreen(filename);
    } else pause();
    closehan();
}

void main(int argc, char *argv[])
{
    testmode_t *m;
    int i;
    bool any = false;

    logfp = fopen("HLTEST.LOG", "w");
    if (logfp == NULL) logfp = stdout;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-d") == 0) dump = true;
        else if (strcmp(argv[i], "-b") == 0) _usevesalfb = false;
        else any = true;
    }
    for (m = modes; m->initmode != NULL; m++) {
        bool wanted = !any;

        for (i = 1; i < argc; i++)
            if (argv[i][0] != '-' && atoi(argv[i]) == m->hanmode)
                wanted = true;
        if (wanted) testmode(m);
    }
    fprintf(logfp, "done\n");
    if (logfp != stdout) fclose(logfp);
}

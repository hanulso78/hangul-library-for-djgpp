/* File HLBENCH.C: Speed test of the DJGPP port of the Hanla Pro library
 *
 * Times the common drawing operations in a few graphics modes and writes
 * the results to HLBENCH.LOG.  Run it in DOSBox with fixed cycles to see
 * how it would feel on an older PC.
 *
 *   hlbench           the modes 640x480x16, 640x480x256, 640x480x64K
 *   hlbench -b        the same, with banked VESA windows instead of LFB
 *   hlbench 3 21      only the modes given (Hangul mode numbers)
 *
 * This file is generated from HLBENCH.U8 (UTF-8) by src/tools/u2johab.py.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "hanlib.h"

typedef struct {
    int hanmode;
    initmode_t initmode;
    linkerptr_t *linktable;
    char *name;
} benchmode_t;

static benchmode_t modes[] = {
    { HANVGA,        initstdhan,      STDMODE_HANVGA_ALL,
      "640x480x16 " },
    { HANSVGA640HI,  inithiresstdhan, HIRESSTDMODE_HANSVGA640HI_ALL,
      "640x480x256" },
    { HANHICOL640HI, inithicolstdhan, HICOLSTDMODE_HANHICOL640HI_ALL,
      "640x480x64K" },
    { 0, NULL, NULL, NULL }
};

extern bool _usevesalfb;
extern bool _vesalfbactive;

static FILE *logfp;

static char hantext[] =
    "ˆaa”aœa a¤a¬a´a¸aÀaÄaÈaÌaÐa Ðe‹i œa·¡§aœáŸ¡ ÐeœaÏa¡ ­¢•¡ ¯¡Ðñ·³“¡”a ";
static char engtext[] =
    "The quick brown fox jumps over the lazy dog 0123456789 ABCDEFGHIJKLMNOP";

static double seconds(uclock_t start)
{
    return (double)(uclock() - start) / UCLOCKS_PER_SEC;
}

static void result(char *what, int count, char *unit, double secs)
{
    fprintf(logfp, "  %-34s %6d %-6s %7.3f s  %9.1f %s/s\n",
            what, count, unit, secs, (secs > 0) ? count / secs : 0.0, unit);
    fflush(logfp);
}

/* Fill the whole screen with lines of text; count = characters drawn */

static int filltext(char *text, int cols, int rows, int shift)
{
    char line[256];
    int len = strlen(text), y, n = 0, start, i;

    for (y = 1; y <= rows; y++) {
        start = ((y + shift) * 2) % len;
        if (text == hantext) start &= ~1;       /* Keep 2-byte codes whole */
        for (i = 0; i < cols; i++) line[i] = text[(start + i) % len];
        line[cols] = 0;
        hputsxy(1, y, line);
        n += (text == hantext) ? cols / 2 : cols;
    }
    return n;
}

static void bench(benchmode_t *m)
{
    int cols, rows, i, n;
    uclock_t t;
    char line[128];

    linkhan(m->linktable);
    inithan(m->initmode, m->hanmode, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR) {
        fprintf(logfp, "mode %2d %s  not available (%d)\n\n",
                m->hanmode, m->name, hgraphresult());
        return;
    }
    selecthan(SELECT_ALL, AUTOSELECT);
    cols = hgetmaxax();
    rows = hgetmaxay();
    if (cols > 80) cols = 80;
    if (cols & 1) cols--;
    fprintf(logfp, "mode %2d %s  %s  %dx%d cells\n", m->hanmode, m->name,
            (m->hanmode < 10) ? "vga" : _vesalfbactive ? "lfb" : "banked",
            cols, rows);

    hsetbkcolor(BLUE);
    hsetcolor(YELLOW);

    t = uclock();
    for (i = 0; i < 10; i++) hclrscr();
    result("clear screen", 10, "screen", seconds(t));

    t = uclock();
    for (i = n = 0; i < 3; i++) n += filltext(hantext, cols, rows, i);
    result("Hangul text, full screen x3", n, "char", seconds(t));

    t = uclock();
    for (i = n = 0; i < 3; i++) n += filltext(engtext, cols, rows, i);
    result("English text, full screen x3", n, "char", seconds(t));

    hsetoutputmode(OVERLAP);
    t = uclock();
    for (i = n = 0; i < 2; i++) n += filltext(hantext, cols, rows, i);
    result("Hangul text, transparent x2", n, "char", seconds(t));
    hsetoutputmode(OVERWRITE);

    hsetbold(ON);
    t = uclock();
    n = filltext(hantext, cols, rows, 0);
    result("Hangul text, bold", n, "char", seconds(t));
    hsetbold(OFF);

    /* One line of the diary: 60 cells, 30 Hangul characters */

    memcpy(line, hantext, 60);
    line[60] = 0;
    t = uclock();
    for (i = 0; i < 100; i++) hputsxy(11, 5 + i % 20, line);
    result("diary line (60 cells) x100", 100, "line", seconds(t));

    t = uclock();
    for (i = 0; i < 20; i++) hscrollxy(1, 1, cols, rows, 16);
    result("scroll full screen 1 line", 20, "scroll", seconds(t));

    t = uclock();
    for (i = 0; i < 20; i++) hscrollxy(11, 5, 70, 26, 16);
    result("scroll diary area (60x22)", 20, "scroll", seconds(t));

    t = uclock();
    for (i = 0; i < 200; i++)
        hsolidbarpxy((i * 7) % 400, (i * 5) % 300, (i * 7) % 400 + 199,
                     (i * 5) % 300 + 149, i & 15);
    result("filled box 200x150", 200, "box", seconds(t));

    t = uclock();
    for (i = 0; i < 2000; i++)
        hhline((i * 13) % 320, (i * 7) % 480, 320, i & 15);
    result("horizontal line 320", 2000, "line", seconds(t));

    t = uclock();
    for (i = 0; i < 20000; i++)
        hputpixel((i * 13) % 640, (i * 7) % 480, i & 15);
    result("pixel", 20000, "pixel", seconds(t));

    closehan();
    fprintf(logfp, "\n");
}

void main(int argc, char *argv[])
{
    benchmode_t *m;
    int i;
    bool any = false;
    uclock_t t;
    volatile long sum = 0;
    long k;

    logfp = fopen("HLBENCH.LOG", "w");
    if (logfp == NULL) logfp = stdout;

    /* A plain CPU loop, to tell how fast the machine is */

    uclock();
    t = uclock();
    for (k = 0; k < 1000000L; k++) sum += k ^ (k >> 3);
    fprintf(logfp, "CPU loop: 1M iterations in %.3f s\n\n", seconds(t));

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-b") == 0) _usevesalfb = false;
        else any = true;
    }
    for (m = modes; m->initmode != NULL; m++) {
        bool wanted = !any;

        for (i = 1; i < argc; i++)
            if (argv[i][0] != '-' && atoi(argv[i]) == m->hanmode)
                wanted = true;
        if (wanted) bench(m);
    }
    fprintf(logfp, "done\n");
    if (logfp != stdout) fclose(logfp);
}

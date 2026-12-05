/*
 *      File AUTOPILOT.C
 *      Run an interactive program unattended (developer aid, not part of
 *      the library)
 *
 *      Link this file with a program that uses the Hanla Pro library.
 *      Whenever the program has been waiting for the keyboard for a
 *      moment, the screen is saved as a BMP file (NAMEn.BMP, up to
 *      MAXSHOTS files) and a key is put into the keyboard buffer of the
 *      BIOS: <Enter> for a while, then <Esc>, and finally the program is
 *      ended.  The keys can be replaced with the file PILOT.KEY, which
 *      holds 4-digit hexadecimal BIOS key codes ("+" or "-" in front of
 *      a code holds the left or right <Shift> down); an entry "sN" in it
 *      skips the first N screens.
 */


#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <go32.h>
#include <sys/farptr.h>
#include "hanlib.h"
#include "hansw.h"

#define MAXSHOTS 6
#define MAXKEYS  200
#define IDLETICKS 3

extern long _getcolor24;
extern char **__crt0_argv;

static unsigned keys[MAXKEYS];   /* Bit 16: with <Shift> held down */
static int nkeys, nextkey, shots, skip;
static char name[9] = "PILOT";
static void (*chain)(void);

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

static void savescreen(void)
{
    static rgbpalette_t pal[256];
    char filename[16];
    FILE *fp;
    int width = _pxwidth, height = _pyheight;
    int rowsize = (width * 3 + 3) & ~3;
    int x, y, pad, i;

    /* The program may have linked only a part of the device drivers */

    LINK_EGA_hgetpixel();
    LINK_V32_hgetpixel();
    LINK_E1K_hgetpixel();
    LINK_VGA_hgetpixel();
    LINK_HIC_hgetpixel();
    LINK_TRC_hgetpixel();
    LINK_XTR_hgetpixel();
    SELECT_hgetpixel(AUTOSELECT);

    sprintf(filename, "%s%d.BMP", name, shots);
    fp = fopen(filename, "wb");
    if (fp == NULL) return;

    if (_hmaxcolor == MAXLOCOLOR)
        for (i = 0; i < 16; i++) hgetrgbpalette(hgetpalette(i), pal[i]);
    else if (_hmaxcolor == MAXMIDCOLOR) hgetallrgbpalette(0, 256, pal);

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
            int c = _hgetpixel(x, y);
            int r, g, b;

            if (_hmaxcolor24 == MAXTRUECOLOR) {
                r = (_getcolor24 >> 16) & 255;
                g = (_getcolor24 >> 8) & 255;
                b = _getcolor24 & 255;
            } else if (_hmaxcolor == MAXHICOLOR16) {
                r = ((c >> 11) & 0x1f) << 3;
                g = ((c >> 5) & 0x3f) << 2;
                b = (c & 0x1f) << 3;
            } else if (_hmaxcolor == MAXHICOLOR) {
                r = ((c >> 10) & 0x1f) << 3;
                g = ((c >> 5) & 0x1f) << 3;
                b = (c & 0x1f) << 3;
            } else {
                r = pal[c & 255][RGB_RED];
                g = pal[c & 255][RGB_GREEN];
                b = pal[c & 255][RGB_BLUE];
            }
            fputc(b, fp);
            fputc(g, fp);
            fputc(r, fp);
        }
        for (pad = width * 3; pad < rowsize; pad++) fputc(0, fp);
    }
    fclose(fp);
}

/* The keyboard buffer of the BIOS: a ring of words at 0040:001E */

static bool keybufempty(void)
{
    return _farpeekw(_dos_ds, 0x41a) == _farpeekw(_dos_ds, 0x41c);
}

static void stuffkey(word key)
{
    unsigned tail = _farpeekw(_dos_ds, 0x41c);

    _farpokew(_dos_ds, 0x400 + tail, key);
    tail += 2;
    if (tail >= 0x3e) tail = 0x1e;
    _farpokew(_dos_ds, 0x41c, tail);
}

static void pilot(void)
{
    static bool busy;
    static clock_t last;
    clock_t now;

    if (chain != NULL) chain();
    if (busy) return;
    now = hl_clock();
    if (last == 0) last = now;
    if (!keybufempty()) {
        last = now;
        return;
    }
    if (now - last < IDLETICKS) return;

    /* The library reads the shift flags of the BIOS before it looks for */
    /* a key, so the flags of the next key are set one tick before the   */
    /* key itself (bit 1: left <Shift>, bit 0: right <Shift>)            */

    if (nextkey < nkeys) {
        _farpokeb(_dos_ds, 0x417, (_farpeekb(_dos_ds, 0x417) & ~0x03) |
                  ((keys[nextkey] & 0x10000) ? 0x02 : 0x00) |
                  ((keys[nextkey] & 0x20000) ? 0x01 : 0x00));
        if (now - last < IDLETICKS + 1) return;
    }

    busy = true;
    if (_isgraphmode && skip > 0) skip--;
    else if (_isgraphmode && shots < MAXSHOTS) {
        savescreen();
        shots++;
    }
    if (nextkey >= nkeys) {
        closehan();
        fprintf(stderr, "autopilot: out of keys\n");
        exit(3);
    }
    fprintf(stderr, "autopilot: key %05x\n", keys[nextkey]);
    stuffkey((word)keys[nextkey++]);
    last = hl_clock();
    busy = false;
}

static void __attribute__((constructor)) startpilot(void)
{
    FILE *fp = fopen("PILOT.KEY", "r");
    char *p, *base;
    unsigned key;
    int i;

    if (fp != NULL) {
        char token[16];

        /* "sN" skips the first N screens, anything else is a key code */
        while (nkeys < MAXKEYS && fscanf(fp, "%15s", token) == 1) {
            if (token[0] == 's' || token[0] == 'S') skip = atoi(token + 1);
            else if (token[0] == '+' && sscanf(token + 1, "%x", &key) == 1)
                keys[nkeys++] = (key & 0xffff) | 0x10000;   /* Left Shift */
            else if (token[0] == '-' && sscanf(token + 1, "%x", &key) == 1)
                keys[nkeys++] = (key & 0xffff) | 0x20000;   /* Right Shift */
            else if (sscanf(token, "%x", &key) == 1)
                keys[nkeys++] = key & 0xffff;
        }
        fclose(fp);
    } else {
        for (i = 0; i < 24; i++) keys[nkeys++] = 0x1c0d;    /* <Enter> */
        for (i = 0; i < 6; i++) keys[nkeys++] = 0x011b;     /* <Esc>   */
    }

    /* The name of the program without directory and extension */

    base = __crt0_argv[0];
    for (p = base; *p != '\0'; p++)
        if (*p == '/' || *p == '\\' || *p == ':') base = p + 1;
    if (strnicmp(base, "ex_", 3) == 0) base += 3;   /* Room for the digit */
    for (i = 0; i < 7 && base[i] != '\0' && base[i] != '.'; i++)
        name[i] = base[i];
    name[i] = '\0';

    /* Messages for stderr, such as the traceback of a crash, go to a file */
    {
        char errname[16];
        int fd;

        sprintf(errname, "%s.ERR", name);
        fd = open(errname, O_WRONLY | O_CREAT | O_TRUNC | O_TEXT, 0666);
        if (fd >= 0) {
            dup2(fd, 2);
            close(fd);
        }
    }

    chain = hl_idlehook;
    hl_idlehook = pilot;
}

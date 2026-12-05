/* File EX_SCR5.C: A True-Color mode example of the hscroll... functions */

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#include "ascii.h"
#include "hancolor.h"
#include "hanlib.h"

#define MODEBASE 30

void main(int argc, char *argv[])
{
    byte far *buffer;
    byte s[3] = "\0\0\0";
    byte msg[] = "ÐeœaÏa¡";
    int hanmode, x, y, W, H, color, cnt = 0, len;
    long size;
    clock_t start, end;

    /* Check the argument */

    if (argc <= 1)
        puterr("Usage: ex_scr5 option\r\n\n"
               "Options to select graphics mode\r\n"
               "  /0 : True-Color 640x400x16M mode\r\n"
               "  /2 : True-Color 800x600x16M  mode\r\n"
               "  /5 : True-Color 1024x768x16M mode\r\n"
               "  /7 : True-Color 1280x1024x16M mode\r\n", 1);

    /* Initialize the library with the specified graphics mode */

    hanmode = MODEBASE + argv[1][1] - '0';
    if (hanmode < MODEBASE || hanmode > MODEBASE + 9)
        puterr("Out of range!", 1);

    LINK_TRC_all();
    LINK_TRUECOL_all();
    inithan(TRUESTDMODE, hanmode, DEFHANFONT, DEFENGFONT);
    SELECT_all(AUTOSELECT);

    if (hgraphresult() < NOERROR)
        puterr("This video adapter does not support"
               " the specified graphics mode!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* Allocate memory to rotate the screen */

    size = htextsize(1, 1, hgetmaxx(), 1);
    buffer = (byte far *)farmalloc(size);
    if (buffer == NULL) puterr("Not enough memory", 1);

    /* Confirue the screen */

    len = strlen(msg);
    W = hgetmaxx(), H = hgetmaxy();
    for (y = 1; y < hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            s[0] = msg[(x - 1) % len];
            s[1] = msg[(x - 1) % len + 1];
            color = truebkcolor(256L * x / W * y / H,
                                256L * y / H * (W - x) / W,
                                256L * x / W * (H - y) / H);
            hsetbkcolor(color);
            hputsxy(x, y, s);
        }

    /* Print message */

    registerhanfont(HAN8GD1);
    hsetbkcolor(HDARKGRAY);
    hclrscrxy(1, hgetmaxy(), hgetmaxx(), hgetmaxy());
    hsetbkcolor(HRED);
    hprintfxy(1, hgetmaxy(), " ´a¢ ‹i®Aa ’Ÿa­A¶a... ");
    hsetbkcolor(HDARKGRAY);
    hprintfxy(hgetmaxx() - 8, hgetmaxy(), "ESC ¹·ža");

    /* Wait for a key */

    pause();
    hprintfxy(1, hgetmaxy(), "                         ");

    /* Main loop */

    start = clock();
    do {
        /* Rorate the screen */

        hgettext(1, 1, hgetmaxx(), 1, buffer);
        hscrollxy(1, 1, hgetmaxx(), hgetmaxy() - 1, _CW->linespace);
        hputtext(1, hgetmaxy() - 1, hgetmaxx(), hgetmaxy() - 1, buffer);

        /* Print elapsed time for rotating */

        if (++cnt % hgetmaxy() == 0) {
            end = clock();
            hprintfxy(2, hgetmaxy(), "¸åÑÁ¡e ÒA¸å ¯¡ˆe: %.2fÁ¡ ",
                      (end - start) / CLK_TCK);
            start = clock();
        }

    } while (getkey() != ESC);
}

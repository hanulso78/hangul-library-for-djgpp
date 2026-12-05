/* File EX_SCR2.C: A Hi-Res mode example of the hscroll... functions */

#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#include "ascii.h"
#include "hancolor.h"
#include "hanlib.h"

#define MODEBASE 10

void main(int argc, char *argv[])
{
    byte far *buffer;
    byte s[3] = "\0\0\0";
    byte msg[] = "ÐeœaÏa¡";
    int hanmode, x, y, cnt = 0, len;
    long size;
    clock_t start, end;

    /* Check the argument */

    if (argc <= 1)
        puterr("Usage: ex_scr2 option\r\n\n"
               "Options to select graphics mode\r\n"
               "  /0 : Hi-Res  640x 400x256 mode\r\n"
               "  /1 : Hi-Res  640x 480x256 mode\r\n"
               "  /2 : Hi-Res  800x 600x 16 mode\r\n"
               "  /3 : Hi-Res  800x 600x256 mode\r\n"
               "  /4 : Hi-Res 1024x 768x 16 mode\r\n"
               "  /5 : Hi-Res 1024x 768x256 mode\r\n"
               "  /6 : Hi-Res 1280x 768x 16 mode\r\n"
               "  /7 : Hi-Res 1280x1024x256 mode\r\n", 1);

    /* Initialize the library with the specified graphics mode */

    hanmode = MODEBASE + argv[1][1] - '0';
    if (hanmode < MODEBASE || hanmode > MODEBASE + 9)
        puterr("Out of range!", 1);

    LINK_E1K_all();
    LINK_EGA_all();
    LINK_VGA_all();
    LINK_SVGA_all();
    inithan(HIRESSTDMODE, hanmode, DEFHANFONT, DEFENGFONT);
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
    for (y = 1; y < hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            s[0] = msg[(x - 1) % len];
            s[1] = msg[(x - 1) % len + 1];
            hsetbkcolor(x / 2 + y);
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

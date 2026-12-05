/* File EX_32KMD.C: An example of output for 32768 color mode */

#include "hanlib.h"

void main(void)
{
    char s[3] = "\0\0\0";
    char msg[] = "ÐeœaÏa¡";
    int x, y;

    /* Initialize the library, Hi-Color Standard Mode, 640x480x32768 mode */

    inithanlib(HICOLSTDMODE, HANHICOL640LO, HAN212GD1, ENGMD3);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in Hi-Color Super VGA!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* 1st display: Overwrite mode, numbers */

    hsetoutputmode(OVERWRITE);
    hsetcolor(HWHITE);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x++) {
            hsetbkcolor(hicolor(0x80 + (x + y), x * 2, y * 4));
            s[0] = '0' + x % 10;
            hputsxy(x, y, s);
        }
    pause();

    /* 2nd display: Overlap mode, numbers */

    hsetbkcolor(HWHITE);
    hclrscr();

    hsetoutputmode(OVERLAP);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x++) {
            hsetcolor(hicolor(x * 2, y * 4, 0x80 + (x + y)));
            s[0] = '0' + x % 10;
            hputsxy(x, y, s);
        }
    pause();

    /* 3rd display: Overwrite mode, Hangul */

    hsetoutputmode(OVERWRITE);
    hsetcolor(HWHITE);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            hsetbkcolor(hicolor((x + y) * 2, 0x80, 0xff));
            s[0] = msg[(x - 1) % 8];
            s[1] = msg[(x - 1) % 8 + 1];
            hputsxy(x, y, s);
        }
    pause();

    /* Final display: Overlap mode, Hangul */

    hsetbkcolor(HWHITE);
    hclrscr();

    hsetoutputmode(OVERLAP);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            hsetcolor(hicolor(0x00, (x + y) * 2, 0x00));
            s[0] = msg[(x - 1) % 8];
            s[1] = msg[(x - 1) % 8 + 1];
            hputsxy(x, y, s);
        }
    pause();
}

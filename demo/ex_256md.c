/* File EX_256MD.C: An example of output for 256 color mode */

#include "hanlib.h"

void main(void)
{
    char s[3] = "\0\0\0";
    char msg[] = "ÐeœaÏa¡";
    int x, y;

    /* Initialize the library, Hi-Res Standard Mode, 640x480x256 mode */

    inithanlib(HIRESSTDMODE, HANSVGA640HI, HAN212GD1, ENGMD3);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in Super VGA!", 1);

    /* 1st display: Overwrite mode, numbers */

    hsetoutputmode(OVERWRITE);
    hsetcolor(WHITE);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x++) {
            hsetbkcolor((x + y) % 256 + 14);
            s[0] = '0' + x % 10;
            hputsxy(x, y, s);
        }
    pause();

    /* 2nd display: Overlap mode, numbers */

    hsetbkcolor(WHITE);
    hclrscr();

    hsetoutputmode(OVERLAP);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x++) {
            hsetcolor((x + y) % 256 + 14);
            s[0] = '0' + x % 10;
            hputsxy(x, y, s);
        }
    pause();

    /* 3rd display: Overwrite mode, Hangul */

    hsetoutputmode(OVERWRITE);
    hsetcolor(25);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            hsetbkcolor((x + y) % 256 + 14);
            s[0] = msg[(x - 1) % 8];
            s[1] = msg[(x - 1) % 8 + 1];
            hputsxy(x, y, s);
        }
    pause();

    /* Final display: Overlap mode, Hangul */

    hsetbkcolor(WHITE);
    hclrscr();

    hsetoutputmode(OVERLAP);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            hsetcolor((x + y) % 256 + 14);
            s[0] = msg[(x - 1) % 8];
            s[1] = msg[(x - 1) % 8 + 1];
            hputsxy(x, y, s);
        }
    pause();
}

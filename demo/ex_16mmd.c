/* File EX_16MMD.C: An example of True-Color mode output */

#include "hanlib.h"

void main(void)
{
    char s[3] = "\0\0\0";
    char msg[] = "ÐeœaÏa¡";
    int x, y, W, H, color;

    /* Initialize the library, True-Color Standard Mode, 640x480x16M mode */

    inithanlib(TRUESTDMODE, HANTRUE640LO, HAN212GD1, ENGMD3);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in True-Color Super VGA!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* 1st display: Overwrite mode, numbers */

    hsetoutputmode(OVERWRITE);
    hsetcolor(HWHITE);
    W = hgetmaxx(), H = hgetmaxy();
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x++) {
            color = truebkcolor(256L * x / W * y / H,
                                256L * y / H * (W - x) / W,
                                256L * x / W * (H - y) / H);
            hsetbkcolor(color);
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
            color = truecolor(256L * x / W * y / H,
                              256L * y / H * (W - x) / W,
                              256L * x / W * (H - y) / H);
            hsetcolor(color);
            s[0] = '0' + x % 10;
            hputsxy(x, y, s);
        }
    pause();

    /* 3rd display: Overwrite mode, Hangul */

    hsetoutputmode(OVERWRITE);
    hsetcolor(HWHITE);
    for (y = 1; y <= hgetmaxy(); y++)
        for (x = 1; x <= hgetmaxx(); x += 2) {
            color = truebkcolor(256L * x / W * y / H,
                                256L * y / H * (W - x) / W,
                                256L * x / W * (H - y) / H);
            hsetbkcolor(color);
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
            color = truecolor(256L * x / W * y / H,
                              256L * y / H * (W - x) / W,
                              256L * x / W * (H - y) / H);
            hsetcolor(color);
            s[0] = msg[(x - 1) % 8];
            s[1] = msg[(x - 1) % 8 + 1];
            hputsxy(x, y, s);
        }
    pause();
}

/* File EX_16MD2.C: An example of output for 16 color overlap mode */

#include <time.h>

#include "ascii.h"
#include "hanlib.h"

#define MAXLOOP 30

void config_screen(bool shift, bool egamode, char *message)
{
    extern bool _isega;
    /* Internal variable indicating EGA/VGA compatibility */
    /* If true, EGA, otherwise VGA or SVGA                */
    int i;

    hwindow(1, 1, hgetmaxax(), hgetmaxay());
    hsetbkcolor(BLUE);
    hclrscr();
    hprintf(message);
    hprintf(", Repeat %d times", MAXLOOP);
    hprintfxy(70, 1, "ESC to quit");

    hwindowpxy(shift ? 4 : 0, 16, hgetmaxapx(), hgetmaxapy() - 16 * 3);
    for (i = 0; i < hgetmaxpy(); i += 3)
        hhline(0, i, hgetpwidth(), BLACK);

    _isega = egamode;
}

double output_result(clock_t begin, clock_t end, bool font16x16)
{
    double elap_time, CPS;

    elap_time = (end - begin) / CLK_TCK;
    if (font16x16)
        CPS = ((long)hgetmaxx() / 2 * hgetmaxy() * MAXLOOP) / elap_time;
    else CPS = ((long)hgetmaxx() * hgetmaxy() * MAXLOOP) / elap_time;

    hwindow(1, hgetmaxay() - 2, hgetmaxax(), hgetmaxay());
    hsetcolor(WHITE), hsetbkcolor(BLUE);

    hprintf("Elapsed time: %.2f sec\n", elap_time);
    hprintf("Output speed: %.1f char per sec, ", CPS);
    hprintf("%.4f milisec per char\n", 1000 / CPS);
    hprintf("Press any key...");

    return CPS;
}

void test_8x16(void)
{
    int i, x, y;
    char s[2] = "\0\0";

    for (i = 0; i < MAXLOOP; i++)
        for (y = 1; y <= hgetmaxy(); y++)
            for (x = 1; x <= hgetmaxx(); x++) {
                hsetcolor((x + y + i) % 15);
                s[0] = '0' + x % 10;
                hputsxy(x, y, s);
            }
}

void test_16x16(void)
{
    int i, x, y;
    char s[3] = "\0\0\0";
    char msg[] = "ÐeœaÏa¡";

    for (i = 0; i < MAXLOOP; i++)
        for (y = 1; y <= hgetmaxy(); y++)
            for (x = 1; x <= hgetmaxx() / 2 * 2; x += 2) {
                hsetcolor((x / 2 + y + i * 2) % 15);
                s[0] = msg[(x - 1) % 8];
                s[1] = msg[(x - 1) % 8 + 1];
                hputsxy(x, y, s);
            }
}

void main(void)
{
    int i;
    clock_t begin, end;
    double CPS[8 + 1], CPS0;

    /* Initialize the library, Standard Mode, 640x480x16 mode */

    inithanlib(STDMODE, HANVGA, HAN212GD1, ENGMD3);
    if (hgraphresult() < NOERROR)
        puterr("This program runs not run in MDA or CGA!", 1);

    /* Set the output mode to OVERLAP */

    hsetoutputmode(OVERLAP);

    /* 1st display: 8x16 fonts, EGA mode, No shift(apx % 8 == 0) */

    config_screen(false, true, "8x16 fonts, EGA mode, No shift");

    begin = clock();
    test_8x16();
    end = clock();

    CPS[1] = output_result(begin, end, false);

    if (getxch() == ESC) return;

    /* 2nd display: 8x16 fonts, VGA mode, No shift(apx % 8 == 0) */

    config_screen(false, false, "8x16 fonts, VGA mode, No shift");

    begin = clock();
    test_8x16();
    end = clock();

    CPS[2] = output_result(begin, end, false);

    if (getxch() == ESC) return;

    /* 3rd display: 8x16 fonts, EGA mode, Shifted(apx % 8 != 0) */

    config_screen(true, true, "8x16 fonts, EGA mode, Shifted");

    begin = clock();
    test_8x16();
    end = clock();

    CPS[3] = output_result(begin, end, false);

    if (getxch() == ESC) return;

    /* 4th display: 8x16 fonts, VGA mode, Shifted(apx % 8 != 0) */

    config_screen(true, false, "8x16 fonts, VGA mode, Shifted");

    begin = clock();
    test_8x16();
    end = clock();

    CPS[4] = output_result(begin, end, false);

    if (getxch() == ESC) return;

    /* 5th display: 16x16 fonts, EGA mode, No shift(apx % 8 == 0) */

    config_screen(false, true, "16x16 fonts, EGA mode, No shift");

    begin = clock();
    test_16x16();
    end = clock();

    CPS[5] = output_result(begin, end, true);

    if (getxch() == ESC) return;

    /* 6th display: 16x16 fonts, VGA mode, No shift(apx % 8 == 0) */

    config_screen(false, false, "16x16 fonts, VGA mode, No shift");

    begin = clock();
    test_16x16();
    end = clock();

    CPS[6] = output_result(begin, end, true);

    if (getxch() == ESC) return;

    /* 7th display: 16x16 fonts, EGA mode, Shifted(apx % 8 != 0) */

    config_screen(true, true, "16x16 fonts, EGA mode, Shifted");

    begin = clock();
    test_16x16();
    end = clock();

    CPS[7] = output_result(begin, end, true);

    if (getxch() == ESC) return;

    /* 8th display: 16x16 fonts, VGA mode, Shifted(apx % 8 != 0) */

    config_screen(true, false, "16x16 fonts, VGA mode, Shifted");

    begin = clock();
    test_16x16();
    end = clock();

    CPS[8] = output_result(begin, end, true);

    if (getxch() == ESC) return;

    hwindow(1, 1, hgetmaxax(), hgetmaxay());
    hsetcolor(WHITE), hsetbkcolor(DARKGRAY);
    hclrscr();

    hprintf("FontSize Mode Shifted Speed Normalized EGA->VGA\n");
    hprintf("                      (CPS)   Speed(%) SpeedUp(%)\n\n");

    for (i = 1; i <= 8; i++) {
        CPS0 = CPS[(i - 1) / 2 * 2 + 1];
        hprintf("%8s %4s %7s %5.0f   %5.1f    %+6.1f\n",
                (i <= 4) ? "  8x16  " : " 16x16  ",
                (i % 2 == 0) ? "VGA " : "EGA ",
                ((i - 1) % 4 < 2) ? "  No   " : "  Yes  ",
                CPS[i], CPS[i] / CPS[1] * 100, (CPS[i] - CPS0) / CPS0 * 100);
    }

    pause();
}

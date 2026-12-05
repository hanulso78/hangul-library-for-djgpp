/* File HELLOTXT.C: Text emulation version, smaller size */

#define TEXTEMUL

#include "hanlib.h"

void main(void)
{
    inithanlib(FIXRESMODE, HANDETECT, HAN212GD1, ENGMD3);

    hgotoxy(hgetmaxx() / 2 - 10, hgetmaxy() / 2);
    hputs("¸a, Ðe‹i· ­A‰¡...");

    pause();
}

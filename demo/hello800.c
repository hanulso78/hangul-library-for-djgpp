/* File HELLO800.C: Simple initialization version for 800x600x16 mode */

#include "hanlib.h"

void main(void)
{
    inithanlib(HIRESSTDMODE, HANSVGA800LO, HAN212GD1, ENGMD3);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in Super VGA!", 1);

    hgotoxy(hgetmaxx() / 2 - 10, hgetmaxy() / 2);
    hputs("¸a, Ðe‹i· ­A‰¡...");

    pause();
}

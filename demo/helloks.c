/* File HELLOKS.C: KS C 5601 code version */

#include "hancode.h"
#include "hanlib.h"

DEFCODE(CODE_KS)  /* Set the default code to the KS C 5601 code */

void main(void)
{
    inithanlib(FIXRESMODE, HANDETECT, HAN212GD1, ENGMD3);

    hgotoxy(hgetmaxx() / 2 - 10, hgetmaxy() / 2);
    hputs("자, 한글의 세계로...");

    pause();
}

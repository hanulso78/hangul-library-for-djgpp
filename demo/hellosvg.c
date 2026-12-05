/* File HELLOSVG.C: User selective link version for 800x600x16 mode */

#include "hanlib.h"

void userinithan(void)
{
    LINK_EGA_hputfont8x16();
    LINK_EGA_hputfont16x16();
    LINK_SVGA_all();

    inithan(HIRESSTDMODE, HANSVGA800LO, HAN212GD1, ENGMD3);

    SELECT_hputfont8x16(AUTOSELECT);
    SELECT_hputfont16x16(AUTOSELECT);
}

void main(void)
{
    userinithan();

    hgotoxy(hgetmaxx() / 2 - 10, hgetmaxy() / 2);
    hputs("¸a, Ðe‹i· ­A‰¡...");

    pause();
}

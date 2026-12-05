/* File HELLOUSR.C: User selective link version, smallest size */

#include "hanlib.h"

void userinithan(void)
{
    LINK_HGC_hputfont8x16();
    LINK_EGA_hputfont8x16();
    LINK_HGC_hputfont16x16();
    LINK_EGA_hputfont16x16();

    inithan(FIXRESMODE, HANDETECT, HAN212GD1, ENGMD3);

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

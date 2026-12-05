/* File EX_PALET.C: An example of the palette functions */

#include "hanlib.h"

#define FIRST 16

void main(void)
{
    int x;
    rgbpalette_t pal[16];

    /* Initialize the library, Hi-Res Standard Mode, 640x480x256 mode */

    inithanlib(HIRESSTDMODE, HANSVGA640HI, NULL, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in 640x480x256 mode of Super VGA!", 1);

    /* Set palettes of MS-Windows compatible colors */

    hsetwindowspalette(FIRST);

    /* Get palettes of above colors */

    hgetallrgbpalette(FIRST, 16, pal);

    /* Reset above colors with same palettes */

    hsetallrgbpalette(FIRST, 16, pal);

    /* Standard colors */

    hsettextjustify(CENTER_TEXT);
    hputsxy(hgetmaxx() / 2, 1, "Standard Colors");
    for (x = 1; x < 80; x += 5)
        hsolidbar(x + 1, 3, x + 4, 14, (x - 1) / 5);

    /* MS-Windows compatible colors */

    hputsxy(hgetmaxx() / 2, 16, "MS-Windows Compatible Colors");
    for (x = 1; x < 80; x += 5)
        hsolidbar(x + 1, 18, x + 4, 29, FIRST + (x - 1) / 5);

    /* Wait for a key */

    pause();
}

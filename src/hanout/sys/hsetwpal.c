/*
 *      File HSETAPAL.C
 *      Function hsetwindowspalette
 *      '91.12.27
 *      '92.9.13
 *      '94.8.21
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "handetec.h"


static rgbpalette_t _windowspalette[MAXCOLORS + 1] = {
    {0x00, 0x00, 0x00},  /* Black       */
    {0x80, 0x00, 0x00},  /* Dark Red    */
    {0x00, 0x80, 0x00},  /* Dark Green  */
    {0x80, 0x80, 0x00},  /* Gold Green  */
    {0x00, 0x00, 0x80},  /* Dark Blue   */
    {0x80, 0x00, 0x80},  /* Purple      */
    {0x00, 0x80, 0x80},  /* Blue Gray   */
    {0x80, 0x80, 0x80},  /* Dark Gray   */
    {0xc0, 0xc0, 0xc0},  /* Light Gray  */
    {0xff, 0x00, 0x00},  /* Light Red   */
    {0x00, 0xff, 0x00},  /* Light Green */
    {0xff, 0xff, 0x00},  /* Yellow      */
    {0x00, 0x00, 0xff},  /* Light Blue  */
    {0xff, 0x00, 0xff},  /* Magenta     */
    {0x00, 0xff, 0xff},  /* Cyan        */
    {0xff, 0xff, 0xff},  /* White       */
};

static byte _palettemap[MAXLOCOLOR + 1] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x14, 0x07,
    0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
};


void hsetwindowspalette(int first)
{
    int colornum;
    byte *rgb;

    switch (_hmaxcolor) {
    case MAXLOCOLOR:
        if (_isega) break;
        hresetpalette();
        for (colornum = 0; colornum <= MAXCOLORS; colornum++) {
            hsetrgbpalette(_palettemap[colornum], _windowspalette[colornum]);
            _wcolormap[colornum] = colornum;
        }
        break;
    case MAXMIDCOLOR:
        hsetallrgbpalette(first, MAXCOLORS + 1, _windowspalette);
        for (colornum = 0; colornum <= MAXCOLORS; colornum++)
            _wcolormap[colornum] = first + colornum;
        break;
    case MAXHICOLOR:
        for (colornum = 0; colornum <= MAXCOLORS; colornum++) {
            rgb = _windowspalette[colornum];
            _wcolormap[colornum] = hicolor(rgb[RGB_RED], rgb[RGB_GREEN],
                                           rgb[RGB_BLUE]);
        }
        break;
    case MAXHICOLOR16:
        for (colornum = 0; colornum <= MAXCOLORS; colornum++) {
            rgb = _windowspalette[colornum];
            _wcolormap[colornum] = hicolor16(rgb[RGB_RED], rgb[RGB_GREEN],
                                             rgb[RGB_BLUE]);
        }
        break;
    }
}

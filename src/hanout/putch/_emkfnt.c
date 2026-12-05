/*
 *      File _EMKFNT.C
 *      Function _emakefont
 *      '90.7.12-8.2
 *      '91.2.13, 4.21, 8.25, 9.15
 *      '92.4.23, 5.3,23,25, 6.14
 *      '95.4.30, 5.29-30, 6.7
 *      Written by Inkeon Lim
 */


#include "_hanout.h"


byte far *_emakefont(byte c, int fontsize)
{
    byte far *engfont;

    if (c >= 128) {
        engfont = (byte far *)_CW->EGR;
        c -= 128;
    } else if (_CW->AUX != NULL && c >= '!' && c <= '~') {
        engfont = (byte far *)_CW->AUX;
        c -= '!';
    } else engfont = (byte far *)_CW->ENG;

    if (engfont != NULL) engfont += c * fontsize;

    return engfont;
}

/*
 *      File _EPUTC16.C
 *      Function _eputch8x16
 *      '90.7.12-8.2
 *      '91.2.13, 4.21, 8.25, 9.15
 *      '92.4.23, 5.3,23,25, 6.14
 *      '95.4.30, 5.29-30, 6.7,9
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hancode.h"
#include "hanfont.h"
#include "hanout.h"
#include "_hanout.h"


int _eputch8x16(byte c, int apx, int apy)
{
    byte far *engfont, fontbuf[FS8X16];

    /* Make a font image */

    engfont = _emakefont(c, FS8X16);
    if (engfont == NULL) {
        if (_hooknocode == NULL ||
            _hooknocode(c, 0, fontbuf, 8, 16) == ERROR)
            memset(fontbuf, 0x00, FS8X16);
        engfont = fontbuf;
    }

    /* Modify the font image by the current attribute */

    if (!_CW->isnormattr) {
        if (engfont != fontbuf) {
            farmemcpy(fontbuf, engfont, FS8X16);
            engfont = fontbuf;
        }
        _emakefontattr(fontbuf);
    }

    /* Output the font image */

    mou_entry(apx, apy, _CW->charspace, _CW->linespace);
    (*_CW->eputfont)(apx, apy, engfont, _CW->forecolor, _CW->backcolor,
                     _CW->xmag, _CW->ymag);
    mou_exit();

    if (_hookputch != NULL) _hookputch(_CW, c, apx, apy);

    return NOERROR;
}

/*
 *      File _EPTSG24.C
 *      Function _eputch12x24_fsg
 *      '95.5.29-30, 6.3,7
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hancode.h"
#include "hanfnt24.h"
#include "hanout.h"
#include "_hanout.h"


int _eputch12x24_fsg(byte c, int apx, int apy)
{
    byte far *engfont, fontbuf[FS12X24];

    /* Make a font image */

    engfont = _emakefontseg(c, FS12X24);
    if (engfont == NULL) {
        if (_hooknocode == NULL ||
            _hooknocode(c, 0, fontbuf, 12, 24) == ERROR)
            memset(fontbuf, 0x00, FS12X24);
        engfont = fontbuf;
    }

    /* Modify the font image by the current attribute */

    if (!_CW->isnormattr) {
        if (engfont != fontbuf) {
            farmemcpy(fontbuf, engfont, FS12X24);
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

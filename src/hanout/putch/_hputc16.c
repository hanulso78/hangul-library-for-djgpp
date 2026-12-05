/*
 *      File _HPUTC16.C
 *      Function _hputch16x16
 *      '90.7.12-8.2
 *      '91.2.13, 4.21, 8.25, 9.15
 *      '92.4.23, 5.3,23-25, 6.14
 *      '93.10.19
 *      '95.4.28-29, 5.29-30, 6.7
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hanfont.h"
#include "hanout.h"
#include "_hanout.h"


int _hputch16x16(codeidx_t *codeidx, int apx, int apy)
{
    byte fontbuf[FS16X16];

    /* Make a font image */

    if (_hmakefont(fontbuf, codeidx, FS16X16) == ERROR)
        if (_hooknocode != NULL)
            _hooknocode(codeidx->code1, codeidx->code2, fontbuf, 16, 16);

    /* Modify the font image by the current attribute */

    if (!_CW->isnormattr) _hmakefontattr(fontbuf);

    /* Output the font image */

    mou_entry(apx, apy, _CW->charspace * 2, _CW->linespace);
    (*_CW->hputfont)(apx, apy, fontbuf, _CW->forecolor, _CW->backcolor,
                     _CW->xmag, _CW->ymag);
    mou_exit();

    if (_hookputch != NULL) {
        _hookputch(_CW, codeidx->code1, apx, apy);
        _hookputch(_CW, codeidx->code2, apx + _CW->charspace, apy);
    }

    return NOERROR;
}

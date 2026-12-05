/*
 *      File _HPTSG24.C
 *      Function _hputch24x24_fsg
 *      '95.5.29-30, 6.7
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hanfnt24.h"
#include "hanout.h"
#include "_hanout.h"


int _hputch24x24_fsg(codeidx_t *codeidx, int apx, int apy)
{
    byte fontbuf[FS24X24];

    /* Make a font image */

    if (_hmakefontseg(fontbuf, codeidx, FS24X24) == ERROR)
        if (_hooknocode != NULL)
            _hooknocode(codeidx->code1, codeidx->code2, fontbuf, 24, 24);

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

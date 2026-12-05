/*
 *      File MSETWIN.C
 *      Function mou_setwindow
 *      '91.12.1
 *      '92.4.24, 5.10
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmou.h"
#include "_hanmou.h"


int mou_setwindow(int left, int top, int right, int bottom)
{
    if (!_mouactive) return MOU_ERROR;

    if (left < 1 || top < 1 || left > hgetmaxax() || top > hgetmaxax()
        || right == 0 || bottom == 0) return MOU_ERROR;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return MOU_ERROR;

    _mouwin.left   = (left - 1) * _FW->charspace;
    _mouwin.top    = (top - 1) * _FW->linespace;
    _mouwin.right  = right * _FW->charspace - 1;
    _mouwin.bottom = bottom * _FW->linespace - 1;
    _mouwin.width  = _mouwin.right - _mouwin.left + 1;
    _mouwin.height = _mouwin.bottom - _mouwin.top + 1;

    if (_moudetectbios)
        moui_setwindow(_mouwin.left * _mouxfactor, _mouwin.top * _mouyfactor,
                       _mouwin.right * _mouxfactor,
                       _mouwin.bottom * _mouyfactor);
    mou_moveto(_moucursor.hotspotx, _moucursor.hotspoty);

    return MOU_NOERROR;
}

/*
 *      File MSETWINP.C
 *      Function mou_setwindowpxy
 *      '92.1.2
 *      '92.4.24, 5.10
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmou.h"
#include "_hanmou.h"


int mou_setwindowpxy(int left, int top, int right, int bottom)
{
    if (!_mouactive) return MOU_ERROR;

    if (left < 0 || top < 0 || left > _pxmax || top > _pymax
        || right == 0 || bottom == 0) return MOU_ERROR;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return MOU_ERROR;

    _mouwin.left   = left;
    _mouwin.top    = top;
    _mouwin.right  = right;
    _mouwin.bottom = bottom;
    _mouwin.width  = _mouwin.right - _mouwin.left + 1;
    _mouwin.height = _mouwin.bottom - _mouwin.top + 1;

    if (_moudetectbios)
        moui_setwindow(_mouwin.left * _mouxfactor, _mouwin.top * _mouyfactor,
                       _mouwin.right * _mouxfactor,
                       _mouwin.bottom * _mouyfactor);
    mou_moveto(_moucursor.hotspotx, _moucursor.hotspoty);

    return MOU_NOERROR;
}

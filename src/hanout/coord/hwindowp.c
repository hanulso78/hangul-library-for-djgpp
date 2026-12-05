/*
 *      File HWINDOWP.C
 *      Function hwindowpxy
 *      '91.12.3
 *      '92.4.23-24, 5.10-11
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"


void hwindowpxy(int left, int top, int right, int bottom)
{
    if (!_FW->vcoord)
        if (left < 0 || top < 0 || left > _pxmax || top > _pymax
            || right == 0 || bottom == 0)
            return;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return;

    _CW->left      = left;
    _CW->top       = top;
    _CW->right     = right;
    _CW->bottom    = bottom;
    _CW->width     = _CW->right - _CW->left + 1;
    _CW->height    = _CW->bottom - _CW->top + 1;
    _CW->apx       = _CW->left;
    _CW->apy       = _CW->top;
    _CW->hputchbuf = NUL;
}

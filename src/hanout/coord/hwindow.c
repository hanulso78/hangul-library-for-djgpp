/*
 *      File HWINDOW.C
 *      Function hwindow
 *      '91.4.21, 12.1
 *      '92.4.23-24, 5.10-11
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"


void hwindow(int left, int top, int right, int bottom)
{
    if (!_FW->vcoord)
        if (left < 1 || top < 1 || left > hgetmaxax() || top > hgetmaxax()
            || right == 0 || bottom == 0)
            return;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return;

    _CW->left      = (left - 1) * _FW->charspace;
    _CW->top       = (top - 1) * _FW->linespace;
    _CW->right     = right * _FW->charspace - 1;
    _CW->bottom    = bottom * _FW->linespace - 1;
    _CW->width     = _CW->right - _CW->left + 1;
    _CW->height    = _CW->bottom - _CW->top + 1;
    _CW->apx       = _CW->left;
    _CW->apy       = _CW->top;
    _CW->hputchbuf = NUL;
}

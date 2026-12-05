/*
 *      File HPUTSXY.C
 *      Function hputsxy
 *      '90.8.2
 *      '91.7.16, 8.5
 *      '92.5.24
 *      '93.1.5,16
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void hputsxy(int x, int y, const byte *s)
{
    int px, py, len;
    wincoord_t win;

    /* Adjust windows boundaries if absolute coordinates */

    _calcwin(x, y, &win, _CW);

    /* Convert text coordinates to graphics coordinates */

    if (!_CW->vcoord && (x == 0 || y == 0)) return;
    px = (x > 0 || _CW->vcoord) ? x2px(x) : ax2apx(-x);
    py = (y > 0 || _CW->vcoord) ? y2py(y) : ay2apy(-y);

    /* Text alignment */

    len = strlen(s);
    if (_CW->textjustify == CENTER_TEXT)
        px += _CW->charspace / 2 - len * _CW->charspace / 2;
    else if (_CW->textjustify == RIGHT_TEXT)
        px += _CW->charspace - len * _CW->charspace;

    _hputsnpxy(&win, px, py, -1, s);
}

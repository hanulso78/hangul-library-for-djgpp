/*
 *      File MSETHID.C
 *      Function mou_sethidarea
 *      '91.12.29
 *      '92.4.23, 5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmou.h"
#include "hanout.h"
#include "_hanmou.h"
#include "_hanout.h"


int mou_sethidarea(int x1, int y1, int x2, int y2)
{
    int width, height;
    int winleft, wintop;

    if (!_mouactive) return MOU_ERROR;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return MOU_ERROR;

    if (x1 > 0) winleft = _CW->left;
    else winleft = 0, x1 = -x1;
    if (y1 > 0) wintop = _CW->top;
    else wintop = 0, y1 = -y1;

    return mou__sethidareapxy(winleft + (x1 - 1) * _CW->charspace,
                              wintop + (y1 - 1) * _CW->linespace,
                              winleft + x2 * _CW->charspace - 1,
                              wintop + y2 * _CW->linespace - 1);
}

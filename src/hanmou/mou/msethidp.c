/*
 *      File MSETHIDP.C
 *      Function mou_sethidareapxy
 *      '91.12.29
 *      '92.4.23, 5.10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmou.h"
#include "hanout.h"
#include "_hanmou.h"
#include "_hanout.h"


int mou_sethidareapxy(int px1, int py1, int px2, int py2)
{
    int width, height;
    int winleft, wintop;

    if (!_mouactive) return MOU_ERROR;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return MOU_ERROR;

    if (px1 > 0) winleft = _CW->left;
    else winleft = 0, px1 = -px1;
    if (py1 > 0) wintop = _CW->top;
    else wintop = 0, py1 = -py1;

    return mou__sethidareapxy(winleft + px1, wintop + py1,
                              winleft + px2, wintop + py2);
}

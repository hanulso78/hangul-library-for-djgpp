/*
 *      File HSETCWP.C
 *      Function hsetclipwinpxy
 *      '95.2.15, 3.3-4
 *      Written by Inkeon Lim
 */


#include "hanclip.h"
#include "hancoord.h"
#include "_hanclip.h"


int hsetclipwinpxy(int left, int top, int right, int bottom)
{
    if (left < 0 || top < 0 || left > hgetmaxapx() || top > hgetmaxapy()
        || right == 0 || bottom == 0) return ERROR;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return ERROR;

    __defclipwin.left = left;
    __defclipwin.top = top;
    __defclipwin.right = right;
    __defclipwin.bottom = bottom;
    __defclipwin.width = __defclipwin.right - __defclipwin.left + 1;
    __defclipwin.height = __defclipwin.bottom - __defclipwin.top + 1;

    _CCWp = &_defclipwin;

    return NOERROR;
}

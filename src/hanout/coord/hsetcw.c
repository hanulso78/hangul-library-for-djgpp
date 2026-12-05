/*
 *      File HSETCW.C
 *      Function hsetclipwin
 *      '95.2.15, 3.3-4
 *      Written by Inkeon Lim
 */


#include "hanclip.h"
#include "hancoord.h"
#include "_hanclip.h"


int hsetclipwin(int left, int top, int right, int bottom)
{
    if (left < 1 || top < 1 || left > hgetmaxax() || top > hgetmaxax()
        || right == 0 || bottom == 0) return ERROR;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return ERROR;

    __defclipwin.left      = (left - 1) * _FW->charspace;
    __defclipwin.top       = (top - 1) * _FW->linespace;
    __defclipwin.right     = right * _FW->charspace - 1;
    __defclipwin.bottom    = bottom * _FW->linespace - 1;
    __defclipwin.width     = __defclipwin.right - __defclipwin.left + 1;
    __defclipwin.height    = __defclipwin.bottom - __defclipwin.top + 1;

    _CCWp = &_defclipwin;

    return NOERROR;
}

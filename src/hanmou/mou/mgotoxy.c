/*
 *      File MGOTOXY.C
 *      Function mou_gotoxy
 *      '92.1.2, 4.24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanmou.h"


void mou_gotoxy(int x, int y, int dx, int dy)
{
    int px, py;

    if (!_mouactive) return;

    px = _mouwin.left + (x - 1) * _CW->charspace + dx;
    py = _mouwin.top + (y - 1) * _CW->linespace + dy;

    if (px < 0 || px >= _mouwin.width || py < 0 || py >= _mouwin.height)
        return;

    mou_moveto(px, py);
}

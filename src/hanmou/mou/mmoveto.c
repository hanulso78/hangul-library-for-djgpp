/*
 *      File MMOVETO.C
 *      Function mou_moveto
 *      '92.1.2
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


void mou_moveto(int px, int py)
{
    if (!_mouactive) return;

    if (px < 0 || px >= _mouwin.width || py < 0 || py >= _mouwin.height)
        return;

    px += _mouwin.left;
    py += _mouwin.top;

    mou_freeze();
    _moucurevn = EVN_MOVE;
    if (_moudetectbios) moui_moveto(px * _mouxfactor, py * _mouyfactor);
    mou__handlemove(_moucurbtnstat, px, py);
    mou_melt();
}

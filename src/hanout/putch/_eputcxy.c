/*
 *      File _EPUTCXY.C
 *      Function _eputchxy
 *      '92.5.23
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void _eputchxy(byte c, int x, int y)
{
    int apx, apy;

    if (!_CW->vcoord && (x == 0 || y == 0)) return;

    _calcxy(&apx, &apy, x, y);

    _CW->eputchapxy(c, apx, apy);
}

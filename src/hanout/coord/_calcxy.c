/*
 *      File _CALCXY.C
 *      Function _calcxy
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "_hanout.h"


void _calcxy(int *apx, int *apy, int x, int y)
{
    if (_CW->vcoord)
        *apx = x2apx(x), *apy = y2apy(y);
    else {
        *apx = (x > 0) ? x2apx(x) : ax2apx(-x);
        *apy = (y > 0) ? y2apy(y) : ay2apy(-y);
    }
}

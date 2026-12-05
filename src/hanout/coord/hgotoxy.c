/*
 *      File HGOTOXY.C
 *      Function hgotoxy
 *      '91.4.21, 12.1
 *      '92.1.4, 4.24, 5.10
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"


void hgotoxy(int x, int y)
{
    if (x < 1 || x > hgetmaxx() || y < 1 || y > hgetmaxy())
        return;

    _CW->apx = x2apx(x);
    _CW->apy = y2apy(y);
    _CW->hputchbuf = NUL;
}

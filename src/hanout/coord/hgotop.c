/*
 *      File HGOTOP.C
 *      Function hgotopxy
 *      '91.4.21, 12.1
 *      '92.1.4, 4.24, 5.10
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"


void hgotopxy(int px, int py)
{
    if (px < 0 || px > hgetmaxpx() || py < 0 || py > hgetmaxpy())
        return;

    _CW->apx = px2apx(px);
    _CW->apy = py2apy(py);
    _CW->hputchbuf = NUL;
}

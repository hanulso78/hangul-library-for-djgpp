/*
 *      File _CALCPXY.C
 *      Function _calcpxy
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "_hanout.h"


void _calcpxy(int *apx, int *apy, int px, int py)
{
    if (_CW->vcoord)
        *apx = px2apx(px), *apy = py2apy(py);
    else {
        *apx = (px >= 0) ? px2apx(px) : -px;
        *apy = (py >= 0) ? py2apy(py) : -py;
    }
}

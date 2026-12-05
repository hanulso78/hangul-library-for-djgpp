/*
 *      File _EPUTCHP.C
 *      Function _eputchpxy
 *      '92.5.23
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void _eputchpxy(byte c, int px, int py)
{
    int apx, apy;

    _calcpxy(&apx, &apy, px, py);

    _CW->eputchapxy(c, apx, apy);
}

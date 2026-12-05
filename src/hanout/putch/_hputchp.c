/*
 *      File _HPUTCHP.C
 *      Function _hputchpxy
 *      '92.5.23
 *      '95.4.29
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


int _hputchpxy(byte code1, byte code2, int px, int py)
{
    int apx, apy;
    codeidx_t codeidx;

    _calcpxy(&apx, &apy, px, py);

    _code->getidx(&codeidx, code1, code2);

    return _CW->hputchapxy(&codeidx, apx, apy);
}

/*
 *      File _HPUTCXY.C
 *      Function _hputchxy
 *      '92.5.23
 *      '95.4.29
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


int _hputchxy(byte code1, byte code2, int x, int y)
{
    int apx, apy;
    codeidx_t codeidx;

    if (!_CW->vcoord && (x == 0 || y == 0)) return ERROR;

    _calcxy(&apx, &apy, x, y);

    _code->getidx(&codeidx, code1, code2);
    return _CW->hputchapxy(&codeidx, apx, apy);
}

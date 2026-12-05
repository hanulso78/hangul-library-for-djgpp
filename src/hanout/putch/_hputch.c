/*
 *      File _HPUTCH.C
 *      Function _hputch
 *      '91.4.21, 6.14, 10.22
 *      '92.4.23-24, 5.23
 *      '93.1.5
 *      '94.4.29
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


int _hputch(byte code1, byte code2)
{
    int apx = _CW->apx, apy = _CW->apy;
    codeidx_t codeidx;

    if (apx + _CW->charspace * 2 - 1 > _CW->right) {
        apx = _CW->left;
        _linefeed((wincoord_t *)_CW, _CW, &apy);
    }

    _code->getidx(&codeidx, code1, code2);
    if (_CW->hputchapxy(&codeidx, apx, apy) == ERROR)
        return ERROR;

    apx += _CW->charspace * 2;
    if (apx > _CW->right)
        apx = _CW->left, _linefeed((wincoord_t *)_CW, _CW, &apy);

    _CW->apx = apx, _CW->apy = apy;

    return NOERROR;
}

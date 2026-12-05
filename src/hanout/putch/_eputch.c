/*
 *      File _EPUTCH.C
 *      Function _eputch
 *      '91.4.21, 6.14, 10.22
 *      '92.4.23-24, 5.23, 12.9
 *      '93.1.5
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void _eputch(byte c)
{
    int apx = _CW->apx, apy = _CW->apy;
    int tabsize = _CW->tabsize * _CW->charspace;

    if (_noctrlcode) goto noctrlcode;

    switch (c) {
    case BS:
        apx -= _CW->charspace;
        if (apx >= _CW->left) {
            if (_clearblank) _CW->eputchapxy(' ', apx, apy);
        } else if (apy - _CW->linespace >= _CW->top) {
            apy -= _CW->linespace;
            apx = _CW->right - _CW->left + 1 - _CW->charspace;
            apx = apx / _CW->charspace * _CW->charspace;
            apx += _CW->left;
            if (_clearblank) _CW->eputchapxy(' ', apx, apy);
        } else apx = _CW->left;
        break;
    case HT:
        apx = _CW->left + (apx - _CW->left) / tabsize * tabsize + tabsize;
        if (apx > _CW->right)
            apx = _CW->left, _linefeed((wincoord_t *)_CW, _CW, &apy);
        break;
    case LF:
        _linefeed((wincoord_t *)_CW, _CW, &apy);
        if (!_islinefeednewline) break;
    case CR:
        apx = _CW->left;
        break;
    default:
        if (c < ' ' || c == DEL) break;
    noctrlcode:
        if (apx + _CW->charspace - 1 > _CW->right)
            apx = _CW->left, _linefeed((wincoord_t *)_CW, _CW, &apy);
        _CW->eputchapxy(c, apx, apy);
        apx += _CW->charspace;
        if (apx > _CW->right)
            apx = _CW->left, _linefeed((wincoord_t *)_CW, _CW, &apy);
        break;
    }

    _CW->apx = apx, _CW->apy = apy;
}

/*
 *      File HPUTCH.C
 *      Function hputch
 *      '91.6.13-14, 10.22
 *      '92.4.23-24, 5.10
 *      '93.4.18
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


bool _allowhan1stcursormove = false;


int hputch(int c)
{
    if (c >= 0x100 || c < -128 || c == -1) {
        _CW->hputchbuf = NUL;
        return NUL;
    }

    if (_CW->hputchbuf != NUL) {
        if (_allowhan1stcursormove && _CW->apx >= _CW->charspace)
            _CW->apx -= _CW->charspace;
        _hputch(_CW->hputchbuf, c);
        _CW->hputchbuf = NUL;
    } else if ((byte)c >= 128) {
        _CW->hputchbuf = c;
        if (_allowhan1stcursormove) {
            if (_CW->apx + _CW->charspace * 2 - 1 > _CW->right) {
                _CW->apx = _CW->left;
                _linefeed((wincoord_t *)_CW, _CW, &_CW->apy);
            }
            _CW->apx += _CW->charspace;
        }
    } else _eputch(c);

    return c;
}

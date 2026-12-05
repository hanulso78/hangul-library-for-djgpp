/*
 *      File HPUTSP.C
 *      Function hputspxy
 *      '91.12.29
 *      '93.1.6
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>
#include "hanout.h"
#include "_hanout.h"


void hputspxy(int px, int py, const byte *s)
{
    int len;
    wincoord_t win;

    /* Adjust windows boundaries if absolute coordinates */

    _calcwin(px, py, &win, _CW);
    if (!_CW->vcoord) px = abs(px), py = abs(py);

    /* Text alignment */

    len = strlen(s);
    if (_CW->textjustify == CENTER_TEXT) px -= len * _CW->charspace / 2;
    else if (_CW->textjustify == RIGHT_TEXT) px -= len * _CW->charspace + 1;

    _hputsnpxy(&win, px, py, -1, s);
}

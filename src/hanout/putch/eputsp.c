/*
 *      File EPUTSP.C
 *      Function eputspxy
 *      '91.12.29
 *      '92.4.23, 5.10-11,23-24
 *      '93.1.5
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>
#include "hanout.h"
#include "_hanout.h"


void eputspxy(int px, int py, const byte *s)
{
    int len;
    wincoord_t win;

    /* Adjust windows boundaries if absolute coordinates */

    _calcwin(px, py, &win, _CW);
    px = abs(px), py = abs(py);

    /* Text alignment */

    len = strlen(s);
    if (_CW->textjustify == CENTER_TEXT) px -= len * _CW->charspace / 2;
    else if (_CW->textjustify == RIGHT_TEXT) px -= len * _CW->charspace + 1;

    _eputspxy(&win, px, py, s);
}

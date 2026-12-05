/*
 *      File HPUTSNP.C
 *      Function hputsnpxy
 *      '91.12.29
 *      '92.4.23, 5.10-11,23-24
 *      '93.1.5-6
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>
#include "hancoord.h"
#include "hanout.h"
#include "_hanout.h"


void hputsnpxy(int px, int py, size_t n, const byte *s)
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

    _hputsnpxy(&win, px, py, n, s);
}

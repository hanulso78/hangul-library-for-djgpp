/*
 *      File HGETPI.C
 *      Function hgetpixel
 *      '91.7.15
 *      '92.1.3
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hgetpixel(int px, int py)
{
    int color;

    _calcpxy(&px, &py, px, py);

    mou_entry(px, py, 1, 1);
    color = _hgetpixel(px, py);
    mou_exit();

    return color;
}

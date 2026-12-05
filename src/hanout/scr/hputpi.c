/*
 *      File HPUTPI.C
 *      Function hputpixel
 *      '91.7.15
 *      '92.1.3
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


void hputpixel(int px, int py, int color)
{
    _calcpxy(&px, &py, px, py);

    mou_entry(px, py, 1, 1);
    _hputpixel(px, py, color);
    mou_exit();
}

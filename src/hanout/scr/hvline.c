/*
 *      File HVLINE.C
 *      Function hvline
 *      '91.7.15
 *      '92.1.3, 4.28
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


void hvline(int px, int py, int length, int color)
{
    if (length <= 0) return;

    _calcpxy(&px, &py, px, py);

    mou_entry(px, py, 1, length);
    _hvline(px, py, length, color);
    mou_exit();
}

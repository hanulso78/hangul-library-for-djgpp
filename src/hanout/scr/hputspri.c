/*
 *      File HPUTSPRI.C
 *      Function hputsprite
 *      '91.12.1
 *      '91.1.3
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hputsprite(int px1, int py1, int px2, int py2,
               void far *shape, void far *bitmask)
{
    int width, height;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px1, &py1, px1, py1);

    mou_entry(px1, py1, width, height);
    _hputsprite(px1, py1, width, height, shape, bitmask);
    mou_exit();

    return NOERROR;
}

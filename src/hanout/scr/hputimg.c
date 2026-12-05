/*
 *      File HPUTIMG.C
 *      Function hputimage
 *      '91.8.28-29
 *      '92.1.3
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hputimage(int px, int py, void far *bitmap)
{
    int px2, py2, width, height;

    px2 = -((short far *)bitmap)[0];
    py2 = -((short far *)bitmap)[1];

    if (_calcrectpsize(px, py, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px, &py, px, py);

    mou_entry(px, py, width, height);
    _hputimage(px, py, width, height, (byte far *)bitmap + 4);
    mou_exit();

    return NOERROR;
}

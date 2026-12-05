/*
 *      File HGETIMG.C
 *      Function hgetimage
 *      '91.8.28-29
 *      '92.1.3, 11.8
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hgetimage(int px1, int py1, int px2, int py2, void far *bitmap)
{
    int width, height;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px1, &py1, px1, py1);

    mou_entry(px1, py1, width, height);
    _hgetimage(px1, py1, width, height, (byte far *)bitmap + 4);
    mou_exit();

    ((short far *)bitmap)[0] = width;
    ((short far *)bitmap)[1] = height;

    return NOERROR;
}

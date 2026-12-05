/*
 *      File HSOLBARP.C
 *      Function hsolidbarpxy
 *      '91.1.5
 *      '92.5.3
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hsolidbarpxy(int px1, int py1, int px2, int py2, int color)
{
    int width, height;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px1, &py1, px1, py1);

    mou_entry(px1, py1, width, height);
    _hclrscr(px1, py1, width, height, color);
    mou_exit();

    return NOERROR;
}

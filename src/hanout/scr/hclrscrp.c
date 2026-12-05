/*
 *      File HCLRSCRP.C
 *      Function hclrscrpxy
 *      '91.12.29
 *      '92.1.3, 5.3,10
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hclrscrpxy(int px1, int py1, int px2, int py2)
{
    int width, height;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px1, &py1, px1, py1);

    mou_entry(px1, py1, width, height);
    _hclrscr(px1, py1, width, height, _CW->backcolor);
    mou_exit();

    return NOERROR;
}

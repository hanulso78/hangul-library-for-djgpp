/*
 *      File HSCROLLP.C
 *      Function hscrollpxy
 *      '91.12.29
 *      '92.1.3, 5.10
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hscrollpxy(int px1, int py1, int px2, int py2, int line)
{
    int width, height;

    if (_calcrectpsize(px1, py1, &px2, &py2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&px1, &py1, px1, py1);

    mou_entry(px1, py1, width, height);
    _hscroll(px1, py1, width, height, line);
    if (_clearblankline)
        _hclrscr(px1, py1 + height - line, width, line, _CW->backcolor);
    mou_exit();

    return NOERROR;
}

/*
 *      File HSCROLXY.C
 *      Function hscrollxy
 *      '90.8.9-10, 9.9
 *      '91.2.13, 7.15-16, 8.28
 *      '92.1.3, 5.3,10
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hscrollxy(int x1, int y1, int x2, int y2, int line)
{
    int px1, py1;
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcxy(&px1, &py1, x1, y1);
    width *= _CW->charspace;
    height *= _CW->linespace;

    mou_entry(px1, py1, width, height);
    _hscroll(px1, py1, width, height, line);
    if (_clearblankline)
        _hclrscr(px1, py1 + height - line, width, line, _CW->backcolor);
    mou_exit();

    return NOERROR;
}

/*
 *      File HSOLBAR.C
 *      Function hsolidbar
 *      '91.1.5
 *      '92.5.3
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hsolidbar(int x1, int y1, int x2, int y2, int color)
{
    int px1, py1;
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcxy(&px1, &py1, x1, y1);
    width *= _CW->charspace;
    height *= _CW->linespace;

    mou_entry(px1, py1, width, height);
    _hclrscr(px1, py1, width, height, color);
    mou_exit();

    return NOERROR;
}

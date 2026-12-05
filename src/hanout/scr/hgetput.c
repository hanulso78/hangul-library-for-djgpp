/*
 *      File HGETPUT.C
 *      Function hgettext and hputtext
 *      '90.9.5
 *      '91.1.30, 2.13, 7.12,16, 8.28
 *      '91.1.3, 5.10
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hgettext(int x1, int y1, int x2, int y2, void far *destin)
{
    int px1, py1;
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcxy(&px1, &py1, x1, y1);
    width *= _CW->charspace;
    height *= _CW->linespace;

    mou_entry(px1, py1, width, height);
    _hgetimage(px1, py1, width, height, destin);
    mou_exit();

    return NOERROR;
}

int hputtext(int x1, int y1, int x2, int y2, void far *source)
{
    int px1, py1;
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcxy(&px1, &py1, x1, y1);
    width *= _CW->charspace;
    height *= _CW->linespace;

    mou_entry(px1, py1, width, height);
    _hputimage(px1, py1, width, height, source);
    mou_exit();

    return NOERROR;
}

/*
 *      File HRECTANG.C
 *      Function hrectangle
 *      '95.9.10,16
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanout.h"


int hrectangle(int left, int top, int right, int bottom, int color)
{
    int width, height;

    if (_calcrectpsize(left, top, &right, &bottom, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);

    _calcpxy(&left, &top, left, top);
    right = left + width - 1;
    bottom = top + height - 1;

    mou_entry(left, top, width, 1);
    _hhline(left, top, width, color);
    mou_exit();
    mou_entry(right, top, 1, height);
    _hvline(right, top, height, color);
    mou_exit();
    mou_entry(left, bottom, width, 1);
    _hhline(left, bottom, width, color);
    mou_exit();
    mou_entry(left, top, 1, height);
    _hvline(left, top, height, color);
    mou_exit();

    return NOERROR;
}

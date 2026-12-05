/*
 *      File HGETTPAD.C
 *      Function hgettinypadsize
 *      '91.8.1-2,28
 *      Written by Inkeon Lim
 */


#include "hanerror.h"
#include "hanin.h"
#include "hanout.h"
#include "_hanout.h"


int hgettinypadsize(int x1, int y1, int x2, int y2)
{
    int width, height;

    if (_calcrectsize(x1, y1, &x2, &y2, &width, &height) == ERROR)
        return (_errorcode = ERR_OUTOFRANGE);
    return ((width + 1) * height);
}

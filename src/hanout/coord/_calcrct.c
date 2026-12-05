/*
 *      File _CALCRCT.C
 *      Function _calcrectsize
 *      '91.8.1-2
 *      '92.4.23, 5.10
 *      '95.1.29
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "_hanout.h"


int _calcrectsize(int x1, int y1, int *x2, int *y2, int *width, int *height)
{
    int xx1 = _CW->vcoord ? x1 : abs(x1), yy1 = _CW->vcoord ? y1 : abs(y1);
    int xx2 = *x2, yy2 = *y2;

    *width = (xx2 > 0) ? xx2 - xx1 + 1 : -xx2;
    *height = (yy2 > 0) ? yy2 - yy1 + 1 : -yy2;
    *x2 = (xx2 > 0) ? xx2 : xx1 + (-xx2) - 1;
    *y2 = (yy2 > 0) ? yy2 : yy1 + (-yy2) - 1;

    if (x1 == 0 || y1 == 0 || *width <= 0 || *height <= 0) return ERROR;
    else return NOERROR;
}

/*
 *      File _CALCRPS.C
 *      Function _calcrectpsize
 *      '91.8.28, 11.18
 *      '92.4.23, 5.10
 *      '95.1.29
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include "_hanout.h"


int _calcrectpsize(int px1, int py1, int *px2, int *py2, int *width,
                   int *height)
{
    int pxx1 = _CW->vcoord ? px1 : abs(px1), pyy1 = _CW->vcoord ? py1 : abs(py1);
    int pxx2 = *px2, pyy2 = *py2;

    *width = (pxx2 >= 0) ? pxx2 - pxx1 + 1 : -pxx2;
    *height = (pyy2 >= 0) ? pyy2 - pyy1 + 1 : -pyy2;
    *px2 = (pxx2 >= 0) ? pxx2 : pxx1 + (-pxx2) - 1;
    *py2 = (pyy2 >= 0) ? pyy2 : pyy1 + (-pyy2) - 1;

    if (*width <= 0 || *height <= 0) return ERROR;
    else return NOERROR;
}

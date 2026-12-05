/*
 *      File WPUTCH.C
 *      Function wputch
 *      '92.4.25, 5.24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hanwout.h"


int wputch(window_t *win, int c)
{
    int result;
    window_t *CW0 = _CW;

    _CW = win;
    result = hputch(c);
    _CW = CW0;

    return result;
}

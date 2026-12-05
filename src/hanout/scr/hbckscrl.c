/*
 *      File HBCKSCRL.C
 *      Function hbackscroll
 *      '90.8.9-10, 9.9
 *      '91.2.13, 7.15
 *      '92.1.3, 4.23, 5.3,10
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hansw.h"


void hbackscroll(void)
{
    mou_entry(_CW->left, _CW->top, _CW->width, _CW->height);

    _hbackscroll(_CW->left, _CW->top, _CW->width, _CW->height,
                 _CW->linespace);
    if (_clearblankline)
        _hclrscr(_CW->left, _CW->top, _CW->width, _CW->linespace,
                 _CW->backcolor);

    mou_exit();
}

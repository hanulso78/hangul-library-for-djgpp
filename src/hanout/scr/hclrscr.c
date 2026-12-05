/*
 *      File HCLRSCR.C
 *      Function hclrscr
 *      '90.8.9-10,23
 *      '91.2.13, 7.15
 *      '92.1.3, 4.23, 5.3
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanout.h"
#include "hansw.h"


void hclrscr(void)
{
    mou_entry(_CW->left, _CW->top, _CW->width, _CW->height);

    _hclrscr(_CW->left, _CW->top, _CW->width, _CW->height, _CW->backcolor);

    mou_exit();

    hgotoxy(1, 1);
}

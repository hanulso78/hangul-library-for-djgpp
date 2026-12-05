/*
 *      File MHIDE.C
 *      Function mou_hide
 *      '91.12.3-4
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


void mou_hide(void)
{
    if (!_mouactive) return;

    mou_freeze();
    if (mou_isshown() && !mou_isinhidarea()) mou__hide();
    mou_melt();

    (*(int *)&_mouhiddenlevel)--;
}

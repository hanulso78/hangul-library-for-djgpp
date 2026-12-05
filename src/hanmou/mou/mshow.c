/*
 *      File MSHOW.C
 *      Function mou_show
 *      '91.12.1,3-4
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


void mou_show(void)
{
    if (!_mouactive) return;

    if (mou_isshown()) return;
    else (*(int *)&_mouhiddenlevel)++;
    if (!mou_isshown()) return;

    mou_freeze();
    _mouinhidarea = mou_checkinhidarea(_moucurapx, _moucurapy);
    if (!mou_isinhidarea()) mou__show(_moucurapx, _moucurapy);
    mou_melt();
}

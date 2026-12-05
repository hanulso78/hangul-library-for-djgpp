/*
 *      File MEVWAIT.C
 *      Function mou_evnwait
 *      '91.11.13, 12.4
 *      '92.1.12
 *      Written by Inkeon Lim
 */


#include "hanmou.h"


void mou_evnwait(mouevn_t waitevn)
{
    if (!_mouactive) return;

    while (mou_havenoevn(waitevn)) ;
}

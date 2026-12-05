/*
 *      File MQCLRALL.C
 *      Function meq_clrallevn
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


void meq_clrallevn(void)
{
    if (!_meqactive) return;

    _meqlastpos = _meqcurpos;
}

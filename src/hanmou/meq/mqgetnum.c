/*
 *      File MQGETEVN.C
 *      Function meq_getevnnum
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


int meq_getevnnum(void)
{
    hl_idle();
    int curpos;

    if (!_meqactive) return MEQ_ERROR;

    curpos = _meqcurpos + ((_meqcurpos < _meqlastpos) ? _meqlen : 0);

    return (curpos - _meqlastpos);
}

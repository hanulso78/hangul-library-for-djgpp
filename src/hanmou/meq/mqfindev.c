/*
 *      File MQFINDEV.C
 *      Function meq_findevn
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


int meq_findevn(mouevn_t evn)
{
    hl_idle();
    int curpos, lastpos = _meqlastpos;

    if (!_meqactive) return MEQ_ERROR;

    while (lastpos != _meqcurpos) {
        if (meq_haveanyevn(_meq + lastpos, evn)) {
            curpos = _meqcurpos + ((_meqcurpos < lastpos) ? _meqlen : 0);
            return (curpos - lastpos);
        };
        lastpos++;
        lastpos %= _meqlen;
    }

    return MEQ_ERROR;
}

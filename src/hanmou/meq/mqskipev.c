/*
 *      File MQSKIPEV.C
 *      Function meq_skipevn
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


void meq_skipevn(mouevn_t evn)
{
    hl_idle();
    if (!_meqactive) return;

    while (_meqlastpos != _meqcurpos) {
        if (meq_haveotherevn(_meq + _meqlastpos, evn)) return;
        _meqlastpos++;
        _meqlastpos %= _meqlen;
    }
}

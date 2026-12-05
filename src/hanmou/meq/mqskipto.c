/*
 *      File MQSKIPTO.C
 *      Function meq_skiptoevn
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


void meq_skiptoevn(mouevn_t evn)
{
    hl_idle();
    if (!_meqactive) return;

    while (_meqlastpos != _meqcurpos) {
        if (meq_haveanyevn(_meq + _meqlastpos, evn)) return;
        _meqlastpos++;
        _meqlastpos %= _meqlen;
    }
}

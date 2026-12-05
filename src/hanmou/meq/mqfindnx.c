/*
 *      File MQFINDNX.C
 *      Function meq_findnextevn
 *      '92.8.15
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


int meq_findnextevn(int offset, mouevn_t evn)
{
    hl_idle();
    int curpos, lastpos;

    if (!_meqactive) return MEQ_ERROR;

    curpos = _meqcurpos + ((_meqcurpos < _meqlastpos) ? _meqlen : 0);
    lastpos = _meqlastpos + offset;
    if (lastpos >= curpos) return MEQ_ERROR;
    lastpos %= _meqlen;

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

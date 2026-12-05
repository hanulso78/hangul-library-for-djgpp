/*
 *      File MQSCANEV.C
 *      Function meq_scanevn
 *      '92.1.9
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


mouevnque_t *meq_scanevn(int offset)
{
    hl_idle();
    if (!_meqactive) return NULL;

    if (offset < meq_getlwrlimit() || offset > meq_getuprlimit())
        return NULL;

    return &_meq[(_meqlastpos + offset) % _meqlen];
}

int meq_getuprlimit(void)
{
    hl_idle();
    if (_meqcurpos < _meqlastpos)
        return ((_meqcurpos + _meqlen - 1) - _meqlastpos);
    else return ((_meqcurpos - 1) - _meqlastpos);
}

int meq_getlwrlimit(void)
{
    hl_idle();
    if (_meqcurpos < _meqlastpos)
        return (_meqcurpos - _meqlastpos);
    else return ((_meqcurpos - _meqlen) - _meqlastpos);
}

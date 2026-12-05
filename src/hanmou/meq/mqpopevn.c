/*
 *      File MQPOPEVN.C
 *      Function meq_popevn
 *      '92.1.12
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


mouevnque_t *meq_popevn(void)
{
    hl_idle();
    if (!_meqactive) return NULL;

    if (_meqcurpos == _meqlastpos) return NULL;

    _meqcurpos--;
    _meqcurpos %= _meqlen;

    return &_meq[_meqcurpos];
}

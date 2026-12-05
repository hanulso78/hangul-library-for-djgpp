/*
 *      File MQGETEVN.C
 *      Function meq_getevn
 *      '92.1.8
 *      Written by Inkeon Lim
 */


#include "hanmeq.h"
#include "_hanmeq.h"


mouevnque_t *meq_getevn(void)
{
    hl_idle();
    mouevnque_t *mouevn;

    if (!_meqactive) return NULL;

    if (_meqlastpos == _meqcurpos) return NULL;

    mouevn = &_meq[_meqlastpos];

    _meqlastpos++;
    _meqlastpos %= _meqlen;

    return mouevn;
}

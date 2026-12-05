/*
 *      File MQGENEVN.C
 *      Function meq_genevn
 *      '92.1.10
 *      '93.8.8
 *      Written by Inkeon Lim
 */


#include <time.h>
#include "hanmeq.h"
#include "hanmou.h"
#include "_hanmeq.h"


int meq_genevn(const mouevnque_t *mouevn, bool resetclock)
{
    mouevn_t evn = mouevn->evn;
    moubtnstat_t btnstat = mouevn->btnstat;
    clock_t curclock;

    if (!_meqactive) return MEQ_ERROR;

    if (_meqstoredownlbtnmovevn && mou__isldown(btnstat)
        || _meqstoreuplbtnmovevn && mou__islup(btnstat)
        || _meqstoredownrbtnmovevn && mou__isrdown(btnstat)
        || _meqstoreuprbtnmovevn && mou__isrup(btnstat)) ;
    else mou__clrmovevn(evn);

    if (mou__isnoevn(evn)) return MEQ_NOERROR;

    mou_freeze();

    if ((_meqcurpos + 1) % _meqlen == _meqlastpos) return MEQ_ERROR;

    _meq[_meqcurpos] = *mouevn;
    if (resetclock) _meq[_meqcurpos].clock = clock();
    curclock = _meq[_meqcurpos].clock;

    if (mou__isldownevn(evn)) {
        if (curclock - _meqlastldown < _meqdblclickthres) {
            evn |= XEVN_LDBLCLICK;
            _meqlastldown = curclock - _meqdblclickthres;
        } else _meqlastldown = curclock;
        if (mou__isrdown(btnstat)) evn |= XEVN_LRDOWN;
        if (mou__iscdown(btnstat)) evn |= XEVN_LCDOWN;
    }
    if (mou__isrdownevn(evn)) {
        if (curclock - _meqlastrdown < _meqdblclickthres) {
            evn |= XEVN_RDBLCLICK;
            _meqlastldown = curclock - _meqdblclickthres;
        } else _meqlastrdown = curclock;
        if (mou__isldown(btnstat)) evn |= XEVN_LRDOWN;
        if (mou__iscdown(btnstat)) evn |= XEVN_RCDOWN;
    }

    _meq[_meqcurpos].evn = evn;
    _meqcurpos++;
    _meqcurpos %= _meqlen;

    mou_melt();

    return MEQ_NOERROR;
}

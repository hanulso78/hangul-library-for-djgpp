/*
 *      File MQINIT.C
 *      Initialize/Close Mouse Event Queue
 *      '92.1.5-8,26, 6.14
 *      '93.8.8,10
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include <time.h>
#include "hanmeq.h"
#include "hanmou.h"
#include "_hanmeq.h"
#include "_hanmou.h"


/** Static function ********************************************************/

static void meq_hookevn(mouevn_t evn, moubtnstat_t btnstat,
                        int mouapx, int mouapy);


/** External variables *****************************************************/

/*const*/ bool _meqactive = false;

size_t _meqlen = 32;
mouevnque_t *_meq = NULL;

volatile mouevn_t _meqcurevn = EVN_NONE;
volatile int _meqcurpos, _meqlastpos;
volatile int _meqoverflowcnt = 0, _meqmaxoverflowcnt = 0;
volatile clock_t _meqlastldown, _meqlastrdown;

bool _meqstoredownlbtnmovevn = true;
bool _meqstoreuplbtnmovevn = false;
bool _meqstoredownrbtnmovevn = true;
bool _meqstoreuprbtnmovevn = false;

unsigned _meqdblclickthres = 9;  /* About 0.495 sec */

bool (*_meqhookoverflow)(mouevn_t evn, moubtnstat_t btnstat,
                         int mouapx, int mouapy) = NULL;


/** Initialize/close mouse event queue *************************************/

int meq_init(moucursor_t *moucursor)
{
    int result;

    if (_meqactive) meq_close();

    if (_meqlen < 2) return MEQ_ERROR;
    _meq = calloc(_meqlen, sizeof(*_meq));
    if (_meq == NULL) return MEQ_ERROR;

    _meqcurpos = 0;
    _meqlastpos = 0;
    _meqoverflowcnt = 0;
    _meqmaxoverflowcnt = 0;
    _meqlastldown = _meqlastrdown = clock();

    _mouhookevn = meq_hookevn;

    result = mou_init(moucursor);
    if (result == MOU_ERROR) return MEQ_ERROR;

    *(bool *)&_meqactive = true;

    return MEQ_NOERROR;
}

int meq_close(void)
{
    if (!_mouactive || !_meqactive) return MEQ_ERROR;

    if (mou_close() == MOU_ERROR) return MEQ_ERROR;

    if (_meq != NULL) free(_meq);

    _mouhookevn = NULL;

    *(bool *)&_meqactive = false;

    return MEQ_NOERROR;
}

static void meq_hookevn(mouevn_t evn, moubtnstat_t btnstat,
                        int mouapx, int mouapy)
{
    static bool ignorevn;      /* Intentionally static */
    static mouevnque_t *meqp;
    static clock_t curclock;

    if (_meqstoredownlbtnmovevn && mou__isldown(btnstat)
        || _meqstoreuplbtnmovevn && mou__islup(btnstat)
        || _meqstoredownrbtnmovevn && mou__isrdown(btnstat)
        || _meqstoreuprbtnmovevn && mou__isrup(btnstat)) ;
    else mou__clrmovevn(evn);

    if (mou__isnoevn(evn)) return;

    if ((_meqcurpos + 1) % _meqlen == _meqlastpos) {
        _meqoverflowcnt++;
        _meqmaxoverflowcnt = max(_meqmaxoverflowcnt, _meqoverflowcnt);
        ignorevn = true;
        if (_meqhookoverflow != NULL)
            ignorevn = _meqhookoverflow(evn, btnstat, mouapx, mouapy);
        if (ignorevn) return;
        else {
            _meqlastpos++;
            _meqlastpos %= _meqlen;
        }
    } else _meqoverflowcnt = 0;

    curclock = clock();

    meqp = &_meq[_meqcurpos];
    meqp->evn = evn;
    meqp->btnstat = btnstat;
    meqp->apx = mouapx;
    meqp->apy = mouapy;
    meqp->clock = curclock;

    if (mou__ismovevn(evn)) {
        if (mou__isldown(btnstat) && _meqstoredownlbtnmovevn)
            evn |= XEVN_LDRAG;
        if (mou__isrdown(btnstat) && _meqstoredownrbtnmovevn)
            evn |= XEVN_RDRAG;
    }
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

    meqp->evn = _meqcurevn = evn;
    _meqcurpos++;
    _meqcurpos %= _meqlen;
}

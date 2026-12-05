/*
 *      File MINIT.C
 *      Mouse Functions
 *      '91.11.9-10,13-14, 12.1,3-4
 *      '92.1.2-3, 3.29, 4.4,12,16, 7.1, 8.29, 9.13
 *      '93.8.10, 12.25
 *      '94.11.25-26
 *      '95.3.3,5
 *      '96.2.8, 3.17
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include "hanclip.h"
#include "hancolor.h"
#include "hancoord.h"
#include "hanmode.h"
#include "hanmou.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanmou.h"
#include "_hanout.h"


/** Static functions *******************************************************/

static bool mou__checkinCCW(int mouapx, int mouapy);
static void mou___show(void);
static void mou___hide(void);
static bool mou___checkinhidarea0(void);
static bool mou___checkinhidarea(void);
static void mou__calcpossize(int mouapx, int mouapy);


/** Static variables *******************************************************/

static byte _mouinfo[10][4] = {
    {4, 1,  2,  8},  /* For Other Modes  */
    {8, 8,  1,  1},  /* 1: HANHGC        */
    {1, 1,  8, 11},  /* 2: HANEGA        */
    {1, 1,  8,  8},  /* 3: HANVGA        */
    {1, 1, 16, 19},  /* 4: HANVGA320HI   */
    {1, 1,  8, 10},  /* 5: HANVGA640X400 */
    {1, 1,  8, 19},  /* 6: HANCGA        */
    {1, 1,  8, 10},  /* 7: HANCGA640X400 */
    {1, 1,  8,  8},  /* 8:               */
    {1, 1,  8,  8},  /* 9:               */
};

static int _moulastpx, _moulastpy, _moulastwidth, _moulastheight;
static bool _lastisclip;
static wincoord_t **_lastCCWp;


/** External variables *****************************************************/

bool _mouforceinit;    /* = false */
bool _moudisablebios;  /* = false */

/*const*/ bool _moudetectbios;  /* = false */

/*const*/ bool _mouisdisplayed;  /* = false */
/*const*/ bool _mouismoving;     /* = false */

mouwindow_t _mouwin;
moucursor_t _moucursor;
void far *_mouscrbuf;

volatile mouevn_t _moucurevn = EVN_NONE;
volatile moubtnstat_t _moucurbtnstat = BTN_NONE;
volatile int _moucurapx, _moucurapy;
volatile int _mouconflictcnt = 0;

struct mouhidarea_t *_mouhidarea = NULL;
int _moumaxhidarea = 8;

bool _mouswapbtn;  /* = false */

void (*_mouhookevn)(mouevn_t evn, moubtnstat_t btnstat,
                    int mouapx, int mouapy) = NULL;
void (*_mouhookmove)(moubtnstat_t btnstat, int mouapx, int mouapy) = NULL;
void (*_mouhooklbtn)(moubtnstat_t btnstat, int mouapx, int mouapy) = NULL;
void (*_mouhookrbtn)(moubtnstat_t btnstat, int mouapx, int mouapy) = NULL;

int _mouxfactor = 1, _mouyfactor = 1;


/** Mouse functions ********************************************************/

int mou_init(moucursor_t *moucursor)
{
    long size;
    byte *mouinfo;

    if (!_isgraphmode) return MOU_ERROR;

    mou_close();

    moucursor = mou__findvalidcursor(moucursor);
    if (moucursor == NULL) return MOU_ERROR;

    _moucursor = *moucursor;

    if (_moucursor.width <= 0 || _moucursor.height <= 0
        || _moucursor.hotspotx < 0 || _moucursor.hotspotx >= _moucursor.width
        || _moucursor.hotspoty < 0 || _moucursor.hotspoty >= _moucursor.height
        || _moucursor.shape == NULL || _moucursor.bitmask == NULL)
        return MOU_ERROR;

    size = himagesize(0, 0, -_moucursor.width, -_moucursor.height);
    if (size < 0L) return MOU_ERROR;
    _mouscrbuf = farmalloc(size);
    if (_mouscrbuf == NULL) return MOU_ERROR;

    *(bool *)&_moudetectbios = false;
    if (!_moudisablebios && moui_init() == MOUI_ERROR) {
        if (!_mouforceinit) return MOU_ERROR;
    } else *(bool *)&_moudetectbios = true;

    *(bool *)&_mouactive = true;

    mouinfo = (_hanmode < 10) ? _mouinfo[_hanmode] : _mouinfo[0];

    _mouxfactor = mouinfo[XFACTOR];
    _mouyfactor = mouinfo[YFACTOR];

    if (_moudetectbios) moui_setspeed(mouinfo[XSPEED], mouinfo[YSPEED]);

    mou_setwindowpxy(_homepx, _homepy, _pxmax, _pymax);
    _moucurapx = _moucursor.hotspotx + _mouwin.left;
    _moucurapy = _moucursor.hotspoty + _mouwin.top;

    _sprwinp = &_fullscrwin;

    _mouhidarea0.installed = false;

    *(int *)&_mouhiddenlevel = -1;
    *(int *)&_moufrozenlevel = 0;
    _moucurevn = EVN_NONE;
    _moucurbtnstat = BTN_NONE;

    mou__showp = mou___show;
    mou__hidep = mou___hide;
    mou__checkinhidarea0p = mou___checkinhidarea0;
    mou__checkinhidareap = mou___checkinhidarea;

    atexit((void (*)(void))mou_close);

    if (_moudetectbios) moui_installevnhandler(EVN_ALL, mou_evnhandler);

    return MOU_NOERROR;
}

moucursor_t *mou__findvalidcursor(moucursor_t *moucursor)
{
    for (; ; ) {
        if (_hmaxcolor24 == MAXTRUECOLOR) {
            if (moucursor->maxcolor == 0) return moucursor;
        } else if (moucursor->maxcolor == _hmaxcolor) return moucursor;
        moucursor = moucursor->nextcursor;
        if (moucursor == NULL) return NULL;
    }
}

int mou_close(void)
{
    if (!_mouactive) return MOU_ERROR;

    mou_freeze();
    if (mou_isshown() && !mou_isinhidarea()) mou__hide();
    if (_moudetectbios) {
        moui_uninstallevnhandler();
        moui_close();
    }

    *(bool *)&_mouactive = false;

    if (_mouscrbuf != NULL) {
        farfree(_mouscrbuf);
        _mouscrbuf = NULL;
    }

    _mouhidarea0.installed = false;
    if (_mouhidarea != NULL) {
        free(_mouhidarea);
        _mouhidarea = NULL;
        _mouinhidarea = false;
    }
    *(int *)&_mouhiddenlevel = -1;
    *(int *)&_moufrozenlevel = 0;

    _moucurevn = EVN_NONE;
    _moucurbtnstat = BTN_NONE;

    return MOU_NOERROR;
}

void far mou_hookevn(mouevn_t evn, moubtnstat_t btnstat, word mouapx,
                     word mouapy)
{
    if (mou_isfrozen()) mou__clrmovevn(evn);
    if (mou__isnoevn(evn)) return;

    mou_freeze();

    if (_mouswapbtn) {
        evn = (evn & ~EVN_ANYBTN) | ((evn & EVN_LBTN) << 2) |
              ((evn & EVN_RBTN) >> 2);
        btnstat = (btnstat & ~(BTN_L | BTN_R)) | ((btnstat & BTN_L) << 1) |
                  ((btnstat & BTN_R) >> 1);
    }

    _moucurevn = evn;
    mouapx /= _mouxfactor;
    mouapy /= _mouyfactor;

    if (_mouhookevn != NULL)
        _mouhookevn(evn, btnstat, mouapx, mouapy);
    if (mou__ismovevn(evn))
        mou__handlemove(btnstat, mouapx, mouapy);
    if (mou__isanybtnevn(evn))
        mou__handlebtn(evn, btnstat, mouapx, mouapy);

    mou_melt();
}

void mou__handlemove(moubtnstat_t btnstat, int mouapx, int mouapy)
{
    if (mou_isshown()) {
        *(bool *)&_mouismoving = true;
        _hsaveregs();
        if (!mou_isinhidarea()) mou__hide();
        _mouinhidarea = mou_checkinhidarea(mouapx, mouapy);
        if (!mou_isinhidarea()) mou__show(mouapx, mouapy);
        _hloadregs();
        *(bool *)&_mouismoving = false;
    }

    _moucurapx = mouapx;
    _moucurapy = mouapy;

    if (_mouhookmove != NULL)
        _mouhookmove(btnstat, mouapx, mouapy);
}

void mou__handlebtn(mouevn_t evn, moubtnstat_t btnstat, int mouapx, int mouapy)
{
    _moucurbtnstat = btnstat;

    if (mou__islbtnevn(evn) && _mouhooklbtn != NULL)
        _mouhooklbtn(btnstat, mouapx, mouapy);
    if (mou__isrbtnevn(evn) && _mouhookrbtn != NULL)
        _mouhookrbtn(btnstat, mouapx, mouapy);
}

void mou__show(int mouapx, int mouapy)
{
    mou__calcpossize(mouapx, mouapy);

    _lastCCWp = _CCWp;
    hsetcurclipwin(_FW);
    _lastisclip = isclip();
    hsetclip(true);

    _hgetimage(_moulastpx, _moulastpy, _moulastwidth, _moulastheight,
               _mouscrbuf);

    _hputsprite(mouapx - _moucursor.hotspotx, mouapy - _moucursor.hotspoty,
                _moucursor.width, _moucursor.height,
                _moucursor.shape, _moucursor.bitmask);

    hsetclip(_lastisclip);
    _CCWp = _lastCCWp;

    if (_mouisdisplayed) _mouconflictcnt++;
    *(bool *)&_mouisdisplayed = true;
}

void mou__hide(void)
{
    _lastCCWp = _CCWp;
    hsetcurclipwin(_FW);
    _lastisclip = isclip();
    hsetclip(true);

    _hputimage(_moulastpx, _moulastpy, _moulastwidth, _moulastheight,
               _mouscrbuf);

    hsetclip(_lastisclip);
    _CCWp = _lastCCWp;

    if (!_mouisdisplayed) _mouconflictcnt++;
    *(bool *)&_mouisdisplayed = false;
}

bool mou_checkinhidarea(int mouapx, int mouapy)
{
    static int i;  /* Intentionally static */

    if (!mou__checkinCCW(mouapx, mouapy)) return false;

    if (mou__checkinhidarea(mouapx, mouapy, &_mouhidarea0))
        return true;

    if (_mouhidarea == NULL) return false;
    for (i = 0; i < _moumaxhidarea; i++)
        if (mou__checkinhidarea(mouapx, mouapy, &_mouhidarea[i]))
            return true;

    return false;
}

bool mou__checkinhidarea(int mouapx, int mouapy, struct mouhidarea_t *hidarea)
{
    static int px1, px2;  /* Intentionally static */

    if (!hidarea->installed) return false;

    mouapx -= _moucursor.hotspotx;
    mouapy -= _moucursor.hotspoty;
    px1 = hidarea->px1;
    px2 = hidarea->px2;
#ifdef ADJUST_X
    if (_hmaxcolor <= MAXLOCOLOR) {
        px1 = (px1 / BPB) * BPB;
        px2 = (px2 / BPB) * BPB + BPB - 1;
    }
#endif
    if (mouapx > px2) return false;
    if (mouapy > hidarea->py2) return false;
    if (mouapx + _moucursor.width <= px1) return false;
    if (mouapy + _moucursor.height <= hidarea->py1) return false;

    return true;
}

static bool mou__checkinCCW(int mouapx, int mouapy)
{
    static int px1, px2;  /* Intentionally static */
    static wincoord_t *CCW;

    if (!isclip()) return true;
    else CCW = hgetCCW();

    mouapx -= _moucursor.hotspotx;
    mouapy -= _moucursor.hotspoty;
    px1 = CCW->left;
    px2 = CCW->right;
#ifdef ADJUST_X
    if (_hmaxcolor <= MAXLOCOLOR) {
        px1 = (px1 / BPB) * BPB;
        px2 = (px2 / BPB) * BPB + BPB - 1;
    }
#endif
    if (mouapx > px2) return false;
    if (mouapy > CCW->bottom) return false;
    if (mouapx + _moucursor.width <= px1) return false;
    if (mouapy + _moucursor.height <= CCW->top) return false;

    return true;
}

static void mou___show(void)
{
    mou__show(_moucurapx, _moucurapy);
}

static void mou___hide(void)
{
    mou__hide();
}

static bool mou___checkinhidarea0(void)
{
    int mouapx, mouapy;
    int px1, px2;

    mouapx = _moucurapx - _moucursor.hotspotx;
    mouapy = _moucurapy - _moucursor.hotspoty;
    px1 = _mouhidarea0.px1;
    px2 = _mouhidarea0.px2;
#ifdef ADJUST_X
    if (_hmaxcolor <= MAXLOCOLOR) {
        px1 = (px1 / BPB) * BPB;
        px2 = (px2 / BPB) * BPB + BPB - 1;
    }
#endif
    if (mouapx > px2) return false;
    if (mouapy > _mouhidarea0.py2) return false;
    if (mouapx + _moucursor.width <= px1) return false;
    if (mouapy + _moucursor.height <= _mouhidarea0.py1) return false;

    if (!mou__checkinCCW(mouapx, mouapy)) return false;

    return true;
}

static bool mou___checkinhidarea(void)
{
    return mou_checkinhidarea(_moucurapx, _moucurapy);
}

static void mou__calcpossize(int mouapx, int mouapy)
{
#ifdef ADJUST_X
    int px2;
#endif

    _moulastpx = mouapx - _moucursor.hotspotx;
    _moulastwidth = _moucursor.width;
#ifdef ADJUST_X
    if (_hmaxcolor <= MAXLOCOLOR) {
        px2 = _moulastpx + _moulastwidth - 1;
        _moulastpx = (_moulastpx / BPB) * BPB;
        _moulastwidth = (px2 / BPB) * BPB - _moulastpx + BPB;
    }
#endif
    if (_moulastpx < 0) {
        _moulastwidth -= -_moulastpx;
        _moulastpx = 0;
    }
    if (_moulastpx + _moulastwidth - 1 > _pxmax)
        _moulastwidth = _pxmax - _moulastpx + 1;

    _moulastpy = mouapy - _moucursor.hotspoty;
    _moulastheight = _moucursor.height;
    if (_moulastpy < 0) {
        _moulastheight -= -_moulastpy;
        _moulastpy = 0;
    }
    if (_moulastpy + _moulastheight - 1 > _pymax)
        _moulastheight = _pymax - _moulastpy + 1;
}

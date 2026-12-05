/*
 *      File MGENEVN.C
 *      Function mou_genevn
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include "hanmou.h"
#include "_hanmou.h"


void mou_genevn(moubtnstat_t btnstat, int delx, int dely)
{
    int mouapx, mouapy;
    mouevn_t evn;
    static moubtnstat_t lastbtn;

    if (!_mouactive) return;

    /* Initialize */

    evn = EVN_NONE;
    mouapx = _moucurapx;
    mouapy = _moucurapy;

    /* Check button event */

    if (mou__isldown(btnstat) && mou__islup(lastbtn)) evn |= EVN_LDOWN;
    if (mou__islup(btnstat) && mou__isldown(lastbtn)) evn |= EVN_LUP;
    if (mou__isrdown(btnstat) && mou__isrup(lastbtn)) evn |= EVN_RDOWN;
    if (mou__isrup(btnstat) && mou__isrdown(lastbtn)) evn |= EVN_RUP;
    lastbtn = btnstat;

    /* Check move event */

    if (delx != 0 || dely != 0) {
        evn |= EVN_MOVE;
        mouapx += delx, mouapy += dely;
        if (mouapx < _mouwin.left) mouapx = _mouwin.left;
        else if (mouapx > _mouwin.right) mouapx = _mouwin.right;
        if (mouapy < _mouwin.top) mouapy = _mouwin.top;
        else if (mouapy > _mouwin.bottom) mouapy = _mouwin.bottom;
        if (_moudetectbios)
            moui_moveto(mouapx * _mouxfactor, mouapy * _mouyfactor);
    }

    if (mou__isanyevn(evn))
        mou_hookevn(evn, btnstat, mouapx * _mouxfactor, mouapy * _mouyfactor);
}

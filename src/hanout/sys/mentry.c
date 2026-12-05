/*
 *      File MENTRY.C
 *      Function mou__entry and mou__exit
 *      '92.1.3, 7.7, 9.13
 *      Written by Inkeon Lim
 */


#include "handetec.h"
#include "hanout.h"
#include "_hanout.h"


int _moureentrancecnt = 0;


int mou__entry(int px, int py, int width, int height)
{
    *(bool *)&_mouautohidden = true;

    if (_isega) px = 0, py = 0, width = _pxwidth, height = _pyheight;

    if (_mouhidarea0.installed) _moureentrancecnt++;

    _mouhidarea0.installed = true;
    _mouhidarea0.px1 = px;
    _mouhidarea0.py1 = py;
    _mouhidarea0.px2 = px + width - 1;
    _mouhidarea0.py2 = py + height - 1;

    (*(int *)&_moufrozenlevel)--;

    if (!_mouinhidarea) {
        _mouinhidarea = mou__checkinhidarea0p();
        if (_mouinhidarea) mou__hidep();
    }

    if (_moufrozenlevel < 0) (*(int *)&_moufrozenlevel)++;

    return 0;  /* Dummy */
}

int mou__exit(void)
{
    if (!_mouhidarea0.installed) _moureentrancecnt++;

    _mouhidarea0.installed = false;

    (*(int *)&_moufrozenlevel)--;

    if (_mouinhidarea) {
        _mouinhidarea = mou__checkinhidareap();
        if (!_mouinhidarea) mou__showp();
    }

    if (_moufrozenlevel < 0) (*(int *)&_moufrozenlevel)++;

    *(bool *)&_mouautohidden = false;

    return 0;  /* Dummy */
}

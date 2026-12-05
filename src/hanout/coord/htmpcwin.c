/*
 *      File HTMPCWIN.C
 *      Function htempcurwindow, hlastcurwindow
 *      '92.7.7
 *      '96.2.18
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "_hanout.h"


int _maxtempcurwindowlevel = DEFAULT_MAXTEMPCURWINDOWLEVEL;
int _tempcurwindowlevel = 0;

static window_t *_windowstack[DEFAULT_MAXTEMPCURWINDOWLEVEL];


int htempcurwindow(window_t *win)
{
    if (_tempcurwindowlevel >= _maxtempcurwindowlevel)
        return (_errorcode = ERR_STACKOVER);

    _windowstack[_tempcurwindowlevel++] = _CW;

    if (win != NULL) _CW = win;

    return NOERROR;
}

int hlastcurwindow(void)
{
    if (_tempcurwindowlevel <= 0) return (_errorcode = ERR_TOPOFSTACK);

    _CW = _windowstack[--_tempcurwindowlevel];

    return NOERROR;
}

/*
 *      File HLASTWIN.C
 *      Function hlastwindow
 *      '91.6.30, 7.17, 12.29
 *      '92.4.23-24, 5.10-11, 7.7
 *      '96.2.18
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "_hanout.h"


int _maxtempwindowlevel = DEFAULT_MAXTEMPWINDOWLEVEL;
int _tempwindowlevel = 0;
struct tempwindow_t _tempwininfo[DEFAULT_MAXTEMPWINDOWLEVEL];


int hlastwindow(void)
{
    if (_tempwindowlevel <= 0) return (_errorcode = ERR_TOPOFSTACK);
    else _tempwindowlevel--;

    _CW = _tempwininfo[_tempwindowlevel].lastwinp;

    return NOERROR;
}

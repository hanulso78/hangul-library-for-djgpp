/*
 *      File HTEMPWIN.C
 *      Function htempwindow
 *      '91.6.30, 7.17, 12.29
 *      '92.4.23-24, 5.10-11
 *      '96.2.18
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanerror.h"
#include "hanout.h"
#include "_hanout.h"


int htempwindow(int left, int top, int right, int bottom)
{
    window_t *CW0;
    struct tempwindow_t *tempwininfo;

    if (_tempwindowlevel >= _maxtempwindowlevel)
        return (_errorcode = ERR_STACKOVER);

    tempwininfo = &_tempwininfo[_tempwindowlevel++];
    tempwininfo->lastwinp = CW0 = _CW;
    _CW = &tempwininfo->tempwin;

    hsetwindow(_CW, left, top, right, bottom, CW0->forecolor, CW0->backcolor,
               CW0);

    return NOERROR;
}

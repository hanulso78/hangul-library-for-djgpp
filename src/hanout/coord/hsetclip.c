/*
 *      File HSETCLIP.C
 *      Function
 *      '95.2.15, 3.4-5
 *      Written by Inkeon Lim
 */


#include "hanclip.h"
#include "hancoord.h"
#include "_hanclip.h"


wincoord_t __defclipwin = {0, 0, 639, 479, 640, 480};
wincoord_t *_defclipwin = &__defclipwin;
wincoord_t **_CCWp = (wincoord_t **)&_FW;


void hsetclip(bool on)
{
    _isclip = on;
    _checkarea = __checkarea;
    _cliparea = __cliparea;
    _clippnt = __clippnt;
}

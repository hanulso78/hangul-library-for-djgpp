/*
 *      File HCHGMODE.C
 *      Change Graphics Mode
 *      '92.3.25, 5.24
 *      '93.1.23-24
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "haninit.h"
#include "hanout.h"


void changehan(initmode_t initmode, int hanmode, window_t *defwin)
{
    wincoord_t wincoord;
    window_t win;

    if (!_isgraphmode) return;

    if (defwin != NULL) win = *defwin;

    closehan();
    initmode(hanmode);

    if (defwin != NULL) {
        wincoord = *(wincoord_t *)&_defwin;
        _defwin = win;
        *(wincoord_t *)&_defwin = wincoord;
    }
}

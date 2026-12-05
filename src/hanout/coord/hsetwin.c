/*
 *      File HSETWIN.C
 *      Function hsetwindow
 *      '91.12.1
 *      '92.4.24-25,28, 5.3,10,23
 *      '95.6.6,9
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "ascii.h"
#include "hancoord.h"
#include "hanfont.h"
#include "hanout.h"
#include "hansw.h"
#include "hanwcord.h"
#include "_hanout.h"


int hsetwindow(window_t *win, int left, int top, int right, int bottom,
               int forecolor, int backcolor, window_t *defwin)
{
    if (!_FW->vcoord)
        if (left < 1 || top < 1 || left > hgetmaxax() || top > hgetmaxax()
            || right == 0 || bottom == 0)
            return ERROR;

    right = (right > 0) ? right : left + (-right) - 1;
    bottom = (bottom > 0) ? bottom : top + (-bottom) - 1;

    if (left > right || top > bottom) return ERROR;

    if (defwin != NULL) *win = *defwin;
    else {
        win->charspace = _defputfont->charspace;
        win->linespace = _defputfont->linespace;
        win->vcoord = false;
        win->reserved1 = false;

        win->isnormattr = true;
        win->lastattr = false;
        memset(&win->hanattr, 0x00, sizeof(win->hanattr));
        memset(&win->engattr, 0x00, sizeof(win->engattr));

        win->xmag = _defputfont->xmag;
        win->ymag = _defputfont->ymag;

        registerhanfont(_defhanfont);
        registerengfont(_defengfont);
        win->AUX = NULL;
        win->HGR = NULL;
        win->EGR = NULL;
        win->KSS = NULL;
        win->USR = NULL;
        win->HJA = NULL;
        win->reserved2 = NULL;

        win->hputchapxy = _defputch->hputchapxy;
        win->eputchapxy = _defputch->eputchapxy;

        win->hputfont = _defputfont->hputfont;
        win->eputfont = _defputfont->eputfont;

        win->autoscroll = NULL;

        win->tabsize = 8;
        win->textjustify = LEFT_TEXT;
    }

    win->left      = (left - 1) * win->charspace;
    win->top       = (top - 1) * win->linespace;
    win->right     = right * win->charspace - 1;
    win->bottom    = bottom * win->linespace - 1;
    win->width     = win->right - win->left + 1;
    win->height    = win->bottom - win->top + 1;
    win->apx       = win->left;
    win->apy       = win->top;
    win->forecolor = forecolor;
    win->backcolor = backcolor;
    win->hputchbuf = NUL;

    return NOERROR;
}

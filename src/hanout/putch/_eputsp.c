/*
 *      File _EPUTSP.C
 *      Function _eputspxy
 *      '91.12.29
 *      '92.4.23, 5.10-11,23-24
 *      '93.1.5
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hanout.h"
#include "hanwcord.h"
#include "_hanout.h"


void _eputspxy(wincoord_t *wc, int px, int py, const byte *s)
{
    byte c;
    int i, apx, apy, tabsize;

    /* Calc tab size */

    tabsize = _CW->tabsize * _CW->charspace;

    /* Adjust to window boundary */

    if (!_CW->vcoord) {
        if (px >= wc->width) px = wc->width - _CW->charspace;
        if (py >= wc->height) py = wc->height - _CW->linespace;
    }
    apx = wc->left + px;
    apy = wc->top + py;

    /* Output string */

    for (i = 0; (c = s[i]) != '\0'; i++) {
        if (_noctrlcode) goto noctrlcode;

        switch (c) {
        case HT:
            apx = wc->left
                 + (apx - wc->left) / tabsize * tabsize + tabsize;
            if (apx <= wc->right) continue;
        case LF:
            _linefeed(wc, _CW, &apy);
            if (!_islinefeednewline) break;
        case CR:
            apx = wc->left;
            continue;
        default:
            if (c < ' ' || c == DEL) break;
        noctrlcode:
            _CW->eputchapxy(c, apx, apy);
            apx += _CW->charspace;
            break;
        }

        if (apx > wc->right && !_CW->vcoord) {
            apx = wc->left;
            _linefeed(wc, _CW, &apy);
        }
    }
}

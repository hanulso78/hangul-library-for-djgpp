/*
 *      File _HSETXF.C
 *      Function _hsetxf
 *      '94.1.13, 12.30-31
 *      Written by Inkeon Lim
 */


#include <ctype.h>
#include <stdlib.h>
#include "hancolor.h"
#include "hanout.h"
#include "_hanout.h"


bool _xfmtglobal;  /* = false */
int _distance = 1;
int _cursormove;  /* = 0 */

void (*_setattr[XFMTMAXATTR])(bool);
void (*_registerfont[XFMTMAXFONT])();
void far *_fontlist[XFMTMAXFONT];

void (*_hookxfmt)(bool enable, int num, char xfmt);  /* = NULL */


const byte *_hsetxf(const byte *xfmt, window_t *defwin)
{
    bool enable = true;
    const byte *xfmt0;
    char c;
    int num, apx, apy;
    static struct {
        int x, y;
    } turtle[9] = {
        {-1, +1}, {0, +1}, {+1, +1}, {-1, 0}, {0, 0}, {+1, 0}, {-1, -1},
        {0, -1}, {+1, -1}
    };

    while (*xfmt == '$') {
        xfmt0 = xfmt;
        if (*++xfmt == '+') enable = true, xfmt++;
        else if (*xfmt == '-') enable = false, xfmt++;
        if (isdigit(*xfmt)) {
            num = atoi(xfmt);
            while (isdigit(*xfmt)) xfmt++;
        } else num = -1;
        switch (c = *xfmt++) {
        case '$':
            return xfmt0;
        case 'a':
            if (num < -1 || num >= XFMTMAXATTR) break;
            else if (num == -1) hnormattr();
            else if (_setattr[num] != NULL) _setattr[num](enable);
            break;
        case 'b':
            if (num == -1) num = defwin->backcolor;
            hsetbkcolor(num);
            break;
        case 'c':
            if (num == -1) num = defwin->forecolor;
            hsetcolor(num);
            break;
        case 'd':
            if (num == -1) _distance = 1;
            else _distance = num;
            break;
        case 'f':
            if (num == -1) num = 0;
            else if (num < 0 || num >= XFMTMAXFONT) break;
            if (_registerfont[num] != NULL)
                ((void (*)(void far *))_registerfont[num])(_fontlist[num]);
            break;
        case 'g':
            _xfmtglobal = enable;
            break;
        case 'l':
            if (num == -1) num = defwin->linespace;
            if (num < 0) break;
            _CW->linespace = num;
            break;
        case 'm':
            if (num < 1 || num > 9) break;
            else num--;
            apx = _CW->apx - _cursormove * _CW->charspace;
            apx += turtle[num].x * _distance * _CW->charspace;
            apy = _CW->apy + turtle[num].y * _distance * _CW->linespace;
            if (apx >= _CW->left && apx <= _CW->right) _CW->apx = apx;
            if (apy >= _CW->top && apy <= _CW->bottom) _CW->apy = apy;
            _cursormove = 0;
            _distance = 1;
            break;
        case 'x':
            if (num == -1) num = 1;
            apx = x2apx(num);
            if (apx >= _CW->left && apx <= _CW->right) _CW->apx = apx;
            break;
        case 'y':
            if (num == -1) num = 1;
            apy = y2apy(num);
            if (apy >= _CW->top && apy <= _CW->bottom) _CW->apy = apy;
            break;
        default:
            if (_hookxfmt != NULL) _hookxfmt(enable, num, c);
            break;
        }
    }

    return xfmt;
}

/*
 *      File L_GETLON.C
 *      Get Long Line
 *      '92.1.29-31, 6.20
 *      '93.4.4
 *      '94.12.14,26,28
 *      '95.1.14, 4.29, 8.27,31, 9.1-2
 *      '96.1.6, 4.6-7,23,25
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

#include "hancolor.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


typedef struct {
    int apx, apy;
    int textjustify;
    char tailfillchar;
} savenv_t;

typedef struct {  /* For line_getlongline */
    int fieldlen;
    bool isleftmark, isrightmark;
    int p0, p1;
    int off0, off1;
    bool iscurphangul;
    bool outleft, outright;
    int tailpos;
} addinfo_t;


static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);
#define line__putline line__putline_
static void line__putline(line_t *line, int pos, bool reprint);
static void line__decidemark(line_t *line);
static void line__putmark(line_t *line, byte mark, int pos);

static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


byte _leftmark = '\x11', _rightmark = '\x10';
int _markcolor = -1, _markbkcolor = -1;


line_t *line_getlongline(byte *string, size_t maxlen, size_t fieldlen)
{
    int errcode;
    savenv_t savenv;
    line_t *line;
    lineinfo_t *lineinfo;
    addinfo_t *addinfo;

    if (fieldlen < 5) return NULL;

    /* Store the environment */

    line__storenv(&savenv);

    /* Allocate memory */

    line = calloc(1, sizeof(line_t));
    if (line == NULL) return line__free(line, &savenv);

    lineinfo = calloc(1, sizeof(lineinfo_t));
    if (lineinfo == NULL) return line__free(line, &savenv);
    line->lineinfo = lineinfo;

    addinfo = calloc(1, sizeof(addinfo_t));
    if (addinfo == NULL) return line__free(line, &savenv);
    line->addinfo = addinfo;

    /* Set line information */

    lineinfo__reset(lineinfo);
    lineinfo->adjustmaxlen = false;
    lineinfo->hookputline = line__putline;

    /* Set additional information */

    addinfo->fieldlen = fieldlen;
    addinfo->p0 = addinfo->p1 = 0;
    addinfo->off0 = addinfo->off1 = 0;

    /* Set information */

    line->setcurp = line__setcurp;
    line->getinfo = line__getinfo;
    line->setinfo = line__setinfo;
    line->putstr = line__putstr;

    /* Get a long line */

    errcode = line__getline(line, string, maxlen);
    if (errcode < NOERROR)
        line__close(&line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_getlongline_c(line_t **linep, const xkey_t *xkey)
{
    int endkey;
    savenv_t savenv;
    line_t *line = *linep;

    line__storenv(&savenv);

    line__getline_c(line, xkey);
    if (line_isendkey(line)) {
        endkey = line_getkey(line);
        line__close(linep);
    }

    line__restorenv(&savenv);

    return endkey;
}

static void line__close(line_t **linep)
{
    _lastp = (*linep)->curp;

    *linep = line__free(*linep, NULL);
}

static void line__storenv(savenv_t *savenv)
{
    savenv->apx = _CW->apx;
    savenv->apy = _CW->apy;
    savenv->textjustify = _CW->textjustify;
    savenv->tailfillchar = _tailfillchar;

    _CW->textjustify = LEFT_TEXT;
    _tailfillchar = '\0';
}

static void line__restorenv(savenv_t *savenv)
{
    _tailfillchar = savenv->tailfillchar;
    _CW->textjustify = savenv->textjustify;
    _CW->apy = savenv->apy;
    _CW->apx = savenv->apx;
}

static line_t *line__free(line_t *line, savenv_t *savenv)
{
    lineinfo_t *lineinfo;
    addinfo_t *addinfo;

    if (line != NULL) {
        addinfo = line->addinfo;
        if (addinfo != NULL) free(addinfo);
        lineinfo = line->lineinfo;
        if (lineinfo != NULL) free(lineinfo);
    }
    if (line != NULL) free(line);

    if (savenv != NULL) line__restorenv(savenv);

    return NULL;
}

static void line__putline(line_t *line, int pos, bool reprint)
{
    byte c, *str = line->str;
    int i, curp = line->curp, px;
    addinfo_t *info = line->addinfo;

    info->iscurphangul = ishangul1st(str, curp) || inp_iscombi(&line->input);
    info->outleft = curp < info->p0 + info->off0;
    info->outright = curp + info->iscurphangul > info->p1 - info->off1;

    if (line->isfirst)
       info->outleft = true;  /* Force to initialize info */

    info->tailpos = strlen(str + curp) + curp;
    if (info->tailpos > 0) info->tailpos--;

    if (info->outleft || info->outright ||
        info->isrightmark && info->tailpos <= info->p1 ||
        !info->isrightmark && info->tailpos > info->p1) {
        line__decidemark(line);
        i = info->p0;
    } else if (reprint) {
        if (info->isrightmark)
            info->off1 = ishangul2nd(str, info->p1) ? 2 : 1;
        i = max(pos, info->p0);
    } else return;

    for (; i < info->p0 + info->off0; i++)
        line__putmark(line, _leftmark, i);

    px = line->px0 + (i - info->p0) * _CW->charspace;
    for (; i <= info->p1 - info->off1 && (c = str[i]) != '\0'; i++)
        if (c < 128) _eputchpxy(c, px, line->py0), px += _CW->charspace;
        else _hputchpxy(c, str[++i], px, line->py0), px += _CW->charspace * 2;
    for (; i <= info->p1 - info->off1; i++, px += _CW->charspace)
        _eputchpxy(' ', px, line->py0);

    for (; i <= info->p1; i++) line__putmark(line, _rightmark, i);
}

static void line__decidemark(line_t *line)
{
    byte *str = line->str;
    int curp = line->curp;
    addinfo_t *info = line->addinfo;

    if (info->outleft) {
        info->isleftmark = curp > 1;
        if (info->isleftmark) info->off0 = 1, info->p0 = curp - info->off0;
        else info->off0 = 0, info->p0 = 0;
        info->p1 = info->p0 + info->fieldlen - 1;
        info->isrightmark = info->tailpos > info->p1;
        if (info->isrightmark)
            info->off1 = ishangul2nd(str, info->p1) ? 2 : 1;
        else info->off1 = 0;
    } else if (info->outright) {
        info->isrightmark = curp + info->iscurphangul < info->tailpos - 1;
        if (info->isrightmark)
            info->off1 = 1, info->p1 = curp + info->iscurphangul + info->off1;
        else info->off1 = 0, info->p1 = max(info->tailpos, curp);
        info->p0 = info->p1 - info->fieldlen + 1;
        info->isleftmark = true;  /* Always true if info->outright */
        info->off0 = ishangul1st(str, info->p0) ? 2 : 1;
    } else if (info->isrightmark && info->tailpos <= info->p1) {
        info->isrightmark = false;
        info->off1 = 0;
    } else if (!info->isrightmark && info->tailpos > info->p1) {
        info->isrightmark = true;
        info->off1 = ishangul2nd(str, info->p1) ? 2 : 1;
    }

    ((lineinfo_t *)line->lineinfo)->xbias = info->p0;
}

static void line__putmark(line_t *line, byte mark, int pos)
{
    int savecolor = hgetcolor(), savebkcolor = hgetbkcolor();
    int px;
    addinfo_t *info = line->addinfo;

    if (_markcolor != -1) hsetcolor(_markcolor);
    if (_markbkcolor != -1) hsetbkcolor(_markbkcolor);

    px = line->px0 + (pos - info->p0) * _CW->charspace;
    _eputchpxy(mark, px, line->py0);

    hsetcolor(savecolor);
    hsetbkcolor(savebkcolor);
}

static void line__putstr(line_t *line, bool putall)
{
    savenv_t savenv;

    line__storenv(&savenv);

    line___putstr(line, putall);

    line__restorenv(&savenv);
}

static void line__setcurp(line_t *line, int curp, int lastp)
{
    bool scrollleft = false, scrollright = false;
    int endpos;
    savenv_t savenv;
    addinfo_t *info = line->addinfo;
    xkey_t xkey;

    /* Complete Hangul combination if not combined, and remove the cursor */

    line__storenv(&savenv);
    line__getline_c(line, DUMMYXKEY);
    line__restorenv(&savenv);

    /* Adjust the current and the last position */

    if (curp < 0) curp = 0;
    if (lastp < 0) lastp = 0;
    if (curp < info->off0) curp = info->off0, scrollleft = true;
    if (lastp < info->off0) lastp = info->off0;
    endpos = min(strlen(line->str), info->fieldlen - 1);
    if (curp > endpos) curp = endpos;
    if (lastp > endpos) lastp = endpos;
    if (curp >= info->fieldlen - info->off1)
        curp = info->fieldlen - info->off1 - 1, scrollright = true;
    if (lastp >= info->fieldlen - info->off1)
        lastp = info->fieldlen - info->off1 - 1;

    curp += info->p0;
    lastp += info->p0;
    if (ishangul2nd(line->str, curp)) curp--;
    if (ishangul2nd(line->str, lastp)) lastp--;

    /* Set(move) the current and the last position */

    line->curp = curp;
    line->lastp = lastp;

    /* Scroll the input field if one of makers was pointed */

    if (scrollleft || scrollright) {
        line__storenv(&savenv);
        xkey_set(&xkey, scrollleft ? _key.leftchar : _key.rightchar);
        line__getline_c(line, &xkey);
        line__restorenv(&savenv);
    }

    /* Ready to input */

    csr_setbuf(&line->input, line->str + line->curp);
}

static void line__getinfo(line_t *line, void *info)
{
    line = line;
    info = info;
}

static void line__setinfo(line_t *line, void *info)
{
    line = line;
    info = info;
}

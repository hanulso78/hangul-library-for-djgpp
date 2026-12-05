/*
 *      File L_TPAD.C
 *      Tiny Notepad (Non-scroll Version)
 *      '91.8.1-4,10-11,15-18, 9.1
 *      '92.1.28, 4.23, 5.10, 6.20
 *      '94.12.10-13,26,28, 9.2-4
 *      '96.1.6, 4.6-8,23,25
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


typedef struct {
    window_t *CW;
    window_t tempwin;
    int textjustify;
    char tailfillchar;
    bool endcursor;
} savenv_t;

typedef struct {
    tpadinfo_t *tpadinfo;
    int x0, y0;
    byte *curline;
} addinfo_t;


static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);
static void line__initaddinfo(line_t *line);

static bool line__proceditkey(line_t *line);
static void line__enterkey(line_t *line);
static void line__padendkey(line_t *line);
static void line__mergelines(line_t *line);
static void line__mergelinesback(line_t *line);
static bool line__moveleft(line_t *line);
static bool line__moveright(line_t *line);
static bool line__overbuf(line_t *line, byte *overflowbuf);
static int  line__changeline(line_t *line, int nexty, int nextp);
static void line__putpadline(line_t *line, int start, int end);

static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


struct tpadkey_t _tpadkey = {
    ALT_X,      /* quit     */
    UPARROW,    /* upline   */
    DOWNARROW,  /* downline */
    CTRL_HOME,  /* padhome  */
    CTRL_END,   /* padend   */
};

int _finalkey;

void (*_hookhtinypad)(int *keycodep, tpadinfo_t *tpadinfo);  /* = NULL */


line_t *line_tinypad(tpadinfo_t *tpadinfo)
{
    int errcode;
    savenv_t savenv;
    line_t *line;
    lineinfo_t *lineinfo;
    addinfo_t *addinfo;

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
    lineinfo->lineendignoretail = true;
    lineinfo->checkexitkey = false;
    lineinfo->freezeline = true;
    lineinfo->hooknoeditkey = line__proceditkey;
    lineinfo->hooklinemerge = line__mergelines;
    lineinfo->hookbacklinemerge = line__mergelinesback;
    lineinfo->hookleftmove = line__moveleft;
    lineinfo->hookrightmove = line__moveright;
    lineinfo->hookbufover = line__overbuf;

    /* Set additional information */

    addinfo->tpadinfo = tpadinfo;
    line__initaddinfo(line);

    /* Set information */

    line->setcurp = line__setcurp;
    line->getinfo = line__getinfo;
    line->setinfo = line__setinfo;
    line->putstr = line__putstr;

    /* Output the string and initialize the hook vector */

    if (tpadinfo->refresh) line__putpadline(line, 1, tpadinfo->height);

    hgotoxy(addinfo->x0, addinfo->y0 + tpadinfo->cury - 1);
    if (_hookhtinypad != NULL) _hookhtinypad(NULL, tpadinfo);

    /* Get tinypad */

    addinfo->curline = hgettpadln(tpadinfo, tpadinfo->cury);
    errcode = line__getline(line, addinfo->curline, tpadinfo->width);
    if (errcode < NOERROR) line__close(&line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_tinypad_c(line_t **linep, const xkey_t *xkey)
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
    savenv->CW = _CW;
    savenv->tempwin = *_CW;
    savenv->textjustify = _CW->textjustify;
    savenv->tailfillchar = _tailfillchar;
    savenv->endcursor = _endcursor;

    _CW = &savenv->tempwin;
    _CW->textjustify = LEFT_TEXT;
    _tailfillchar = ' ';
    _endcursor = false;
}

static void line__restorenv(savenv_t *savenv)
{
    _endcursor = savenv->endcursor;
    _tailfillchar = savenv->tailfillchar;
    _CW->textjustify = savenv->textjustify;
    _CW = savenv->CW;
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

static void line__initaddinfo(line_t *line)
{
    addinfo_t *addinfo = line->addinfo;
    tpadinfo_t *tpadinfo = addinfo->tpadinfo;

    if (tpadinfo->x1 >= 0) addinfo->x0 = tpadinfo->x1;
    else {
        addinfo->x0 = -tpadinfo->x1;
        _CW->left = 0;
        _CW->right = hgetmaxpx();
        _CW->width = hgetpwidth();
    }
    if (tpadinfo->y1 >= 0) addinfo->y0 = tpadinfo->y1;
    else {
        addinfo->y0 = -tpadinfo->y1;
        _CW->top = 0;
        _CW->bottom = hgetmaxpy();
        _CW->height = hgetpheight();
    }
}

static bool line__proceditkey(line_t *line)
{
    int keycode = line_getkey(line);
    tpadinfo_t *pad = ((addinfo_t *)line->addinfo)->tpadinfo;

    if (keycode == _key.enter) {
        line->curp += line->lasthaninc;
        line__enterkey(line);
        inp__resetkey(&line->input);
    } else if (keycode == _tpadkey.upline) {
        if (pad->cury > 1) pad->cury--;
    } else if (keycode == _tpadkey.downline) {
        if (pad->cury < pad->height) pad->cury++;
    } else if (keycode == _tpadkey.padhome) {
        line->curp = 0, pad->cury = 1;
        line__setcursormoved(line, true);
    } else if (keycode == _tpadkey.padend) line__padendkey(line);
    else {
        if (_hookhtinypad != NULL) _hookhtinypad(&line_getkey(line), pad);
        keycode = line_getkey(line);
        if (keycode == _tpadkey.quit || keycode == _key.cancel) {
            pad->curx = line->curp + 1;
            line_setkey(line, _key.enter);  /* Quit */
        }
        return false;
    }

    if (line__getcursormoved(line)) pad->curx = line->curp + 1;

    line__changeline(line, pad->cury, pad->curx - 1);

    return false;
}

static void line__enterkey(line_t *line)
{
    int i, curp = line->curp;
    byte *nextline;
    addinfo_t *addinfo = line->addinfo;
    tpadinfo_t *pad = addinfo->tpadinfo;

    if (pad->cury >= pad->height) return;

    if (_insertmode) {
        for (i = pad->height - 1; i > pad->cury; i--)
            memcpy(hgettpadln(pad, i + 1), hgettpadln(pad, i), pad->width);
        nextline = hgettpadln(pad, pad->cury + 1);
        memcpy(nextline, addinfo->curline + curp, pad->width - curp);
        memset(addinfo->curline + curp, _tailfillchar, pad->width - curp);
        memset(nextline + pad->width - curp, _tailfillchar, curp);
        line__putpadline(line, pad->cury, pad->height);
    }

    line->curp = 0;
    pad->cury++;
    line__setcursormoved(line, true);

    line__resetline(line, addinfo->curline);
}

static void line__padendkey(line_t *line)
{
    byte *curline;
    int curp = line->curp;
    tpadinfo_t *pad = ((addinfo_t *)line->addinfo)->tpadinfo;

    for (pad->cury = pad->height; pad->cury >= 1; pad->cury--)
        if (!line__islinetail(hgettpadln(pad, pad->cury), 0, pad->width))
            break;

    if (pad->cury < pad->height) curp = 0, pad->cury++;
    else {
        curline = hgettpadln(pad, pad->cury);
        curp = strlen(curline);
        while (curp > 0 && curline[curp - 1] == _tailfillchar) curp--;
        if (curp >= pad->width)
            curp = ishangul1st(curline, pad->width - 2) ?
                   pad->width - 2 : pad->width - 1;
    }

    line->curp = curp;
    line__setcursormoved(line, true);
}

static void line__mergelines(line_t *line)
{
    byte *nextline;
    int i, curp = line->curp;
    size_t size;
    addinfo_t *addinfo = line->addinfo;
    tpadinfo_t *pad = addinfo->tpadinfo;

    if (pad->cury >= pad->height) return;

    nextline = hgettpadln(pad, pad->cury + 1);

    size = pad->width - curp;
    if (ishangul1st(nextline, size - 1)) {
        memcpy(addinfo->curline + curp, nextline, size - 1);
        memcpy(nextline, nextline + size - 1, curp + 1);
        memset(nextline + curp + 1, _tailfillchar, size - 1);
    } else {
        memcpy(addinfo->curline + curp, nextline, size);
        memcpy(nextline, nextline + size, curp);
        memset(nextline + curp, _tailfillchar, size);
    }

    if (line__islinetail(nextline, 0, pad->width)) {
        for (i = pad->cury + 1; i < pad->height; i++)
            memcpy(hgettpadln(pad, i), hgettpadln(pad, i + 1), pad->width);
        memset(hgettpadln(pad, pad->height), _tailfillchar, pad->width);
    }

    line__putpadline(line, pad->cury, pad->height);
    line__setcursormoved(line, true);

    line__resetline(line, addinfo->curline);
}

static void line__mergelinesback(line_t *line)
{
    tpadinfo_t *pad = ((addinfo_t *)line->addinfo)->tpadinfo;

    if (pad->cury == 1) return;

    line__changeline(line, --pad->cury, line->curp);

    line->curp = strlen(line->str);
    while (line->curp > 0 && line->str[line->curp - 1] == _tailfillchar)
        line->curp--;
    if (line->curp >= line->max) {
        if (ishangul1st(line->str, line->curp - 2)) line->curp--;
        line->curp--;
        line->hdel(line);
    }

    line__mergelines(line);
}

static bool line__moveleft(line_t *line)
{
    byte *curline;
     int nextp;
    tpadinfo_t *pad = ((addinfo_t *)line->addinfo)->tpadinfo;

    if (pad->cury == 1) return false;
    else pad->cury--;

    curline = hgettpadln(pad, pad->cury);
    for (nextp = line->max; nextp > 0; nextp--)
        if (curline[nextp - 1] != _tailfillchar)
            break;
    if (nextp == line->max)
        nextp -= ishangul1st(curline, line->max - 2) ? 2 : 1;

    pad->curx = nextp + 1;
    line__changeline(line, pad->cury, pad->curx - 1);

    return true;
}

static bool line__moveright(line_t *line)
{
    tpadinfo_t *pad = ((addinfo_t *)line->addinfo)->tpadinfo;

    if (pad->cury >= pad->height) return false;

    pad->curx = 1, pad->cury++;
    line__changeline(line, pad->cury, pad->curx - 1);

    return true;
}

static bool line__overbuf(line_t *line, byte *overflowbuf)
{
    int i;
    addinfo_t *addinfo = line->addinfo;
    tpadinfo_t *pad = addinfo->tpadinfo;

    if (!line__moveright(line)) return false;

    for (i = pad->height - 1; i >= pad->cury; i--)
        memcpy(hgettpadln(pad, i + 1), hgettpadln(pad, i), pad->width);
    memset(addinfo->curline, _tailfillchar, pad->width);
    for (i = 0; overflowbuf[i]; i++) addinfo->curline[i] = overflowbuf[i];
    line__putpadline(line, pad->cury - 1, pad->height);

    line->curp = 0, pad->curx = line->curp + 1;
    line->lasthaninc = 0;

    line__resetline(line, addinfo->curline);

    return true;
}

static int line__changeline(line_t *line, int nexty, int nextp)
{
    addinfo_t *addinfo = line->addinfo;
    tpadinfo_t *pad = addinfo->tpadinfo;

    line__closeline(line);

    addinfo->curline = hgettpadln(pad, nexty);

    return line__initline(line, addinfo->curline, x2px(addinfo->x0),
                          y2py(addinfo->y0 + nexty - 1), nextp, pad->width);
}

static void line__putpadline(line_t *line, int start, int end)
{
    int curline;
    addinfo_t *addinfo = line->addinfo;

    for (curline = start; curline <= end; curline++)
        hputsxy(addinfo->x0, addinfo->y0 + curline - 1,
                hgettpadln(addinfo->tpadinfo, curline));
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
    int endpos;
    savenv_t savenv;

    /* Complete Hangul combination if not combined, and remove the cursor */

    line__storenv(&savenv);
    line__getline_c(line, DUMMYXKEY);
    line__restorenv(&savenv);

    /* Adjust the current and the last position */

    endpos = min(strlen(line->str), line->max - 1);
    if (curp < 0) curp = 0;
    if (curp > endpos) curp = endpos;
    if (lastp < 0) lastp = 0;
    if (lastp > endpos) lastp = endpos;
    if (ishangul2nd(line->str, curp)) curp--;
    if (ishangul2nd(line->str, lastp)) lastp--;

    /* Set(move) the current and the last position */

    line->curp = curp;
    line->lastp = lastp;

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

byte *hgettpadln(tpadinfo_t *tpadinfo, int padln)
{
    return (tpadinfo->buffer + (padln - 1) * (tpadinfo->width + 1));
}

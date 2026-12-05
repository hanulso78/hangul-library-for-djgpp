/*
 *      File L_GETLN.C
 *      Get Line (Compact Version)
 *      '91.8.10,16
 *      '92.5.10, 6.20, 9.11
 *      '94.12.6-8,13
 *      '95.4.29, 8.20,25-27, 9.1-5,8,16
 *      '96.1.6, 2.7, 3.18-21,30, 4.1,6,8,23,25
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hancoord.h"
#include "hanerror.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


typedef struct {
    int apx, apy;
    int textjustify;
    char tailfillchar;
} savenv_t;

typedef struct {
    byte *string;
} saveinfo_t;


static void line__ready(line_t *line);
static void line__proc(line_t *line);
static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);
#define line__putline line__putline_
static void line__putline(line_t *line, int pos, bool reprint);

static bool line__prockey(line_t *line);
static bool line__proceditkey(line_t *line);
static void line__moveleft(line_t *line);
static bool line__moveright(line_t *line);

static void line__strhins(line_t *line);
static void line__streins(line_t *line);
static void line__strhdel(line_t *line);

static byte *line__getstr(line_t *line, bool fixcombi);
static void line__setstr(line_t *line, byte *str);
static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


void (*_hookhgetln)(int *keycodep);


line_t *line_getln(byte *string, size_t n)
{
    savenv_t savenv;
    line_t *line;
    saveinfo_t *saveinfo;

    /* Store the environment */

    line__storenv(&savenv);

    /* Allocate memory */

    line = calloc(1, sizeof(line_t));
    if (line == NULL) return line__free(line, &savenv);

    saveinfo = calloc(1, sizeof(saveinfo_t));
    if (saveinfo == NULL) return line__free(line, &savenv);
    line->saveinfo = saveinfo;

    /* Set save information */

    if (_restoreline) {
        saveinfo->string = strdup(string);
        if (saveinfo->string == NULL) return line__free(line, &savenv);
    }

    /* Set information */

    line->str = string;

    line->max = min(n, (hgetmaxpx() - hgetpx() + 1) / _CW->charspace);
    if (line->max == 0 || line->max > hgetmaxax() || n == 0)
        return line__free(line, &savenv);

    line->px0 = hgetpx();
    line->py0 = hgetpy();
    line->curp = _endcursor ? min(strlen(line->str), line->max - 1) : 0;
    if (ishangul2nd(line->str, line->curp)) line->curp--;
    line->lastp = line->curp;

    if (ishangul1st(line->str, line->max - 1))
        line->str[line->max - 1] = '\0';
    line->str[line->max] = '\0';

    line->lasthaninc = 0;

    line->hins = line__strhins;
    line->eins = line__streins;
    line->hdel = line__strhdel;

    line->getstr = line__getstr;
    line->setstr = line__setstr;
    line->putstr = line__putstr;
    line->setcurp = line__setcurp;
    line->getinfo = line__getinfo;
    line->setinfo = line__setinfo;

    /* Output the string and initialize hook vectors */

    line->lastlen = line->max;
    line__putline(line, 0, true);
    line->lastlen = strlen(line->str);

    hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
    if (_allowinitialcall) {
        if (!_hanjamode && _hookhanjamodetoggle != NULL)
            _hookhanjamodetoggle(_hanjamode);
        if (_hookhangulmodetoggle != NULL)
            _hookhangulmodetoggle(_hangulmode);
        if (_hanjamode && _hookhanjamodetoggle != NULL)
            _hookhanjamodetoggle(_hanjamode);
        if (_hookinsertmodetoggle != NULL)
            _hookinsertmodetoggle(_insertmode);
    }
    if (_hookhgetln != NULL) _hookhgetln(NULL);

    /* Ready to input */

    line->isfirst = true;

    inp_init(&line->input);
    line__ready(line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_getln_c(line_t **linep, const xkey_t *xkey)
{
    int endkey;
    savenv_t savenv;
    line_t *line = *linep;

    line__storenv(&savenv);

    hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
    inp_getxch_c(&line->input, xkey);

    while (line_isinput(line)) {
        line__proc(line);
        if (line_isendkey(line)) {
            line__close(linep);
            endkey = line_getkey(line);
            break;
        }
        line__ready(line);

        hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
        inp_getxch_c(&line->input, NULL);
    }

    line__restorenv(&savenv);

    return endkey;
}

static void line__ready(line_t *line)
{
    csr_setbuf(&line->input, line->str + line->curp);
}

static void line__proc(line_t *line)
{
    bool reprint;

    /* Process the key input */

    if (line->isfirst) {
        line->isfirst = false;
        if (_allowfirstdelline &&
            (line__isprint(line) || line_getkind(line) == HANCOMBI1ST)) {
            strset(line->str, '\0');
            line->lastp = line->curp = 0;
        }
    }

    reprint = line__prockey(line);

    /* Update the input field */

    line->lastp = min(line->lastp, line->curp);  /* Because of backspace */
    line__putline(line, line->lastp, reprint);

    /* Set lastp and lastlen */

    line->lastp = line->curp;
    line->lastlen = strlen(line->str);
    if (line->curp == line->lastlen && line_iscombi(line))
        line->lastlen += 2;
}

static void line__close(line_t **linep)
{
    line_t *line = *linep;
    saveinfo_t *saveinfo = line->saveinfo;

    csr_setbuf(&line->input, NULL);

    if (_restoreline) {
        if (line_getkey(line) == _key.cancel) {
            strcpy(line->str, saveinfo->string);
            line__putline(line, 0, true);
        }
    }

    _lastp = line->curp;

    *linep = line__free(line, NULL);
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
    saveinfo_t *saveinfo;

    if (line != NULL) {
        saveinfo = line->saveinfo;
        if (saveinfo != NULL) {
            if (_restoreline && saveinfo->string != NULL)
                free(saveinfo->string);
            free(saveinfo);
        }
    }
    if (line != NULL) free(line);

    if (savenv != NULL) line__restorenv(savenv);

    return NULL;
}

static void line__putline(line_t *line, int pos, bool reprint)
{
    int tailpos;

    if (!reprint) return;

    hputspxy(line->px0 + pos * _CW->charspace, line->py0, line->str + pos);
    tailpos = strlen(line->str);
    while (tailpos < line->lastlen)
        hputspxy(line->px0 + tailpos++ * _CW->charspace, line->py0, " ");
}

static bool line__prockey(line_t *line)
{
    bool reprint = false;
    int keycode = line_getkey(line);

    switch (line_getkind(line)) {
    case HANCOMBI1ST:
        reprint = line_inshanspace(line);
        if (!reprint) inp_init(&line->input);
        break;
    case HANCOMBI:
        break;
    case HANNULL:
        line->hdel(line), line->hdel(line), reprint = true;
        break;
    case HANGUL1ST:
        if (line->curp <= line->max - 2) line->str[line->curp] = keycode;
        break;
    case HANGUL2ND:
        if (line->curp <= line->max - 2) line->str[line->curp + 1] = keycode;
        line->lasthaninc = (line->curp < line->max - 2) ? 2 : 0;
        line->curp += line->lasthaninc;
        return true;
    case ASCII:
        reprint = _isprint(keycode) ? line_fixeng(line, keycode) :
                                      line__proceditkey(line);
        break;
    }

    line->lasthaninc = 0;

    return reprint;
}

static bool line__proceditkey(line_t *line)
{
    byte *s = line->str;
    int keycode = line_getkey(line);

    if (keycode == INSKEY) {
        _insertmode = !_insertmode;
        if (_hookinsertmodetoggle != NULL)
            _hookinsertmodetoggle(_insertmode);
        return false;
    } else if (keycode == _key.cancel || keycode == _key.delline) {
        if (_allowcanceldelline || keycode == _key.delline)
            line->curp = 0, strset(s, '\0');
        return true;
    } else if (keycode == _key.enter) return false;

    line->lastp = line->curp -= line->lasthaninc;

    if (keycode == _key.leftchar)
        return (line__moveleft(line), false);
    else if (keycode == _key.rightchar)
        return (line__moveright(line), false);
    else if (keycode == _key.leftword) {
        while (line->curp > 0 && s[line->curp - 1] == ' ')
            line__moveleft(line);
        while (line->curp > 0 && s[line->curp - 1] != ' ')
            line__moveleft(line);
        return false;
    } else if (keycode == _key.rightword) {
        while (s[line->curp] != ' ') if (!line__moveright(line)) break;
        while (s[line->curp] == ' ') if (!line__moveright(line)) break;
        return false;
    } else if (keycode == _key.linebegin)
        return (line->curp = 0, false);
    else if (keycode == _key.lineend) {
        line->curp = strlen(s);
        if (line->curp >= line->max)
            line->curp = ishangul1st(s, line->max - 2) ?
                         line->max - 2 : line->max - 1;
        return false;
    } else if (keycode == _key.delleft)
        if (line->curp == 0) return false;
        else return (line__moveleft(line), line->hdel(line), true);
    else if (keycode == _key.delchar)
        return (line->hdel(line), true);
    else if (keycode == _key.delword) {
        while (s[line->curp] && s[line->curp] != ' ')
            line->hdel(line);
        while (s[line->curp] == ' ') line->hdel(line);
        return true;
    } else if (keycode == _key.delafter)
        return (strset(s + line->curp, '\0'), true);
    else {
        if (_hookhgetln != NULL) _hookhgetln(&line_getkey(line));
        return false;
    }
}

static void line__moveleft(line_t *line)
{
    if (line->curp > 0)
        if (ishangul1st(line->str, line->curp - 2)) line->curp -= 2;
        else line->curp--;
}

static bool line__moveright(line_t *line)
{
    int lastp = line->curp;

    if (line->str[line->curp])
        if (ishangul1st(line->str, line->curp)) {
            if (line->curp < line->max - 2) line->curp += 2;
        } else if (line->curp < line->max - 1) line->curp++;

    return (line->curp > lastp);
}

static void line__strhins(line_t *line)
{
    strhins(line->str, line->curp, line->max);
}

static void line__streins(line_t *line)
{
    streins(line->str, line->curp, line->max);
}

static void line__strhdel(line_t *line)
{
    strhdel(line->str, line->curp);
}

static byte *line__getstr(line_t *line, bool fixcombi)
{
    if (fixcombi && line_iscombi(line))
        line_getln_c(&line, DUMMYXKEY);

    return line->str;
}

static void line__setstr(line_t *line, byte *str)
{
    int len;
    size_t max = line->max;

    if (line_iscombi(line)) return;

    /* Copy if str is new */

    if (str != line->str) {
        strncpy(line->str, str, max);
        line->lastp = 0;
        csr_reset(&line->input);
    }

    /* Initialize the line and adjust the current position */

    if (ishangul1st(line->str, max - 1)) line->str[max - 1] = '\0';
    line->str[max] = '\0';
    if (line->curp > (len = strlen(line->str)))
        line->curp = min(len, max - 1);

    if (ishangul2nd(line->str, line->curp)) line->curp--;

    /* Ready to input */

    line__ready(line);
}

static void line__putstr(line_t *line, bool putall)
{
    savenv_t savenv;

    line__storenv(&savenv);

    line->lastp = min(line->lastp, line->curp);
    if (putall) {
        line->lastlen = line->max;
        line__putline(line, 0, true);
    } else line__putline(line, line->lastp, true);
    line->lastlen = strlen(line->str);

    line__restorenv(&savenv);
}

static void line__setcurp(line_t *line, int curp, int lastp)
{
    int endpos;

    /* Complete Hangul combination if not combined, and remove the cursor */

    line_getln_c(&line, DUMMYXKEY);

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

    line__ready(line);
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

/*
 *      File L__GETLI.C
 *      Subroutine to Get Line
 *      '90.8.10-11,27-29, 9.2
 *      '91.1.25, 3.23,25-28, 4.5,20-21, 6.10, 8.3-5,10-11,15-18
 *      '92.1.28, 5.10, 6.20, 9.11
 *      '93.4.4
 *      '94.12.7-8,12-13,25-26,28
 *      '95.4.29, 8.27-28,31, 9.1-5,8,16
 *      '96.1.6, 2.7, 3.18,30-31, 4.1,6,8,23
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

#include "extkey.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


#define OFBUF 3  /* The size of the overflow buffer */


static void line__ready(line_t *line);
static void line__proc(line_t *line);
static void line__close(line_t *line);

static void line__fix(line_t *line);

static bool line__proc1st(line_t *line);
static bool line__prockey(line_t *line);
static bool line__proceditkey(line_t *line);
static void line__procboundary(line_t *line);
static bool line__checkoverflow(line_t *line, byte *overflowbuf);

static void line__moveleft(line_t *line);
static bool line__moveright(line_t *line);

static void line__callhookhangulmodetoggle(bool hangulmode);
static void line__callhookhanjamodetoggle(bool hanjamode);
static void line__callhookinsertmodetoggle(bool insertmode);
static bool line__callhookhgetline(line_t *line, int *keycodep);
static bool line__callhooknoeditkey(line_t *line);
static bool line__callhooklinemerge(line_t *line);
static bool line__callhookbacklinemerge(line_t *line);
static void line__callhookleftmove(line_t *line);
static bool line__callhookrightmove(line_t *line);
static bool line__callhookbufover(line_t *line, byte *overflowbuf);

static void line__strhins(line_t *line);
static void line__streins(line_t *line);
static void line__strhdel(line_t *line);

static byte *line__getstr(line_t *line, bool fixcombi);
static void line__setstr(line_t *line, byte *str);


bool (*_hookhgetline)(int *keycodep, byte *string, int *curpp, int *lastpp,
                      size_t n);


/** Reset environment ******************************************************/

void lineinfo__reset(lineinfo_t *lineinfo)
{
    /* Reset information */

    lineinfo->hookputline = line__putline;

    lineinfo->adjustmaxlen = true;
    lineinfo->xbias = 0;

    lineinfo->lineendignoretail = false;
    lineinfo->checkexitkey = true;
    lineinfo->freezeline = false;
    lineinfo->hooknoeditkey = NULL;
    lineinfo->hooklinemerge = NULL;
    lineinfo->hookbacklinemerge = NULL;
    lineinfo->hookleftmove = NULL;
    lineinfo->hookrightmove = NULL;
    lineinfo->hookbufover = NULL;
}

/** Get a line *************************************************************/

int line__getline(line_t *line, byte *string, size_t n)
{
    lineinfo_t *lineinfo = line->lineinfo;

    /* Set information */

    if (line__initline(line, string, hgetpx(), hgetpy(), 0, n) < NOERROR)
        return ERROR;

    line->hins = line__strhins;
    line->eins = line__streins;
    line->hdel = line__strhdel;

    line->getstr = line__getstr;
    line->setstr = line__setstr;

    line->isfirst = true;  /* Set before line output */

    /* Output the string and initialize hook vectors */

    line___putstr(line, true);

    hgotopxy(line->px0 + (line->curp - lineinfo->xbias) * _CW->charspace,
             line->py0);
    if (_allowinitialcall) {
        if (!_hanjamode) line__callhookhanjamodetoggle(_hanjamode);
        line__callhookhangulmodetoggle(_hangulmode);
        if (_hanjamode) line__callhookhanjamodetoggle(_hanjamode);
        line__callhookinsertmodetoggle(_insertmode);
    }
    if (line__callhookhgetline(line, NULL))
        lineinfo->hookputline(line, min(line->lastp, line->curp), true);

    /* Ready to input */

    inp_init(&line->input);
    line__ready(line);

    return NOERROR;
}

void line__getline_c(line_t *line, const xkey_t *xkey)
{
    lineinfo_t *lineinfo = line->lineinfo;

    hgotopxy(line->px0 + (line->curp - lineinfo->xbias) * _CW->charspace,
             line->py0);
    inp_getxch_c(&line->input, xkey);

    while (line_isinput(line)) {
        line__proc(line);
        if (line_isendkey(line)) {
            line__close(line);
            break;
        }
        line__ready(line);

        hgotopxy(line->px0 + (line->curp - lineinfo->xbias) * _CW->charspace,
                 line->py0);
        inp_getxch_c(&line->input, NULL);
    }
}

static void line__ready(line_t *line)
{
    csr_setbuf(&line->input, line->str + line->curp);
}

static void line__proc(line_t *line)
{
    bool reprint, forcereprint = false;
    lineinfo_t *lineinfo = line->lineinfo;

    /* Process the key input */

    if (line->isfirst) {
        line->isfirst = false;
        forcereprint = line__proc1st(line);
    }

    reprint = line__prockey(line);

    /* Update the input field */

    if (!lineinfo->cursormoved && line->curp != line->lastp)
        lineinfo->cursormoved = true;
    lineinfo->hookputline(line, min(line->lastp, line->curp),
                          reprint || forcereprint);

    /* Set lastp and lastlen */

    line->lastp = line->curp;
    line->lastlen = strlen(line->str);
    if (line->curp == line->lastlen) {
        line->lastlen++;
        if (inp_iscombi(&line->input)) line->lastlen++;
    }
}

static void line__close(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    /* Restore the environment */

    csr_setbuf(&line->input, NULL);

    if (line_getkey(line) == _key.cancel && _restoreline &&
        lineinfo->checkexitkey && !lineinfo->freezeline) {
        line__resetline(line, lineinfo->string);
        lineinfo->hookputline(line, 0, true);
        free(line->str);
    } else line__closeline(line);
}

/** Initialize and close hgetline ******************************************/

int line__initline(line_t *line, byte *string, int px0, int py0, int curp,
                   size_t n)
{
    lineinfo_t *lineinfo = line->lineinfo;

    lineinfo->string = string;

    line->str = malloc(n + OFBUF + 1);
    if (line->str == NULL) return ERROR;

    if (!lineinfo->adjustmaxlen) line->max = n;
    else line->max = min(n, (hgetmaxpx() - px0 + 1) / _CW->charspace);
    if (line->max <= 0) {
        free(line->str);
        return ERROR;
    }

    line__resetline(line, lineinfo->string);

    line->px0 = px0;
    line->py0 = py0;
    line->curp = _endcursor ? min(strlen(line->str), line->max - 1) : curp;
    if (ishangul2nd(line->str, line->curp)) line->curp--;
    line->lastp = line->curp;

    line->lastlen = strlen(line->str);
    if (line->curp == line->lastlen) line->lastlen++;
    line->lasthaninc = 0;

    lineinfo->cursormoved = false;

    return NOERROR;
}

void line__closeline(line_t *line)
{
    line__fix(line);
    if (line->str != NULL)
        free(line->str), line->str = NULL;
}

void line__resetline(line_t *line, byte *string)
{
    size_t max = line->max;

    if (ishangul1st(string, max - 1)) string[max - 1] = _tailfillchar;
    string[max] = '\0';
    strcpy(line->str, string);
    line->str[max + OFBUF] = '\0';
}

void line__putline(line_t *line, int pos, bool reprint)
{
    int tailpos;

    if (!reprint) return;

    hputspxy(line->px0 + pos * _CW->charspace, line->py0, line->str + pos);
    tailpos = strlen(line->str);
    while (tailpos < line->lastlen)
        hputspxy(line->px0 + tailpos++ * _CW->charspace, line->py0, " ");
}

static void line__fix(line_t *line)
{
    byte *str = line->str;
    size_t max = line->max;

    if (ishangul1st(str, max - 1)) str[max - 1] = _tailfillchar;
    str[max] = '\0';
    strcpy(((lineinfo_t *)line->lineinfo)->string, str);
}

/** Process key input ******************************************************/

static bool line__proc1st(line_t *line)
{
    bool forcereprint = false;
    lineinfo_t *lineinfo = line->lineinfo;

    forcereprint = line__callhookhgetline(line, &line_getkey(line));

    if (_allowfirstdelline && !lineinfo->freezeline &&
        (line__isprint(line) || line_getkind(line) == HANCOMBI1ST)) {
        strset(line->str, _tailfillchar);
        line->lastp = line->curp = 0;
        forcereprint = true;
    }

    return forcereprint;
}

static bool line__prockey(line_t *line)
{
    bool reprint = false;
    int max0 = line->max;
    int keycode = line_getkey(line);

    line->max += OFBUF;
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
        reprint = true;
        break;
    case ASCII:
        if (_isprint(keycode)) reprint = line_fixeng(line, keycode);
        else line->max -= OFBUF, reprint = line__proceditkey(line);
        break;
    }
    if (line_getkind(line) != HANGUL2ND) line->lasthaninc = 0;
    line->max = max0;
    line__procboundary(line);

    return reprint;
}

static void line__procboundary(line_t *line)
{
    bool overflowed, processed = false;
    byte *str = line->str;
    byte overflowbuf[3];
    size_t max = line->max;

    overflowed = line__checkoverflow(line, overflowbuf);
    if (!overflowed) {
        if (ishangul1st(str, max - 1)) str[max - 1] = _tailfillchar;
        str[max] = '\0';
        return;
    }

    if (_insertmode)
        processed = line__callhookbufover(line, overflowbuf);

    /* If overwrite mode    */
    /*                      */
    /* Case 1:  _| ->  H|G  */
    /* Case 2: HG| -> HG|_  */
    /* Case 3:  _| ->  A|_  */
    /*                      */
    /* HG: Hangul, A: ASCII */

    if (!processed) {
        if (line->curp == max - 1 && inp_iscombi(&line->input)) {
            inp_init(&line->input);  /* Case 1 */
            str[max - 1] = _tailfillchar;
        } else if (line->curp == max)
            if (ishangul1st(str, max - 2))
                line->curp -= 2, line->lasthaninc = 0;  /* Case 2 */
            else line->curp--;  /* Case 3 */
        str[max] = '\0';
    }
}

static bool line__checkoverflow(line_t *line, byte *overflowbuf)
{
    int curp = line->curp;
    size_t max = line->max;

    if (curp >= max - 1 && inp_iscombi(&line->input)) /* Case 1 */
        strcpy(overflowbuf, "  ");
    else if (curp == max)  /* Case 2 & 3 */
        overflowbuf[0] = '\0';
    else return false;  /* Not overflowed */

    return true;
}

/** Process edit keys ******************************************************/

static bool line__proceditkey(line_t *line)
{
    byte *s = line->str;
    int i;
    int keycode = line_getkey(line);
    lineinfo_t *lineinfo = line->lineinfo;

    if (keycode == INSKEY) {
        line__callhookinsertmodetoggle(!_insertmode);
        return false;
    } else if (lineinfo->checkexitkey && keycode == _key.cancel) {
        if (_allowcanceldelline)
            line->curp = 0, strset(line->str, _tailfillchar);
        return true;
    } else if (lineinfo->checkexitkey && keycode == _key.enter)
        return false;

    line->curp -= line->lasthaninc;
    line->lastp = min(line->curp, line->lastp);  /* For _hook... */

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
        while (s[line->curp] != ' ' && s[line->curp + 1]) {
            if (ishangul1st(s, line->curp) && s[line->curp + 2] == '\0')
                break;
            if (!line__moveright(line)) break;
        }
        while (s[line->curp] == ' ' && s[line->curp + 1])
            if (!line__moveright(line)) break;
        return false;
    } else if (keycode == _key.linebegin)
        return (line->curp = 0, false);
    else if (keycode == _key.lineend) {
        line->curp = strlen(s);
        if (lineinfo->lineendignoretail)
            while (line->curp > 0 && s[line->curp - 1] == ' ') line->curp--;
        if (line->curp >= line->max)
            line->curp = ishangul1st(s, line->max - 2) ? line->max - 2 :
                         line->max - 1;
        return false;
    } else if (keycode == _key.delleft)
        if (line->curp == 0) return line__callhookbacklinemerge(line);
        else return (line__moveleft(line), line->hdel(line), true);
    else if (keycode == _key.delchar)
        if (line__islinetail(s, line->curp, line->max))
            return line__callhooklinemerge(line);
        else return (line->hdel(line), true);
    else if (keycode == _key.delword) {
        if (line__islinetail(s, line->curp, line->max))
            return line__callhooklinemerge(line);
        while (s[line->curp] && s[line->curp] != ' ')
            line->hdel(line);
        if (_tailfillchar == ' ') {
            for (i = line->curp; s[i] == ' '; i++) ;
            if (s[i] == '\0') return true;
        }
        while (s[line->curp] == ' ') line->hdel(line);
        return true;
    } else if (keycode == _key.delafter)
        return (strset(s + line->curp, _tailfillchar), true);
    else if (keycode == _key.delline) {
        line->curp = 0, strset(s, _tailfillchar);
        return line__callhooklinemerge(line);
    } else {
        if (lineinfo->hooknoeditkey != NULL)
            return line__callhooknoeditkey(line);
        else {
            line->curp += line->lasthaninc;  /* To sync curp and hwherex() */
            return line__callhookhgetline(line, &line_getkey(line));
        }
    }
}

static void line__moveleft(line_t *line)
{
    int lastp = line->curp;

    if (line->curp > 0)
        if (ishangul1st(line->str, line->curp - 2)) line->curp -= 2;
        else line->curp--;

    if (line->curp == lastp) line__callhookleftmove(line);
}

static bool line__moveright(line_t *line)
{
    int lastp = line->curp;

    if (line->str[line->curp])
        if (ishangul1st(line->str, line->curp)) {
            if (line->curp < line->max - 2) line->curp += 2;
        } else if (line->curp < line->max - 1) line->curp++;

    if (line->curp == lastp) return line__callhookrightmove(line);
    else return (line->curp > lastp);
}

bool line__islinetail(byte *line, int curp, size_t n)
{
    int i;

    if (line[curp] == '\0') return true;
    for (i = curp; line[i] == _tailfillchar; i++) ;

    return (i == n || line[i] == '\0');
}

/** Call hook vectors ******************************************************/

static void line__callhookhangulmodetoggle(bool hangulmode)
{
    _hangulmode = hangulmode;
    if (_hookhangulmodetoggle != NULL) _hookhangulmodetoggle(_hangulmode);
}

static void line__callhookhanjamodetoggle(bool hanjamode)
{
    _hanjamode = hanjamode;
    if (_hookhanjamodetoggle != NULL) _hookhanjamodetoggle(_hanjamode);
}

static void line__callhookinsertmodetoggle(bool insertmode)
{
    _insertmode = insertmode;
    if (_hookinsertmodetoggle != NULL) _hookinsertmodetoggle(_insertmode);
}

static bool line__callhookhgetline(line_t *line, int *keycodep)
{
    bool reprint;
    int endpos;
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hooknoeditkey != NULL) return false;
    if (_hookhgetline == NULL) return false;
    line__fix(line);

    reprint = _hookhgetline(keycodep, line->str, &line->curp, &line->lastp,
                            line->max);

    endpos = min(strlen(line->str), line->max - 1);
    if (line->curp < 0) line->curp = 0;
    if (line->curp > endpos) line->curp = endpos;
    if (line->lastp < 0) line->lastp = 0;
    if (line->lastp > endpos) line->lastp = endpos;
    if (ishangul2nd(line->str, line->curp)) line->curp--;
    if (ishangul2nd(line->str, line->lastp)) line->lastp--;

    return reprint;
}

static bool line__callhooknoeditkey(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hooknoeditkey == NULL) return false;
    line__fix(line);

    return lineinfo->hooknoeditkey(line);
}

static bool line__callhooklinemerge(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hooklinemerge != NULL) {
        line__fix(line),
        lineinfo->hooklinemerge(line);
    }

    return true;
}

static bool line__callhookbacklinemerge(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hookbacklinemerge != NULL) {
        line__fix(line);
        lineinfo->hookbacklinemerge(line);
    }

    return false;
}

static void line__callhookleftmove(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hookleftmove != NULL)
        lineinfo->hookleftmove(line);
}

static bool line__callhookrightmove(line_t *line)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hookrightmove == NULL) return false;

    return lineinfo->hookrightmove(line);
}

static bool line__callhookbufover(line_t *line, byte *overflowbuf)
{
    lineinfo_t *lineinfo = line->lineinfo;

    if (lineinfo->hookbufover == NULL) return false;
    line__fix(line);

    return lineinfo->hookbufover(line, overflowbuf);
}

/** Dedicated string functions *********************************************/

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

/** Direct line manipulation ***********************************************/

static byte *line__getstr(line_t *line, bool fixcombi)
{
    if (fixcombi && line_iscombi(line))
        line_getline_c(&line, DUMMYXKEY);

    line__fix(line);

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
    line->str[max + OFBUF] = '\0';
    if (line->curp > (len = strlen(line->str)))
        line->curp = min(len, max - 1);

    if (ishangul2nd(line->str, line->curp)) line->curp--;

    /* Ready to input */

    line__ready(line);
}

void line___putstr(line_t *line, bool putall)
{
    lineinfo_t *lineinfo = line->lineinfo;

    line->lastp = min(line->lastp, line->curp);
    if (putall) {
        line->lastlen = line->max;
        lineinfo->hookputline(line, 0, true);
    } else lineinfo->hookputline(line, line->lastp, true);
    line->lastlen = strlen(line->str);
    if (line->curp == line->lastlen) line->lastlen++;
}

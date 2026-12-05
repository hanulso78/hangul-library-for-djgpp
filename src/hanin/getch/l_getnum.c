/*
 *      File L_GETNUM.C
 *      Get Numeric Data
 *      '92.1.13-14,19-25, 5.10, 6.20
 *      '93.8.7
 *      '94.5.11, 12.14
 *      '95.4.29, 9.5
 *      '96.1.6, 2.8,18, 3.18,31, 4.6,8,23,25
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <string.h>

#include "ascii.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"
#include "_hanout.h"


typedef struct {
    int apx, apy;
    int textjustify;
} savenv_t;

typedef struct {
    byte *string;
} saveinfo_t;

typedef struct {
    char *string;
    const char *picture;
    bool invaliddefnum;
} addinfo_t;


static void line__ready(line_t *line);
static void line__proc(line_t *line);
static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);
static void line__initstr(line_t *line);
static void line__putnumdata(line_t *line, int pos);

static bool line__proc1st(line_t *line);
static bool line__prockey(line_t *line);
static bool line__procdotmove(line_t *line);
static bool line__proctemplate(line_t *line);
static bool line__proceditkey(line_t *line);
static bool line__procmoveback(line_t *line);
static void line__procbackdotmove(line_t *line);
static void line__postalign(char *dest, char *src, const char *picture,
                            int curp);
static bool line__callhookhgetnumdata(line_t *line, int *keycodep);

static void line__strhins(line_t *line);
static void line__streins(line_t *line);
static void line__strhdel(line_t *line);

static byte *line__getstr(line_t *line, bool fixcombi);
static void line__setstr(line_t *line, byte *str);
static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


bool _numdataleftjustify;  /* = false */
bool _ignoreinvaliddefnum = true;

bool (*_hookhgetnumdata)(int *keycodep, char *string, int *curpp, int *lastpp,
                         size_t n);


/** Get a numeric data ****************************************************/

line_t *line_getnumdata(char *string, const char *picture)
{
    int n;
    savenv_t savenv;
    line_t *line;
    saveinfo_t *saveinfo;
    addinfo_t *addinfo;

    /* Store the environment */

    line__storenv(&savenv);

    /* Allocate memory */

    line = calloc(1, sizeof(line_t));
    if (line == NULL) return line__free(line, &savenv);

    saveinfo = calloc(1, sizeof(saveinfo_t));
    if (saveinfo == NULL) return line__free(line, &savenv);
    line->saveinfo = saveinfo;

    addinfo = calloc(1, sizeof(addinfo_t));
    if (addinfo == NULL) return line__free(line, &savenv);
    line->addinfo = addinfo;

    /* Set save information */

    if (_restoreline) {
        saveinfo->string = strdup(string);
        if (saveinfo->string == NULL) return line__free(line, &savenv);
    }

    /* Set additional information */

    addinfo->string = string;
    addinfo->picture = picture;

    /* Set information */

    line->px0 = hgetpx();
    line->py0 = hgetpy();
    line->hins = line__strhins;
    line->eins = line__streins;
    line->hdel = line__strhdel;
    line->getstr = line__getstr;
    line->setstr = line__setstr;
    line->putstr = line__putstr;
    line->setcurp = line__setcurp;
    line->getinfo = line__getinfo;
    line->setinfo = line__setinfo;

    line->max = n = hchecknumpicture(string, picture);
    if (n == ERROR || n == 0 ||
        hgetpx() + n * _CW->charspace - 1 > hgetmaxpx())
        return line__free(line, &savenv);

    line->str = malloc(line->max + 1);
    if (line->str == NULL) return line__free(line, &savenv);

    addinfo->invaliddefnum = false;
    if (_strcpyleftjustify(line->str, addinfo->string, line->max) == ERROR
        || (line->curp = _numdatalign(line->str, addinfo->picture)) == ERROR) {
        if (!_ignoreinvaliddefnum) return line__free(line, &savenv);
        line__initstr(line);
        addinfo->invaliddefnum = true;
    }
    if (line->curp == line->max) line->curp--;
    line->lastp = line->curp;

    /* Output the string and initialize hook vectors */

    line__putnumdata(line, 0);

    hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
    if (line__callhookhgetnumdata(line, NULL))
        line__putnumdata(line, line->lastp);

    /* Ready to input */

    line->isfirst = true;

    inp_init(&line->input);
    line__ready(line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_getnumdata_c(line_t **linep, const xkey_t *xkey)
{
    int endkey;
    savenv_t savenv;
    line_t *line = *linep;

    line__storenv(&savenv);

    hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
    inp__getxch_c(&line->input, xkey, true, false);  /* English mode */

    while (line_isinput(line)) {
        line__proc(line);
        if (line_isendkey(line)) {
            endkey = line_getkey(line);
            line__close(linep);
            break;
        }
        line__ready(line);

        hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
        inp__getxch_c(&line->input, NULL, true, false);
    }

    line__restorenv(&savenv);

    return endkey;
}

static void line__ready(line_t *line)
{
    /* Set the cursor position */

    csr_setbuf(&line->input, line->str + line->curp);
}

static void line__proc(line_t *line)
{
    bool reprint, forcereprint = false;

    /* Process the key input */

    if (line->isfirst) {
        line->isfirst = false;
        forcereprint = line__proc1st(line);
    }

    reprint = line__prockey(line);

    /* Update the input field */

    line->lastp = min(line->lastp, line->curp);  /* For backspace */
    if (reprint || forcereprint)
        line__putnumdata(line, line->lastp);

    /* Set lastp */

    line->lastp = line->curp;
}

static void line__close(line_t **linep)
{
    line_t *line = *linep;
    saveinfo_t *saveinfo = line->saveinfo;
    addinfo_t *addinfo = line->addinfo;

    csr_setbuf(&line->input, NULL);

    if (_restoreline && line_getkey(line) == _key.cancel)
        if (addinfo->invaliddefnum) line__initstr(line);
        else {
            strcpy(addinfo->string, saveinfo->string);
            _strcpyleftjustify(line->str, addinfo->string, line->max);
            line->curp = _numdatalign(line->str, addinfo->picture);
            if (line->curp == line->max) line->curp--;
        }
    line__postalign(addinfo->string, line->str, addinfo->picture, line->curp);
    line__putnumdata(line, 0);

    _lastp = line->curp;

    *linep = line__free(line, NULL);
}

static void line__storenv(savenv_t *savenv)
{
    savenv->apx = _CW->apx;
    savenv->apy = _CW->apy;
    savenv->textjustify = _CW->textjustify;

    _CW->textjustify = LEFT_TEXT;
}

static void line__restorenv(savenv_t *savenv)
{
    _CW->textjustify = savenv->textjustify;
    _CW->apy = savenv->apy;
    _CW->apx = savenv->apx;
}

static line_t *line__free(line_t *line, savenv_t *savenv)
{
    saveinfo_t *saveinfo;
    addinfo_t *addinfo;

    if (line != NULL) {
        addinfo = line->addinfo;
        if (addinfo != NULL) free(addinfo);
        saveinfo = line->saveinfo;
        if (saveinfo != NULL) {
            if (_restoreline && saveinfo->string != NULL)
                free(saveinfo->string);
            free(saveinfo);
        }
        if (line->str != NULL) free(line->str);
    }
    if (line != NULL) free(line);

    if (savenv != NULL) line__restorenv(savenv);

    return NULL;
}

static void line__initstr(line_t *line)
{
    int i;

    for (i = 0; i < line->max; i++) line->str[i] = ' ';
    line->str[line->max] = '\0';
    line->lastp = line->curp = 0;
}

static void line__putnumdata(line_t *line, int pos)
{
    hputspxy(line->px0 + pos * _CW->charspace, line->py0, line->str + pos);
}

/** Process key input ******************************************************/

static bool line__proc1st(line_t *line)
{
    bool forcereprint = false;

    forcereprint = line__callhookhgetnumdata(line, &line_getkey(line));

    if (line__isprint(line) && _allowfirstdelline)
        line__initstr(line), forcereprint = true;

    return forcereprint;
}

static bool line__prockey(line_t *line)
{
    bool valid;
    int keycode = line_getkey(line);
    addinfo_t *addinfo = line->addinfo;

    if (keycode == '.') return line__procdotmove(line);

    valid = line__proctemplate(line);

    if (!valid) return line__proceditkey(line);

    if (addinfo->picture[line->curp] == '#' && isdigit(keycode))
        line->curp++;
    line->str[line->curp] = keycode;
    if (line->curp < line->max - 1 && addinfo->picture[line->curp] != '.')
        line->curp++;

    if (addinfo->picture[line->curp] == ',') {
        line->str[line->curp] = ',';
        line->curp++;
    }

    return true;
}

static bool line__procdotmove(line_t *line)
{
    int dotpos;
    addinfo_t *addinfo = line->addinfo;

    if (line->curp == 0 || line->curp == 1 && !isdigit(line->str[0]))
        return false;

    dotpos = strcspn(addinfo->picture + line->curp, ".") + line->curp;
    if (addinfo->picture[dotpos] != '.') return false;

    if (addinfo->picture[line->curp] != '.')
        _movedot(line->str, addinfo->picture, line->curp, dotpos);

    line->curp = dotpos;
    line->lastp = 0;
    line->str[line->curp++] = '.';

    return true;
}

static bool line__proctemplate(line_t *line)
{
    bool valid = false;
    int status;
    addinfo_t *addinfo = line->addinfo;

    if (!line__isprint(line)) return false;

    status = iswhat(line_getkey(line), NULL);

    switch (addinfo->picture[line->curp]) {
    case '#':
        if (status & (IS_DIGIT | IS_SPACE | IS_SIGN)) valid = true;
        break;
    case '9':
        if (status & IS_DIGIT) valid = true;
        break;
    }

    return valid;
}

static bool line__proceditkey(line_t *line)
{
    bool reprint = false;
    int keycode = line_getkey(line);

    if (keycode == _key.cancel) {
        if (_allowcanceldelline) line__initstr(line), reprint = true;
    } else if (keycode == _key.delline)
        line__initstr(line), reprint = true;
    else if (keycode == _key.enter) ;
    else if (keycode == _key.delleft) return line__procmoveback(line);
    else reprint = line__callhookhgetnumdata(line, &line_getkey(line));

    return reprint;
}

static bool line__procmoveback(line_t *line)
{
    char *str = line->str;
    addinfo_t *addinfo = line->addinfo;

    if (line->curp == 0) return false;

    if (line->curp == line->max - 1 && str[line->curp] != ' ' &&
        strchr(line->str, '.') == NULL) {
        line__procbackdotmove(line);
        return true;
    }

    if (line->curp < line->max - 1 || str[line->curp] == ' ')
        line->curp--;

    if (str[line->curp] == '.')
        line__procbackdotmove(line);
    else {
        if (line->curp > 0 && str[line->curp] == ',') str[line->curp--] = ' ';
        str[line->curp] = ' ';
        if (line->curp > 0 && addinfo->picture[line->curp - 1] == '#' &&
            str[line->curp - 1] == ' ')
            line->curp--;
    }

    return true;
}

static void line__procbackdotmove(line_t *line)
{
    int dotpos = line->curp, srcpos, destpos;
    addinfo_t *addinfo = line->addinfo;

    srcpos = destpos = 0;

    while (line->str[srcpos] == ' ') srcpos++;

    if (addinfo->picture[0] == '#' && isdigit(line->str[srcpos])) destpos++;

    while (srcpos < dotpos) {
        if (line->str[srcpos] == ',') srcpos++;
        line->str[destpos++] = line->str[srcpos++];
        if (addinfo->picture[destpos] == ',') line->str[destpos++] = ',';
    }

    line->curp = destpos;
    line->lastp = 0;

    while (destpos < dotpos) line->str[destpos++] = ' ';
    line->str[dotpos] = ' ';
}

static void line__postalign(char *dest, char *src, const char *picture,
                            int curp)
{
    char c;
    int srcpos, destpos, dotpos;

    dotpos = strcspn(picture, ".");

    /* Align the source */

    if (curp == 0) ;
    else if (picture[dotpos] == '.') {
        if (strchr(src, '.') == NULL) {
            if (picture[curp] != '.') {
                _movedot(src, picture, curp, dotpos);
                curp = dotpos;
            }
            src[curp++] = '.';
        }
        if (_filltailblankzero) {
            for (srcpos = dotpos; src[srcpos]; srcpos++)
                if (src[srcpos] == ' ') break;
            while (src[srcpos] == ' ') src[srcpos++] = '0';
        }
    } else {
        if (src[curp] != ' ') curp++;  /* For the tail position */
        _movedot(src, picture, curp, dotpos);
    }

    /* Copy the source to the destination with left-justifying */

    for (srcpos = 0; src[srcpos] == ' '; srcpos++) ;
    for (destpos = 0; (c = src[srcpos]) != '\0' && dest[destpos]; srcpos++)
        if (c != ',') dest[destpos++] = c;
    srcpos = destpos;  /* Used for right-jutifying */
    while (dest[destpos]) dest[destpos++] = ' ';

    /* Right-justify the numeric data of the destination */

    if (!_numdataleftjustify) {
        destpos = strlen(dest);
        while (srcpos > 0 && dest[srcpos - 1] == ' ') srcpos--;
        while (srcpos > 0) dest[--destpos] = dest[--srcpos];
        while (destpos > 0) dest[--destpos] = ' ';
    } else if (_cuttail) strcuttail(dest);
}

static bool line__callhookhgetnumdata(line_t *line, int *keycodep)
{
    bool reprint;
    int curp = line->curp;

    if (_hookhgetnumdata == NULL) return false;

    reprint = _hookhgetnumdata(keycodep, line->str, &curp, &line->lastp,
                               line->max);

    if (line->lastp < 0) line->lastp = 0;
    if (line->lastp > line->curp) line->lastp = line->curp;

    return reprint;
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
    byte *str;
    addinfo_t *addinfo = line->addinfo;

    if (fixcombi) {
        line__postalign(addinfo->string, line->str, addinfo->picture,
                        line->curp);
        str = addinfo->string;
    } else str = line->str;

    return str;
}

static void line__setstr(line_t *line, byte *str)
{
    addinfo_t *addinfo = line->addinfo;

    /* Do nothing if str is the same as line->str */

    if (str == line->str) return;

    /* Initialize the line and set the current position */

    if (_strcpyleftjustify(line->str, str, line->max) == ERROR
        || (line->curp = _numdatalign(line->str, addinfo->picture)) == ERROR) {
        line__initstr(line);
        addinfo->invaliddefnum = true;
    }
    if (line->curp == line->max) line->curp--;
    line->lastp = 0;

    /* Ready to input */

    line__ready(line);
}

static void line__putstr(line_t *line, bool putall)
{
    savenv_t savenv;

    line__storenv(&savenv);

    line->lastp = min(line->lastp, line->curp);
    if (putall) line__putnumdata(line, 0);
    else line__putnumdata(line, line->lastp);

    line__restorenv(&savenv);
}

static void line__setcurp(line_t *line, int curp, int lastp)
{
    line = line;
    curp = curp;

    if (lastp < 0) lastp = 0;
    if (lastp > line->curp) lastp = line->curp;
    line->lastp = lastp;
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

/*
 *      File L_GETDAT.C
 *      Get Line Input with Picture
 *      '91.1.11-14,22-23,25, 3.28,30, 4.5-6,20-21, 6.10, 8.26, 9.1
 *      '92.1.22, 5.10,23, 6.20, 9.11
 *      '94.12.7,12-14
 *      '95.4.29, 9.2-5,8,16, 10.7
 *      '96.1.6, 2.6-9,18, 3.18,30-31, 4.6,8, 4.23,25, 5.4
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
    int apx, apy;
    int textjustify;
} savenv_t;

typedef struct {
    byte *string;
} saveinfo_t;

typedef struct {
    byte *picture;
    int p0;
    bool fixmode;
    bool hangulmode;
    byte cursor[2];
} addinfo_t;


static void line__ready(line_t *line);
static void line__proc(line_t *line);
static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);
static void line__initstr(line_t *line);
static void line__putdata(line_t *line, int pos);

static bool line__proc1st(line_t *line);
static bool line__prockey(line_t *line);
static bool line__proctemplate(line_t *line);

static bool line__proceditkey(line_t *line);
static bool line__moveleft(line_t *line);
static bool line__moveright(line_t *line);

static bool line__isinfield(line_t *line, int pos);
static int line__gettempltmod(line_t *line, int pos);
static bool line__istailpos(line_t *line, int pos);
static bool line__callhookhgetdata(line_t *line, int *keycodep);

static void line__strhins(line_t *line);
static void line__streins(line_t *line);
static void line__strhdel(line_t *line);
static void line__strins(byte *dest, int pos, size_t fieldwid,
                         const byte *src);
static void line__strndel(line_t *line, size_t n);

static byte *line__getstr(line_t *line, bool fixcombi);
static void line__setstr(line_t *line, byte *str);
static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


bool _confirm = true;
byte _passwordmask = '*';

static input_t _datainput = {
    {NUL, 0, 0}, ASCII, {NUL, 0, 0}, ASCII, {H1_FC, H2_FC, H3_FC},
};

bool (*_hookhgetdata)(int *keycodep, byte *string, int *curpp, int *lastpp,
                      size_t n);
bool (*_hooktemplate)(int *keycodep, int status, char picture);

static byte _templtsym[] = "@@@@@@*!#9AaCcEeFfHhKkLlNnPpVvXxYy";
static byte _templtmod[] = "BBBBBBEBEEEEBBEEEEHHHHEEEEEEEEBBEE";


/** Get a line with a picture **********************************************/

line_t *line_getdata(byte *string, const byte *picture)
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

    addinfo->picture = strdup(picture);
    if (addinfo->picture == NULL) return line__free(line, &savenv);
    for (addinfo->p0 = 0; addinfo->picture[addinfo->p0]; addinfo->p0++)
        if (line__isinfield(line, addinfo->p0)) break;

    /* Set information */

    line->str = string;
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

    n = strlen(addinfo->picture);
    line->max = min(n, (hgetmaxpx() - hgetpx() + 1) / _CW->charspace);
    if (line->max == 0 || line->max > hgetmaxax() || n == 0 ||
        addinfo->p0 == n) return line__free(line, &savenv);

    if (ishangul1st(line->str, line->max - 1))
        line->str[line->max - 1] = ' ';
    if (ishangul1st(addinfo->picture, line->max - 1))
        addinfo->picture[line->max - 1] = ' ';
    line->str[line->max] = addinfo->picture[line->max] = '\0';

    if (_endcursor) {
        line->curp = ishangul1st(line->str, line->max - 2) ?
                     line->max - 2 : line->max - 1;
        if (!line__isinfield(line, line->curp))
            line__moveleft(line);  /* If over, Quit */
        while (line->str[line->curp] == ' ')
            if (!line__moveleft(line)) break;
        while (line->str[line->curp] != ' ')
            if (!line__moveright(line)) break;
    } else line->curp = addinfo->p0;
    line->lastp = line->curp;

    line__initstr(line);

    /* Output the string and initialize hook vectors */

    line__putdata(line, 0);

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
    if (line__callhookhgetdata(line, NULL)) {
        line->lastp = min(line->lastp, line->curp);
        line__putdata(line, line->lastp);
    }

    /* Ready to input */

    line->isfirst = true;

    if (_confirm) inp_init(&line->input);
    else line->input = _datainput;
    line__ready(line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_getdata_c(line_t **linep, const xkey_t *xkey)
{
    int endkey;
    savenv_t savenv;
    line_t *line = *linep;
    addinfo_t *addinfo = line->addinfo;

    line__storenv(&savenv);

    hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
    inp__getxch_c(&line->input, xkey, addinfo->fixmode, addinfo->hangulmode);

    while (line_isinput(line)) {
        line__proc(line);
        if (line_isendkey(line)) {
            endkey = line_getkey(line);
            line__close(linep);
            break;
        }
        line__ready(line);

        hgotopxy(line->px0 + line->curp * _CW->charspace, line->py0);
        inp__getxch_c(&line->input, NULL, addinfo->fixmode,
                      addinfo->hangulmode);
    }

    line__restorenv(&savenv);

    return endkey;
}

static void line__ready(line_t *line)
{
    byte *s = line->str, picture, *cursor;
    int curp = line->curp;
    addinfo_t *addinfo = line->addinfo;

    /* Determine hangulmode */

    switch (line__gettempltmod(line, curp)) {
    default:
    case 'B':
        addinfo->fixmode = false;
        addinfo->hangulmode = false;
        break;
    case 'H':
        addinfo->fixmode = true;
        addinfo->hangulmode = true;
        break;
    case 'E':
        addinfo->fixmode = true;
        addinfo->hangulmode = false;
        break;
    }

    /* Set the cursor position */

    picture = toupper(addinfo->picture[curp]);
    cursor = addinfo->cursor;
    if (picture == 'P' && s[curp] != ' ')
        cursor[0] = _passwordmask, cursor[1] = '\0';
    else cursor[0] = s[curp], cursor[1] = s[curp + 1];

    csr_setbuf(&line->input, cursor);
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
        line__putdata(line, line->lastp);

    /* Set lastp */

    line->lastp = line->curp;
}

static void line__close(line_t **linep)
{
    line_t *line = *linep;
    saveinfo_t *saveinfo = line->saveinfo;

    csr_setbuf(&line->input, NULL);

    if (!_confirm) _datainput = line->input;

    if (_restoreline && line_getkey(line) == _key.cancel) {
        strcpy(line->str, saveinfo->string);
        line__putdata(line, 0);
    }
    if (_cuttail) strcuttail(line->str);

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
        if (addinfo != NULL) {
            if (addinfo->picture != NULL) free(addinfo->picture);
            free(addinfo);
        }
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

static void line__initstr(line_t *line)
{
    int i;
    int slen, fmtlen;
    addinfo_t *addinfo = line->addinfo;

    slen = strlen(line->str);
    fmtlen = strlen(addinfo->picture);
    if (slen < fmtlen) {
        memset(line->str + slen, ' ', fmtlen - slen);
        if (ishangul1st(line->str, fmtlen - 1))
            line->str[fmtlen - 1] = ' ';
        line->str[fmtlen] = '\0';
    }

    for (i = 0; addinfo->picture[i]; i++)
        if (!line__isinfield(line, i)) {
            if (ishangul1st(line->str, i - 1)) line->str[i - 1] = ' ';
            line->str[i] = addinfo->picture[i];
            if (line->str[i] >= 128 && addinfo->picture[++i])
                line->str[i] = addinfo->picture[i];
            if (ishangul2nd(line->str, i + 1)) line->str[i + 1] = ' ';
        }
}

static void line__putdata(line_t *line, int pos)
{
    byte *s = line->str + pos, picture;
    int i, c, px = line->px0 + pos * _CW->charspace, py = line->py0;
    addinfo_t *addinfo = line->addinfo;

    for (i = 0; (c = s[i]) != '\0'; i++) {
        if (c >= 128) {
            if (s[++i] == '\0') break;
            _hputchpxy(c, s[i], px, py);
            px += _CW->charspace * 2;
        } else {
            picture = toupper(addinfo->picture[pos + i]);
            if (picture == 'P' && c != ' ') c = _passwordmask;
            _eputchpxy(c, px, py);
            px += _CW->charspace;
        }
    }
}

/** Process key input ******************************************************/

static bool line__proc1st(line_t *line)
{
    bool forcereprint = false;
    addinfo_t *addinfo = line->addinfo;

    forcereprint = line__callhookhgetdata(line, &line_getkey(line));

    if (_allowfirstdelline && addinfo->picture[line->curp] != '*' &&
        (line__isprint(line) || line_getkind(line) == HANCOMBI1ST)) {
        line->curp = addinfo->p0;
        line->lastp = min(line->curp, line->lastp);
        line->str[0] = '\0';
        line__initstr(line);
        forcereprint = true;
    }

    return forcereprint;
}

static bool line__prockey(line_t *line)
{
    bool reprint = false;
    bool valid;
    int lastp = line->curp;
    int keycode = line_getkey(line);

    switch (line_getkind(line)) {
    case HANCOMBI1ST:
        for (; ; ) {
            if (line__gettempltmod(line, line->curp) == 'E') {
                inp_init(&line->input);  /* If English-only field */
                break;
            }
            if (line__isinfield(line, line->curp + 1)) {
                reprint = line_inshanspace(line);  /* Always true */
                break;
            }
            if (!line__moveright(line)) {  /* If over, Quit */
                if (_confirm) inp_init(&line->input);
                break;
            }
        }
        if (line_getkey(line) == _key.enter)  /* If quit, push key */
            inp__pushkey(&line->input, NUL, HANCOMBI1ST);
        break;
    case HANCOMBI:
        break;
    case HANNULL:
        line->hdel(line), line->hdel(line), reprint = true;
        break;
    case HANGUL1ST:
        line->str[line->curp] = keycode;
        break;
    case HANGUL2ND:
        line->str[line->curp + 1] = keycode;
        line->curp += line->lasthaninc = 2;
        if (!line__isinfield(line, line->curp))
            if (!line__moveright(line))
                line->lasthaninc = 0;  /* If over, Quit */
        reprint = true;
        break;
    case ASCII:
        if (!_isprint(keycode))
            reprint = line__proceditkey(line);
        else {
            valid = line__proctemplate(line);
            if (valid) {
                reprint = line_fixeng(line, line_getkey(line));
                if (!_confirm && line->curp == lastp)
                    line_setkey(line, _key.enter);  /* Quit */
                else if (!line__isinfield(line, line->curp))
                    line__moveright(line);  /* If over, Quit */
            }
        }
        break;
    }
    if (line_getkind(line) != HANGUL2ND) line->lasthaninc = 0;

    return reprint;
}

/** Process templates ******************************************************/

static bool line__proctemplate(line_t *line)
{
    bool valid = false;
    char picture;
    int keycode = line_getkey(line);
    int status, c;
    addinfo_t *addinfo = line->addinfo;

    status = iswhat(keycode, NULL);
    c = toupper(keycode);

    picture = toupper(addinfo->picture[line->curp]);
    switch (picture) {
    case '*':  /* Input prohibited */
        break;
    case '#':  /* Numbers only */
        if (status & (IS_DIGIT | IS_SPACE | IS_SIGN)) valid = true;
        break;
    case '9':  /* Digits only */
        if (status & IS_DIGIT) valid = true;
        break;
    case 'A':  /* Alphabet only */
        if (status & IS_ALPHA) valid = true;
        break;
    case 'C':  /* Hangul/English mode, Hangul and alphabet only */
        if (status & IS_ALPHA) valid = true;
        break;
    case 'E':  /* English mode, No Hangul */
        valid = true;
        break;
    case 'F':  /* Fixed point numbers only */
        if (status & (IS_DIGIT | IS_SPACE | IS_SIGN) || c == '.')
            valid = true;
        break;
    case 'H':  /* Hangul mode, Hangul only */
        valid = false;
        break;
    case 'K':  /* Hangul mode, No English */
        valid = true;
        break;
    case 'L':  /* True or false only */
        if (c == 'T' || c == 'F') valid = true;
        break;
    case 'N':  /* Alphanumeric only */
        if (status & (IS_ALPHA | IS_DIGIT)) valid = true;
        break;
    case 'P':  /* Password, alphanumeric only */
        if (status & (IS_ALPHA | IS_DIGIT)) valid = true;
        break;
    case 'V':  /* Characters to describe values only */
        if (status & (IS_DIGIT | IS_SPACE | IS_SIGN) || c == ',' || c == '.')
            valid = true;
        break;
    case '!':  /* All characters, convert lowercase to uppercase */
        line_setkey(line, c);
        valid = true;
        break;
    case 'X':  /* All characters */
        valid = true;
        break;
    case 'Y':  /* Yes or no only */
        if (c == 'Y' || c == 'N') valid = true;
        break;
    default:
        if (_hooktemplate != NULL)
            valid = _hooktemplate(&line_getkey(line), status, picture);
        break;
    }

    return valid;
}

/** Process edit keys ******************************************************/

static bool line__proceditkey(line_t *line)
{
    byte *s = line->str;
    int xpos, max, lastcurp = line->curp;
    int keycode = line_getkey(line);
    size_t fieldwid;
    addinfo_t *addinfo = line->addinfo;

    if (addinfo->picture[line->curp] == '*')
        if (keycode == _key.delleft || keycode == _key.delchar ||
            keycode == _key.delword || keycode == _key.delafter ||
            keycode == _key.delline) {
            inp_init(&line->input);
            return false;
        }

    if (keycode == INSKEY) {
        _insertmode = !_insertmode;
        if (_hookinsertmodetoggle != NULL)
            _hookinsertmodetoggle(_insertmode);
        return false;
    } else if (keycode == _key.cancel || keycode == _key.delline) {
        if (_allowcanceldelline || keycode == _key.delline) {
            line->curp = addinfo->p0;
            s[0] = '\0';
            line__initstr(line);
        }
        return true;
    } else if (keycode == _key.enter) return false;

    if (line->lasthaninc > 0)
        line__moveleft(line), line->lastp = min(line->curp, line->curp);

    if (keycode == _key.leftchar)
        return (line__moveleft(line), false);  /* If over, Quit */
    else if (keycode == _key.rightchar)
        return (line__moveright(line), false);  /* If over, Quit */
    else if (keycode == _key.leftword) {
        do line__moveleft(line);  /* If over, Quit */
        while (line->curp > addinfo->p0 &&
               line__isinfield(line, line->curp - 1) &&
               !(s[line->curp] != ' ' &&
               s[line->curp - 1] == ' '));
        return false;
    } else if (keycode == _key.rightword) {
        do if (!line__moveright(line)) break;  /* If over, Quit */
        while (line->curp > addinfo->p0 &&
               line__isinfield(line, line->curp - 1) &&
               !(s[line->curp] != ' ' &&
               s[line->curp - 1] == ' '));
        return false;
    } else if (keycode == _key.linebegin)
        return (line->curp = addinfo->p0, false);
    else if (keycode == _key.lineend) {
        line->curp = ishangul1st(s, line->max - 2) ?
                     line->max - 2 : line->max - 1;
        if (!line__isinfield(line, line->curp))
            line__moveleft(line);  /* If over, Quit */
        while (s[line->curp] == ' ')
            if (!line__moveleft(line)) break;
        while (s[line->curp] != ' ')
            if (!line__moveright(line)) break;
        return false;
    } if (keycode == _key.delleft)
        if (line->curp == addinfo->p0) {
            if (!_confirm) line_setkey(line, _key.enter);  /* Quit */
            return false;
        } else {
            if (s[line->curp] == ' ' || !line__istailpos(line, line->curp))
                line__moveleft(line);
            line->hdel(line);
            return true;
        }
    else if (keycode == _key.delchar)
        return (line->hdel(line), true);
    else if (keycode == _key.delword) {
        while (s[line->curp] != ' ') line->hdel(line);
        xpos = line->curp;
        max = strspn(addinfo->picture + xpos, _templtsym) + xpos;
        while (s[xpos] == ' ' && xpos < max) xpos++;
        if (xpos < max)
            while (s[line->curp] == ' ')
                line->hdel(line);
        return true;
    } else if (keycode == _key.delafter) {
        fieldwid = strspn(addinfo->picture + line->curp, _templtsym);
        memset(s + line->curp, ' ', fieldwid);
        return true;
    } else if (keycode == _key.leftfield) {
        do line__moveleft(line);  /* If over, Quit */
        while (line->curp > addinfo->p0 &&
               line__isinfield(line, line->curp - 1));
        return false;
    } else if (keycode == _key.rightfield) {
        do if (!line__moveright(line)) break;  /* If over, Quit */
        while (line->curp > addinfo->p0 &&
               line__isinfield(line, line->curp - 1));
        return false;
    } else {
        line->curp = lastcurp;  /* To sync curp and hwherex() */
        return line__callhookhgetdata(line, &line_getkey(line));
    }
}

static bool line__moveleft(line_t *line)
{
    int lastp = line->curp, tempp;
    addinfo_t *addinfo = line->addinfo;

    do {
        tempp = line->curp;
        if (ishangul1st(line->str, line->curp - 2)) line->curp -= 2;
        else if (line->curp > addinfo->p0) line->curp--;
        else if (!_confirm) line_setkey(line, _key.enter);  /* Quit */
    } while (line->curp < tempp && !line__isinfield(line, line->curp));

    if (!line__isinfield(line, line->curp)) line__moveright(line);

    return (line->curp < lastp);
}

static bool line__moveright(line_t *line)
{
    int lastp = line->curp, tempp;

    do {
        tempp = line->curp;
        if (ishangul1st(line->str, line->curp)) {
            if (line->curp < line->max - 2) line->curp += 2;
        } else if (line->curp < line->max - 1) line->curp++;
        else if (!_confirm) line_setkey(line, _key.enter);  /* Quit */
    } while (line->curp > tempp && !line__isinfield(line, line->curp));

    if (!line__isinfield(line, line->curp)) line__moveleft(line);

    return (line->curp > lastp);
}

static bool line__isinfield(line_t *line, int pos)
{
    addinfo_t *addinfo = line->addinfo;

    if (addinfo->picture[pos] == '\0') return false;
    if (ishangul2nd(addinfo->picture, pos)) return false;

    return (strchr(_templtsym, addinfo->picture[pos]) != NULL);
}

static int line__gettempltmod(line_t *line, int pos)
{
    byte *sympos;
    addinfo_t *addinfo = line->addinfo;

    if (pos >= line->max) return NUL;
    if (ishangul2nd(addinfo->picture, pos)) return NUL;

    sympos = strchr(_templtsym, addinfo->picture[pos]);
    if (sympos == NULL) return NUL;

    return _templtmod[(int)(sympos - _templtsym)];
}

static bool line__istailpos(line_t *line, int pos)
{
    addinfo_t *addinfo = line->addinfo;

    if (pos == line->max - 1) return true;

    if (ishangul1st(line->str, pos)) pos += 2;
    else pos++;

    while (pos < line->max) {
        if (addinfo->picture[pos] > 128) pos += 2;
        else if (strchr(_templtsym, addinfo->picture[pos++]) != NULL)
            return false;
    }

    return true;
}


static bool line__callhookhgetdata(line_t *line, int *keycodep)
{
    bool reprint;

    if (_hookhgetdata == NULL) return false;

    reprint = _hookhgetdata(keycodep, line->str, &line->curp, &line->lastp,
                            line->max);

    if (line->curp < 0) line->curp = 0;
    if (line->curp >= line->max) line->curp = line->max - 1;
    if (line->lastp < 0) line->lastp = 0;
    if (line->lastp >= line->max) line->lastp = line->max - 1;
    if (ishangul2nd(line->str, line->curp)) line->curp--;
    if (ishangul2nd(line->str, line->lastp)) line->lastp--;
    if (!line__isinfield(line, line->curp)) line__moveright(line);

    return reprint;
}

/** Dedicated string functions *********************************************/

static void line__strhins(line_t *line)
{
    byte *s = line->str;
    int pos = line->curp;
    size_t fieldwid;
    addinfo_t *addinfo = line->addinfo;

    fieldwid = strspn(addinfo->picture + pos, _templtsym);
    if (fieldwid == 0) return;

    if (ishangul1st(s, pos + fieldwid - 3)) s[pos + fieldwid - 3] = ' ';
    line__strins(s, pos, fieldwid, "  ");
}

static void line__streins(line_t *line)
{
    byte *s = line->str;
    int pos = line->curp;
    size_t fieldwid;
    addinfo_t *addinfo = line->addinfo;

    fieldwid = strspn(addinfo->picture + pos, _templtsym);
    if (fieldwid == 0) return;

    if (ishangul1st(s, pos + fieldwid - 2)) s[pos + fieldwid - 2] = ' ';
    line__strins(s, pos, fieldwid, " ");
}

static void line__strhdel(line_t *line)
{
    if (ishangul1st(line->str, line->curp)) line__strndel(line, 2);
    else line__strndel(line, 1);
}

static void line__strins(byte *dest, int pos, size_t fieldwid,
                         const byte *src)
{
    int i, srclen;

    srclen = strlen(src);
    for (i = pos + fieldwid - srclen - 1; i >= pos; i--)
        dest[i + srclen] = dest[i];
    memcpy(dest + pos, src, srclen);
}

static void line__strndel(line_t *line, size_t n)
{
    byte *s = line->str;
    int pos = line->curp;
    int size;
    size_t fieldwid;
    addinfo_t *addinfo = line->addinfo;

    fieldwid = strspn(addinfo->picture + pos, _templtsym);
    size = fieldwid - n;
    if (size < 0) return;
    if (size > 0) memcpy(s + pos, s + pos + n, size);
    if (size >= 0) memset(s + pos + size, ' ', n);
}

/** Direct line manipulation ***********************************************/

static byte *line__getstr(line_t *line, bool fixcombi)
{
    if (fixcombi && line_iscombi(line))
        line_getdata_c(&line, DUMMYXKEY);

    return line->str;
}

static void line__setstr(line_t *line, byte *str)
{
    if (line_iscombi(line)) return;

    /* Copy if str is new */

    if (str != line->str) {
        strncpy(line->str, str, line->max);
        line->lastp = 0;
        csr_reset(&line->input);
    }

    /* Initialize the line and adjust the current position */

    line__initstr(line);
    if (ishangul2nd(line->str, line->curp)) line->curp--;
    if (!line__isinfield(line, line->curp)) line__moveright(line);

    /* Ready to input */

    line__ready(line);
}

static void line__putstr(line_t *line, bool putall)
{
    savenv_t savenv;

    line__storenv(&savenv);

    line->lastp = min(line->lastp, line->curp);
    if (putall) line__putdata(line, 0);
    else line__putdata(line, line->lastp);

    line__restorenv(&savenv);
}

static void line__setcurp(line_t *line, int curp, int lastp)
{
    int endpos;

    /* Complete Hangul combination if not combined, and remove the cursor */

    line_getdata_c(&line, DUMMYXKEY);

    /* Adjust the current and the last position */

    endpos = line->max - 1;
    if (curp < 0) curp = 0;
    if (curp > endpos) curp = endpos;
    if (lastp < 0) lastp = 0;
    if (lastp > endpos) lastp = endpos;
    if (ishangul2nd(line->str, curp)) curp--;
    if (ishangul2nd(line->str, lastp)) lastp--;

    /* Set(move) the current and the last position */

    line->curp = curp;
    line->lastp = lastp;

    /* Check if curp is not in the field */

    if (!line__isinfield(line, curp)) line__moveright(line);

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

/** Set/get user-specified pictures ****************************************/

int hsetusertemplate(int id, char picture, char hangulmode)
{
    if (id < 0 || id >= strlen(_templtsym)) return ERROR;
    if (strchr("BbHhEe", hangulmode) == NULL) return ERROR;

    _templtsym[id] = picture;
    _templtmod[id] = hangulmode;

    return NOERROR;
}

int hgetusertemplate(int id, char *picture, char *hangulmode)
{
    if (id < 0 || id >= strlen(_templtsym)) return ERROR;

    *picture = _templtsym[id];
    *hangulmode = _templtmod[id];

    return NOERROR;
}

/*
 *      File L_GETLIN.C
 *      Get Line
 *      '95.9.1-3
 *      '96.1.6, 2.8, 4.6,23,25
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <stdlib.h>
#include <string.h>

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


static void line__close(line_t **linep);
static void line__storenv(savenv_t *savenv);
static void line__restorenv(savenv_t *savenv);
static line_t *line__free(line_t *line, savenv_t *savenv);

static void line__putstr(line_t *line, bool putall);
static void line__setcurp(line_t *line, int curp, int lastp);
static void line__getinfo(line_t *line, void *info);
static void line__setinfo(line_t *line, void *info);


line_t *line_getline(byte *string, size_t n)
{
    int errcode;
    savenv_t savenv;
    line_t *line;
    lineinfo_t *lineinfo;

    /* Store the environment */

    line__storenv(&savenv);

    /* Allocate memory */

    line = calloc(1, sizeof(line_t));
    if (line == NULL) return line__free(line, &savenv);

    lineinfo = calloc(1, sizeof(lineinfo_t));
    if (lineinfo == NULL) line__free(line, &savenv);
    line->lineinfo = lineinfo;

    /* Set line information */

    lineinfo__reset(lineinfo);

    /* Set information */

    line->setcurp = line__setcurp;
    line->getinfo = line__getinfo;
    line->setinfo = line__setinfo;
    line->putstr = line__putstr;

    /* Get a line */

    errcode = line__getline(line, string, n);
    if (errcode < NOERROR) line__close(&line);

    /* Restore the environment */

    line__restorenv(&savenv);

    return line;
}

int line_getline_c(line_t **linep, const xkey_t *xkey)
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

    if (line != NULL) {
        lineinfo = line->lineinfo;
        if (lineinfo != NULL) free(lineinfo);
    }
    if (line != NULL) free(line);

    if (savenv != NULL) line__restorenv(savenv);

    return NULL;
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

    /* Complete Hangul combination if not combined, and remove the cursor */

    line_getline_c(&line, DUMMYXKEY);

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

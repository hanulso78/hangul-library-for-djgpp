/*
 *      File HGETLS.C
 *      Get Long String
 *      '91.6.14-15,30, 7.1,8-9
 *      '92.4.23-24, 5.10, 6.20
 *      '94.12.16-17
 *      '95.9.1-2,5,16
 *      '96.1.6, 2.8
 *      '97.6.1
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"
#include "_hanout.h"


#define NOFEED 0
#define NORMALFEED 1
#define BLANKFEED 2


typedef struct {
    byte newline[64];  /* Maximum 64 lines */
} addinfo_t;


static void line__proc(line_t *line);
static void line__proceditkey(line_t *line);
static void line__backspace(line_t *line);
static void line__putch(line_t *line);


void (*_hookhgetls)(int *keycodep);

static addinfo_t _buf;


/** Get a long string ******************************************************/

byte *hgetls(byte *string)
{
    xkey_t xkey;
    line_t line;

    /* Set information */

    line.str = string;
    line.str[0] = '\0';
    line.px0 = hgetpx();
    line.py0 = hgetpy();
    line.curp = 0;
    inp_init(&line.input);

    _buf.newline[0] = NOFEED;

    /* Reset hputch */

    hputch(-1);

    /* Get a long line */

    do {
        do {
            getxkey(&xkey);
            inp_getxch_c(&line.input, &xkey);
        } while (!inp_isinput(&line.input));

        line__proc(&line);
    } while (!line_isendkey(&line));

    return line.str;
}

static void line__proc(line_t *line)
{
    bool isover = hgetpx() + _CW->charspace * 4 > hgetmaxpx() &&
                  hgetpy() + _CW->linespace > hgetmaxpy();
    byte *str = line->str;
    int keycode = line_getkey(line);

    switch (line_getkind(line)) {
    case HANGUL1ST:
        if (!isover) str[line->curp++] = keycode, line__putch(line);
        break;
    case HANGUL2ND:
        if (!isover) str[line->curp++] = keycode, str[line->curp] = '\0';
        else inp_setkeykind(&line->input, NUL, HANNULL);
    case HANNULL:
        line__putch(line);
        break;
    case ASCII:
        if (!_isprint(keycode)) line__proceditkey(line);
        else if (!isover) {
            str[line->curp++] = keycode, line->str[line->curp] = '\0';
            line__putch(line);
        }
        break;
    }
}

static void line__proceditkey(line_t *line)
{
    byte *s = line->str;
    int keycode = line_getkey(line);

    if (keycode == _key.enter) hputch('\n');
    else if (keycode == _key.cancel) {
        while (line->curp > 0) line__backspace(line), line->curp--;
        line->str[0] = '\0';
    } else if (keycode == _key.delleft && line->curp > 0) {
        if (ishangul1st(s, line->curp - 2))
            line__backspace(line), line->curp--;
        line__backspace(line), line->curp--;
        line->str[line->curp] = '\0';
    } else if (_hookhgets != NULL) _hookhgetls(&line_getkey(line));
}

static void line__putch(line_t *line)
{
    bool saveallowhan1stcursormove;
    int lastpy = hgetpy(), offsety;
    int c = line_getkey(line);

    saveallowhan1stcursormove = _allowhan1stcursormove;
    _allowhan1stcursormove = false;

    offsety = (lastpy - line->py0) / _CW->linespace;

    switch (line_getkind(line)) {
    case HANGUL1ST:
        hputch(c);
        break;
    case HANGUL2ND:
        if (hgetpx() + _CW->charspace > hgetmaxpx()) {
            _buf.newline[offsety] = BLANKFEED;
            hputch(c);
        } else {
            hputch(c);
            _buf.newline[offsety] = (hgetpy() > lastpy) ? NORMALFEED : NOFEED;
        }
        break;
    case HANNULL:
        if (hgetpx() + _CW->charspace > hgetmaxpx()) {
            _buf.newline[offsety] = BLANKFEED;
            hputch('\n');
        }
        hputch(' '), hputch(' '), hputch('\b'), hputch('\b');
        break;
    case ASCII:
        hputch(c);
        _buf.newline[offsety] = (hgetpy() > lastpy) ? NORMALFEED : NOFEED;
        break;
    }

    _allowhan1stcursormove = saveallowhan1stcursormove;
}

static void line__backspace(line_t *line)
{
    bool saveclearblank;
    volatile int offsety;

    offsety = (hgetpy() - line->py0) / _CW->linespace;
    if (hgetpx() - _CW->charspace >= 0) hputch('\b');
    else {
        if (_buf.newline[offsety - 1] == BLANKFEED) {
            saveclearblank = _clearblank;
            _clearblank = false;
            hputch('\b');
            _clearblank = saveclearblank;
        }
        hputch('\b');
    }
}

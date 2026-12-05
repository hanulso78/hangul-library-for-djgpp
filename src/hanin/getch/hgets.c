/*
 *      File HGETS.C
 *      Get String
 *      '91.6.30-7.1
 *      '92.4.23-24, 5.10
 *      '94.12.16
 *      '95.9.1-2,5,16
 *      '96.1.6, 2.8
 *      '97.6.1
 *      Written by Inkeon Lim
 */


#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"


static void line__proc(line_t *line);
static void line__proceditkey(line_t *line);


void (*_hookhgets)(int *keycodep);


byte *hgets(byte *string)
{
    xkey_t xkey;
    line_t line;

    /* Set information */

    line.str = string;
    line.str[0] = '\0';
    line.curp = 0;
    inp_init(&line.input);

    /* Reset hputch */

    hputch(-1);

    /* Get a line */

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
    bool isover = hgetpx() + _CW->charspace * 4 > hgetmaxpx();
    byte *str = line->str;
    int keycode = line_getkey(line);

    switch (line_getkind(line)) {
    case HANGUL1ST:
        if (!isover) hputch(str[line->curp++] = keycode);
        break;
    case HANGUL2ND:
        if (!isover) {
            hputch(str[line->curp++] = keycode);
            line->str[line->curp] = '\0';
            break;
        }
    case HANNULL:
        hputch(' '), hputch(' '), hputch('\b'), hputch('\b');
        break;
    case ASCII:
        if (!_isprint(keycode)) line__proceditkey(line);
        else if (!isover) {
            hputch(str[line->curp++] = keycode);
            line->str[line->curp] = '\0';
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
        while (line->curp > 0) hputch('\b'), line->curp--;
        line->str[0] = '\0';
    } else if (keycode == _key.delleft && line->curp > 0) {
        if (ishangul1st(s, line->curp - 2)) hputch('\b'), line->curp--;
        hputch('\b'), line->curp--;
        line->str[line->curp] = '\0';
    } else if (_hookhgets != NULL) _hookhgets(&line_getkey(line));
}

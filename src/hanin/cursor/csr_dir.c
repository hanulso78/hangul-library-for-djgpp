/*
 *      File CSR_DIR.C
 *      Cursor Control (Direct Cursor Mode)
 *      '92.4.28, 5.1-6,10,23, 6.20, 7.17
 *      '93.10.17
 *      '94.12.7,17
 *      '95.4.29, 9.6,8-9
 *      '96.1.5, 3.19
 *      Written by Inkeon Lim
 */


#include <time.h>

#include "hancode.h"
#include "hancolor.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanin.h"
#include "_hanout.h"


static void csr_draw(input_t *input, bool isreversed, bool remove);


void csr_direct_show(input_t *input, int c)
{
    /* Remove the cursor if key was pressed */

    if (c != NUL) {                /* Erase the cursor              */
        csr_direct_remove(input);  /* whether it is a Hangul or not */
        csr_reset(input);          /* Force to re-initialize        */
        return;
    }

    /* Set cursor information and draw a cursor */

    if (!input->isnotfirst) {
        input->isnotfirst = true;

        if (input->isreversed) csr_buf_remove(input);

        input->isreversed = true;
        input->clock0 = clock();

        input->iscombi = false;

        csr_draw(input, input->isreversed, false);

        _lastinput = input;
    }

    /* Hook key waiting */

    if (_hookhwaitkey != NULL) {
        _hookhwaitkey();
        if (input->restart) {
            input->restart = false;
            input->isreversed = false;
            input->clock0 = clock() - _cursordelaytime;
        }
    }

    if (clock() - input->clock0 >= _cursordelaytime) {
        csr_draw(input, !input->isreversed, false);
        input->clock0 = clock();
    }
}

static void csr_draw(input_t *input, bool isreversed, bool remove)
{
    bool isfixed;
    int apx, apy;
    int cursorcolor, cursorwidth;
    int i;
    codeidx_t codeidx;

    if (!_showcursor) return;

    /* Set variables */

    input->isreversed = isreversed;
    isfixed = han_isfixed(&input->han);
    apx = _CW->apx, apy = _CW->apy;

    /* Set the cursor width and adjust the cursor position */

    cursorwidth = isfixed ? _cursorwidth : _cursorwidth * 2;
    if (apx + cursorwidth - 1 > _CW->right) {
        apx = _CW->left;
        _linefeed2((wincoord_t *)_CW, _CW, &_CW->apy);
        if (_CW->apy + _CW->linespace * 2 - 1 <= _CW->bottom)
            apy = _CW->apy + _CW->linespace;
    }

    if (!isfixed && !input->iscombi) {
        input->iscombi = true;
        hgetimage(-apx, -apy, -cursorwidth, -_cursorheight,
                  _cursorscrbuf);
    }

    if (input->iscombi) {
        if (input->hanja[0])
            _code->getidx(&codeidx, input->hanja[0], input->hanja[1]);
        else codeidx.kind = CODEKIND_HANGUL, codeidx.han = input->han;
    }

    if (isreversed) {
        cursorcolor = (_cursorcolor == DEFAULTCOLOR) ? hgetcolor() :
                                                       _cursorcolor;
        if (input->iscombi) _CW->hputchapxy(&codeidx, apx, apy);
        else hgetimage(-apx, -apy, -cursorwidth, -_cursorheight,
                       _cursorscrbuf);

        for (i = _cursorstart; i <= _cursorend; i++)
            hhline(-apx, -(apy + i), cursorwidth, cursorcolor);

        input->lastapx = apx, input->lastapy = apy;
    } else {
        if (input->iscombi && !remove)
            _CW->hputchapxy(&codeidx, input->lastapx, input->lastapy);
        else {
            hputimage(-input->lastapx, -input->lastapy, _cursorscrbuf);
            input->iscombi = false;
        }
    }
}

void csr_direct_remove(input_t *input)
{
    csr_draw(input, false, true);
}

void hsetundercursor(int start, int end, int color)
{
    _cursorcolor = color;
    if (start < 0 || end >= _CW->linespace || start > end) return;
    _cursorstart = start;
    _cursorend = end;
}

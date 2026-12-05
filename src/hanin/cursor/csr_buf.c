/*
 *      File CSR_BUF.C
 *      Cursor Control (Buffered Cursor Mode)
 *      '90.8.10, 9.2
 *      '91.6.17,19-22, 10.2,22
 *      '92.4.23-24, 5.10, 6.20, 12.9
 *      '93.10.17
 *      '94.12.6-7
 *      '95.4.29, 8.20-21,25-26, 9.2,9
 *      '96.1.5, 3.18
 *      Written by Inkeon Lim
 */


#include "hancode.h"
#include "hancolor.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"
#include "_hanout.h"


static void csr_draw(input_t *input, bool isreversed, bool ignorecombi);


static cursor_t _setnormalcursor = hsetreverse;
static cursor_t _setblankcursor = hsetreverse;
static bool _normalcursor;
static bool _blankcursor;


void csr_buf_show(input_t *input, int c)
{
    shortbool savelast;

    /* Remove the cursor if key was pressed */

    if (c != NUL) {             /* Erase the cursor              */
        csr_buf_remove(input);  /* whether it is a Hangul or not */
        csr_reset(input);       /* Force to re-initialize        */
        return;
    }

    /* Set cursor information and draw a cursor */

    if (!input->isnotfirst) {
        input->isnotfirst = true;

        if (input->isreversed) csr_buf_remove(input);

        savelast = _CW->lastattr;
        _setnormalcursor(-1);  /* Dummy call to set _lastattr */
        _normalcursor = _CW->lastattr;
        _setblankcursor(-1);
        _blankcursor = _CW->lastattr;
        _CW->lastattr = savelast;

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
    byte code1, code2;
    int savecolor;
    attrfuncp_t savehanattr, saveengattr;
    int apx, apy;
    int cursorwidth;
    codeidx_t codeidx;

    if (!_showcursor) return;

    /* Store environment */

    savecolor = hgetcolor();
    savehanattr = _CW->hanattr;
    saveengattr = _CW->engattr;

    /* Set variables */

    input->isreversed = isreversed;
    isfixed = han_isfixed(&input->han);
    apx = _CW->apx, apy = _CW->apy;

    /* Set codes */

    if (input->cursor == NULL || *input->cursor == '\0')
        code1 = code2 = ' ';
    else code1 = input->cursor[0], code2 = input->cursor[1];

    /* Set the attribute of the cursor */

    if (code1 == ' ') _setblankcursor(_blankcursor ^ isreversed);
    else _setnormalcursor(_normalcursor ^ isreversed);
    if (isreversed && _cursorcolor != DEFAULTCOLOR)
        hsetcolor(_cursorcolor);

    /* Set the cursor width and adjust the cursor position */

    cursorwidth = isfixed ? _CW->charspace : _CW->charspace * 2;
    if (apx + cursorwidth - 1 > _CW->right) {
        apx = _CW->left;
        _linefeed2((wincoord_t *)_CW, _CW, &_CW->apy);
        if (_CW->apy + _CW->linespace * 2 - 1 <= _CW->bottom)
            apy = _CW->apy + _CW->linespace;
    }

    if (!isfixed) input->iscombi = true;

    /* Draw the cursor */

    if (!isfixed && !remove) {
        if (input->hanja[0])
            _code->getidx(&codeidx, input->hanja[0], input->hanja[1]);
        else codeidx.kind = CODEKIND_HANGUL, codeidx.han = input->han;
        _CW->hputchapxy(&codeidx, apx, apy);
    } else if (code1 >= 128) {
        _code->getidx(&codeidx, code1, code2);
        _CW->hputchapxy(&codeidx, apx, apy);
    } else {
        _CW->eputchapxy(code1, apx, apy);
        if (remove && input->iscombi) {
            _CW->eputchapxy(code2, apx + _CW->charspace, apy);
            input->iscombi = false;
        }
    }

    /* Restore the environment */

    _CW->engattr = saveengattr;
    _CW->hanattr = savehanattr;
    hsetcolor(savecolor);
}

void csr_buf_remove(input_t *input)
{
    csr_draw(input, false, true);
}

void hsetbufcursor(cursor_t normalcursor, cursor_t blankcursor, int color)
{
    if (normalcursor != NULL) _setnormalcursor = normalcursor;
    if (normalcursor != NULL) _setblankcursor = blankcursor;
    _cursorcolor = color;
}

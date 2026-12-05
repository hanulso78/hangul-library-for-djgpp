/*
 *      File I_GETXCH.C
 *      Get Character
 *      '91.6.10-14,19-22
 *      '92.4.24, 5.10, 9.11
 *      '93.1.6, 5.25, 6.20, 12.13
 *      '94.12.6,16
 *      '95.4.16,30, 8.20-21,25-26, 9.2-3,5,9-10,16,18,22, 10.8
 *      '96.1.5-6, 3.18-19
 *      Written by Inkeon Lim
 */


#include <stdlib.h>

#include "ascii.h"
#include "extkey.h"
#include "hancode.h"
#include "hancoord.h"
#include "hanin.h"
#include "haninp.h"
#include "hanout.h"
#include "_hanin.h"
#include "_hanout.h"


static void inp__close(input_t *input);
static void inp__proc(input_t *input, const xkey_t *xkey, bool fixmode,
                      bool hangulmode);
static bool inp__prochangulkey(input_t *input, const xkey_t *xkey);
static void inp__procctrlkey(input_t *input, const xkey_t *xkey);
static bool inp__prochanjaeditkey(input_t *input, const xkey_t *xkey);
static void inp__prochanjaboxeditkey(input_t *input, int c);
static void inp__prochan(input_t *input, int keyindex);
static void inp__prochanja(input_t *input, bool rescan);
static void inp__fixhan(input_t *input);
static void inp__pushc(input_t *input, int c, enum charkind_t kind);
static void inp__popkey(input_t *input);
static bool inp__cmpkey(const xkey_t *xkey1, const xkey_t *xkey2);


input_t *inp_open(void)
{
    input_t *input;

    input = malloc(sizeof(input_t));
    if (input == NULL) return NULL;

    inp_init(input);

    return input;
}

void inp_init(input_t *input)
{
    inp__resetkey(input);
    input->lastxkey.key = NUL;
    input->lastxkey.scan = 0;
    input->lastxkey.status = 0;
    input->lastkind = ASCII;

    input->hstr[0] = '\0';
    han_init(&input->han);
    input->hanja[0] = '\0';
    input->curidx = ERROR;
    input->ishanjabox = false;

    input->keylast = input->keyfirst = 0;

    csr_reset(input);
    input->cursor = NULL;
}

void inp_close(input_t *input)
{
    if (input != NULL) free(input);
}

void inp_getxch_c(input_t *input, const xkey_t *xkey)
{
    inp__getxch_c(input, xkey, false, false);
}

void inp__getxch_c(input_t *input, const xkey_t *xkey, bool fixmode,
                   bool hangulmode)
{
    if (xkey == NULL || xkey_get(xkey) == NUL)  /* Wait for any key input */
        if (input->keylast != input->keyfirst) {
            if (_hookhwaitkey != NULL) _hookhwaitkey();
            inp__popkey(input);
        } else {
            if (xkey != NULL) csr_show(input, NUL);
            inp__resetkey(input);
        }
    else {  /* A key was pressed */
        csr_show(input, xkey_get(xkey));
        inp__proc(input, xkey, fixmode, hangulmode);
        if (inp_getkey(input) == -1)  /* Hangul or Hanja edit key */
            inp__resetkey(input);     /* was pressed              */
        else inp__close(input);
    }
}

static void inp__close(input_t *input)
{
    byte *hstr;
    int kind;

    /* If Hangul/Hanja is combining */

    if (*input->hstr == '\0' && inp_getkey(input) == NUL) {
        kind = han_isfixed(&input->han) ? HANNULL :
               inp_iscombi(input) ? HANCOMBI : HANCOMBI1ST;
        if (kind == HANCOMBI1ST) *input->hanja = '\0';
        inp__pushc(input, NUL, kind);
        inp__popkey(input);
        return;
    }

    /* If Hangul/Hanja was combined */

    if (*input->hstr) {
        hstr = (*input->hanja) ? input->hanja : input->hstr;
        inp__pushc(input, hstr[0], HANGUL1ST);
        inp__pushc(input, hstr[1], HANGUL2ND);
        if (!han_isfixed(&input->han)) {  /* Next combining Hangul */
            inp__pushkey(input, NUL, HANCOMBI1ST);
            if (_hanjamode)
                *input->hstr = '\0', inp__prochanja(input, true);
        }
    }
    if (inp_getkey(input) != NUL)  /* Next ASCII */
        inp__pushkey(input, &input->xkey, ASCII);

    /* Return a 1-byte code */

    inp__popkey(input);
}

static void inp__proc(input_t *input, const xkey_t *xkey, bool fixmode,
                      bool hangulmode)
{
    int keyindex;

    input->hstr[0] = '\0';

    /* Check Hangul and Hanja key */

    if (inp__prochangulkey(input, xkey)) return;

    /* Check control keys */

    if (!_isprint(xkey_get(xkey))) {
        inp__procctrlkey(input, xkey);
        if (inp_getkey(input) != -1 && input->curidx != ERROR) {
            _hanjatbl[input->curidx].curchar = input->curchar;
            input->curidx = ERROR;
        }
        return;
    }

    /* Close the Hanja box if it is open */

    if (input->ishanjabox)
        inp__prochanjaboxeditkey(input, _hanjaeditkey.boxenter);

    /* Convert key code to key index if Hangul */

    if (fixmode) {
        if (!hangulmode) inp__fixhan(input);
    } else hangulmode = _hangulmode;
    keyindex = hangulmode ? alpha2xhan(xkey) : xkey_get(xkey);

    /* Check ASCII */

    if (keyindex < H1_FC) {
        if (input->curidx != ERROR) {
            _hanjatbl[input->curidx].curchar = input->curchar;
            input->curidx = ERROR;
        }
        inp__fixhan(input);
        inp_setkey(input, keyindex);
        return;
    }

    /* Process Hangul/Hanja */

    inp__prochan(input, keyindex);
    if (_hanjamode) inp__prochanja(input, true);
    inp__resetkey(input);  /* No input returned */
}

static bool inp__prochangulkey(input_t *input, const xkey_t *xkey)
{
    bool hangulkey, hanjakey;

    /* Check Hanja font */

    if (_CW->HJA == NULL && __hputhanja == NULL && _hanjamode) {
        _hanjamode = false;
        if (_hookhanjamodetoggle != NULL) _hookhanjamodetoggle(_hanjamode);
        if (_hookhangulmodetoggle != NULL) _hookhangulmodetoggle(_hangulmode);
    }

    /* Check Hangul and Hanja key */

    hangulkey = _enablehankey ? checkhankey(xkey) : false;
    hanjakey = _enablehanjakey ? checkhanjakey(xkey) : false;
    if (_fixinputmode || !hangulkey && !hanjakey) return false;

    if (hangulkey) _hangulmode = !_hangulmode, _hanjamode = false;
    else if (hanjakey) _hanjamode = !_hanjamode, _hangulmode = true;

    if (!_hanjamode && _hookhanjamodetoggle != NULL)
        _hookhanjamodetoggle(_hanjamode);
    if (_hookhangulmodetoggle != NULL)
        _hookhangulmodetoggle(_hangulmode);
    if (_hanjamode && _hookhanjamodetoggle != NULL)
        _hookhanjamodetoggle(_hanjamode);

    if (han_isfixed(&input->han))
        inp_setkey(input, -1);  /* Hangul or Hanja key pressed */
    else {
        inp__resetkey(input);  /* No input returned */
        inp__fixhan(input);
    }

    return true;
}

static void inp__procctrlkey(input_t *input, const xkey_t *xkey)
{
    int lastchar;

    /* Control key when Hangul or Hanja is not combining */

    if (han_isfixed(&input->han)) {
        inp_setxkey(input, xkey);
        return;
    }

    /* Backspace while Hangul or Hanja is combining */

    if (xkey_get(xkey) == _key.delleft) {
        if (input->ishanjabox)
            inp__prochanjaboxeditkey(input, _hanjaeditkey.boxenter);
        han_procbackspace(&input->han);
        if (_hanjamode) inp__prochanja(input, true);
        inp__resetkey(input);  /* No input returned */
        return;
    }

    /* Control key while Hangul is combining */

    if (!_hanjamode || input->curidx == ERROR) {
        inp__fixhan(input);
        inp_setxkey(input, xkey);
        return;
    }

    /* Control key while Hanja is combining */

    lastchar = input->curchar;
    if (input->ishanjabox)
        inp__prochanjaboxeditkey(input, xkey_get(xkey));
    else if (inp__prochanjaeditkey(input, xkey)) {
        inp__fixhan(input);
        if (*input->hanja)
            inp_setxkey(input, xkey);  /* Other control key */
        else inp__resetkey(input);     /* <Shift-Up> key    */
        return;
    }

    if (input->curchar != lastchar)  /* If the current char was changed */
        inp__prochanja(input, false);

    inp_setkey(input, -1);  /* Hanja edit key pressed */

    return;
}

static bool inp__prochanjaeditkey(input_t *input, const xkey_t *xkey)
{
    if (inp__cmpkey(xkey, &_hanjaeditkey.leftchar)) {
        if (input->curchar > 0) input->curchar--;
        else input->curchar = _hanjatbl[input->curidx].n;
    } else if (inp__cmpkey(xkey, &_hanjaeditkey.rightchar)) {
        if (input->curchar < _hanjatbl[input->curidx].n)
            input->curchar++;
        else input->curchar = 0;
    } else if (inp__cmpkey(xkey, &_hanjaeditkey.backtohan)) {
        *input->hanja = '\0';  /* Delete the combining Hanja  */
        return true;           /* To fix the combining Hangul */
    } else if (inp__cmpkey(xkey, &_hanjaeditkey.callbox))
        inp__prochanjaboxeditkey(input, NUL);
    else return true;  /* To fix the combining Hanja */

    return false;
}

static void inp__prochanjaboxeditkey(input_t *input, int c)
{
    byte hanjalist[(1 + MAXNHANJA) * 2 + 1];

    if (_hookhanjabox == NULL) return;

    han_combine(hanjalist, 0, &input->han);
    code__gethanjalist(hanjalist + 2, input->curidx);

    if (c == NUL) {
        input->ishanjabox = true;
        _hookhanjabox(NULL, hanjalist, &input->curchar);
    } else {
        _hookhanjabox(&c, hanjalist, &input->curchar);
        if (c == _hanjaeditkey.boxenter)
            input->ishanjabox = false;
    }
}

static void inp__prochan(input_t *input, int keyindex)
{
    han_t hanback, nexthan;

    hanback = input->han;
    if (keyindex >= H3_FC)
        han_procfinal(keyindex, &input->han, &nexthan);
    else if (keyindex >= H2_FC)
        han_procvowel(keyindex, &input->han, &nexthan);
    else han_procconsonant(keyindex, &input->han, &nexthan);

    if (!_allowmistyping && han_checkillegalfillcode(&input->han, &nexthan)) {
        input->han = hanback;
        if (_hookmistyping != NULL) _hookmistyping();
    } else {
        han_accept(&input->han, &nexthan);
        if (!han_isfixed(&nexthan)) {
            inp__fixhan(input);
            input->han = nexthan;
        }
    }
}

static void inp__prochanja(input_t *input, bool rescan)
{
    byte hstr[3];
    codeidx_t codeidx;

    if (*input->hstr) {  /* If Hangul was combined */
        hstr[0] = input->hstr[0];
        hstr[1] = input->hstr[1];
    } else {             /* If Hangul is combining */
        codeidx.kind = CODEKIND_HANGUL;
        codeidx.han = input->han;
        _code->getcode(&hstr[0], &hstr[1], &codeidx);
    }

    if (rescan) {
        if (input->curidx != ERROR)
            _hanjatbl[input->curidx].curchar = input->curchar;
        input->curidx = code__gethanjaindex(hstr);
        if (input->curidx == ERROR) {
            input->hanja[0] = '\0';
            return;
        }
        input->curchar = _hanjatbl[input->curidx].curchar;
    }

    if (input->curchar > 0) {  /* Hanja */
        codeidx.kind = CODEKIND_HANJA;
        codeidx.index = _hanjatbl[input->curidx].index + input->curchar - 1;
        _code->getcode(&input->hanja[0], &input->hanja[1], &codeidx);
    } else {  /* Hangul */
        input->hanja[0] = hstr[0];
        input->hanja[1] = hstr[1];
    }
}

static void inp__fixhan(input_t *input)
{
    byte *s = input->hstr;

    if (han_isfixed(&input->han)) return;

    if (s[0] == '\0' || s[1] == '\0') s[2] = '\0';
    han_combine(s, 0, &input->han);
    han_init(&input->han);
}

void inp__pushkey(input_t *input, const xkey_t *xkey, enum charkind_t kind)
{
    if (xkey != NULL) input->kbuf[input->keylast].xkey = *xkey;
    input->kbuf[input->keylast++].kind = kind;
    input->keylast %= MAXKEYBUF;
}

static void inp__pushc(input_t *input, int c, enum charkind_t kind)
{
    xkey_t xkey;

    xkey_set(&xkey, c);
    inp__pushkey(input, &xkey, kind);
}

static void inp__popkey(input_t *input)
{
    if (input->keylast == input->keyfirst) {
        inp__resetkey(input);
        return;
    }

    input->xkey = input->kbuf[input->keyfirst].xkey;
    input->kind = input->kbuf[input->keyfirst++].kind;
    input->lastxkey = input->xkey;
    input->lastkind = input->kind;
    input->keyfirst %= MAXKEYBUF;
}

static bool inp__cmpkey(const xkey_t *xkey1, const xkey_t *xkey2)
{
    if (xkey1->key != xkey2->key) return false;
    else if ((xkey1->status & xkey2->status) == 0) return false;
    else return true;
}

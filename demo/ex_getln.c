/* File EX_GETLN.C: An example of the hgetline function */

#include <dos.h>
#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanwcord.h"
#include "hanwout.h"

#define MAXLEN 40

#define MOULBTN 0x7fff

window_t inputwin, usagewin, statuswin;

int moupx, moupy;

void beep(int freq)
{
    sound(freq);
    delay(20);
    nosound();
}

void define_windows(void)
{
    /* Input window */

    hsetwindow(&inputwin, 1, 1, 80, 6, HLIGHTGRAY, HBLUE, DEFWIN);

    /* Usage window */

    hsetwindow(&usagewin, 1, 8, 80, 23, HWHITE, HDARKGRAY, DEFWIN);
    wregisterhanfont(&usagewin, HAN8GD1);

    /* Status window */

    hsetwindow(&statuswin, 1, 25, 80, 25, HWHITE, HBLACK, &usagewin);
    wsetreverse(&statuswin, true);
}

void config_screen(void)
{
    int i;

    /* Print a ruler and mark an input field */

    hsetcurwindow(&inputwin);

    hclrscr();
    hgotoxy(31, 1);
    for (i = 0; i < MAXLEN; i++) hputch('0' + i % 10);

    /* Print usage */

    hsetcurwindow(&usagewin);

    hclrscr();

    hsetreverse(true);
    hputsxy( 1,  1, " ¨a∂w Õeª≥ ãiÆA ");
    hsetreverse(false);
    hputsxy( 1,  2, "<Enter>       : ∑≥ùb π∑ûa");
    hputsxy( 1,  3, "<Shift-Space> : –eãi/µw¢Ö ∏Â—≈");
    hputsxy( 1,  4, "<Ins>         : ¨s∑≥/ÆÅ∏˜ ∏Â—≈");
    hputsxy( 1,  5, "<Left>        : π¡ù° –e ƒe ∑°ï∑");
    hputsxy( 1,  6, "<Right>       : ∂Åù° –e ƒe ∑°ï∑");
    hputsxy( 1,  7, "<Ctrl-Left>   : π¡ù° –e îe¥· ∑°ï∑");
    hputsxy( 1,  8, "<Ctrl-Right>  : ∂Åù° –e îe¥· ∑°ï∑");
    hputsxy( 1,  9, "<Home>        : –ó∑Å ¨ÂñÅù° ∑°ï∑");
    hputsxy( 1, 10, "<End>         : –ó∑Å “Å£°ù° ∑°ï∑");

    hputsxy(40,  2, "<ESC>       : ∑≥ùb ¬·≠°");
    hputsxy(40,  3, "<Backspace> : ¥| ãi∏a ¨bπA/–eãi ∏a°° ∏˜∏˜");
    hputsxy(40,  4, "<Del>       : ƒ·¨· ∂·√° –e ãi∏a ¨bπA");
    hputsxy(40,  5, "<Ctrl-Y>    : ∏Â¡A –ó ¨bπA");
    hputsxy(40,  6, "<Ctrl-T>    : –e îe¥· ¨bπA");
    hputsxy(40,  7, "<Alt-Del>   : ƒ·¨· ∑°“Å ¨bπA");
    hputsxy(40,  9, "†a∂ÅØa∂EΩ¢§·Àe: ƒ·¨· ∑°ï∑(œ©óaêÅ)");
    hputsxy(40, 10, "                ∑≥ùb π∑ûa(œ©óa∂A)");

    hsetreverse(true);
    hputsxy(1, 12, " ¨a∂w∏a ∏˜∑Å ãiÆA∑Å àbπ∑ µÅ ");
    hsetreverse(false);
    hputsxy(1, 13, "ƒ·¨· —w»Å ¨Â»Ç:                  µÅ) <Alt-1> ‘Æ <Alt-7>");
    hputsxy(1, 14, "ñÅ§ÈØ¢/≠A§ÈØ¢ ∏aÃe ∏Â—≈:         µÅ) <F8>");
    hputsxy(1, 15, "µ°∏a ∑≥ùb, Œâ¥·≥aã° –·∂w/ãqª°:   µÅ) <F9>, <F10>");
    hputsxy(1, 16, "Àb∏˜ ãiÆA ∑≥ùbØ° ∑≥ùb π∑ûa àaìw: µÅ) <Alt-X>");

    hsetcurwindow(&inputwin);
}

void hookhangulmodetoggle(bool hangulmode)
{
    beep(800);
    wputsxy(&statuswin, 1, 1, hangulmode ? " –eãi ‘≥" : " µw¢Ö ‘≥");
}

void hookinsertmodetoggle(bool insertmode)
{
    beep(900);
    wputsxy(&statuswin, 9, 1, insertmode ? " ¨s∑≥ ‘≥" : " ÆÅ∏˜ ‘≥");
}

void hookmistyping(void)
{
    beep(1000);
}

void hookhwaitkey(void)
{
    mouevnque_t *mouevn;

    /* Generate a virtual key code MOULBTN        */
    /* if a corresponding mouse event is occurred */

    mouevn = meq_getevn();
    if (mouevn != NULL && meq_isldownevn(mouevn)) {
        ungetxch(MOULBTN);
        moupx = meq_getpx(mouevn);
        moupy = meq_getpy(mouevn);
    }
}

bool checkmouarea(int px, int py, int curp, size_t n)
{
    int left, top, right, bottom;

    left = wx2wpx(&inputwin, wwherex(&inputwin) - curp);
    top = wgetpy(&inputwin);
    right = left + n * _CW->charspace - 1;
    bottom = top + _CW->linespace - 1;

    if (px < left || px > right) return false;
    if (py < top || py > bottom) return false;

    return true;
}

bool hookhgetline(int *keycodep, byte *string, int *curpp, int *lastpp,
                  size_t n)
{
    static bool isfirst;

    /* Dummy to suppress warnings */

    string = string, n = n;

    /* Process the initial call and the first key input */

    if (keycodep == NULL) {  /* Right after hgetline is called */
        isfirst = true;

        /* Initialize the status line */

        htempcurwindow(&statuswin);
        hputsxy(1, 1, _hangulmode ? " –eãi ‘≥" : " µw¢Ö ‘≥");
        hputsxy(9, 1, _insertmode ? " ¨s∑≥ ‘≥" : " ÆÅ∏˜ ‘≥");
        hputsxy(17, 1, "                        ‘≥");
        hputsxy(43, 1, " ñÅ§ÈØ¢ ‘≥");
        hputsxy(53, 1, " µ°∏a –·∂w ‘≥");
        hputsxy(66, 1, " Œâ¥·≥aã° –·∂w ");
        hlastcurwindow();

        /* Turn on reverse attribute and update the entire input field */

        hsetreverse(true);
        *lastpp = 0;  /* From the beginning */
        return true;

    } else if (isfirst) {  /* When the first key is input */
        isfirst = false;

        /* Turn off reverse attribute and update the entire input field */

        hsetreverse(false);
        *lastpp = 0;  /* From the beginning */
        return true;
    }

    /* Process unrecognised keys                                         */
    /* Note: The first key input is also processed if it is unrecognised */

    htempcurwindow(&statuswin);

    switch (*keycodep) {
    case ALT_1:
        hsetbufcursor(BOLDCURSOR, UNDERCURSOR, HYELLOW);
        hputsxy(17, 1, " ª•–e ≠¢¨˜ ƒ·¨·   ");
        break;
    case ALT_2:
        hsetbufcursor(OUTLINECURSOR, UNDERCURSOR, HYELLOW);
        hputsxy(17, 1, " ∑Eâ¬¨Â ≠¢¨˜ ƒ·¨· ");
        break;
    case ALT_3:
        hsetbufcursor(THREEDCURSOR, UNDERCURSOR, HYELLOW);
        hputsxy(17, 1, " 3¿a∂• ≠¢¨˜ ƒ·¨·  ");
        break;
    case ALT_4:
        hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HYELLOW);
        hputsxy(17, 1, " …AñÅü° ≠¢¨˜ ƒ·¨·   ");
        break;
    case ALT_5:
        hsetbufcursor(SHADOWCURSOR, SHADOWCURSOR, HYELLOW);
        hputsxy(17, 1, " ∑qµw ≠¢¨˜ ƒ·¨·   ");
        break;
    case ALT_6:
        hsetbufcursor(UNDERCURSOR, UNDERCURSOR, HYELLOW);
        hputsxy(17, 1, " £ª∫â ≠¢¨˜ ƒ·¨·   ");
        break;
    case ALT_7:
        hsetbufcursor(REVERSECURSOR, REVERSECURSOR, HYELLOW);
        hputsxy(17, 1, " µb¨w ≠¢¨˜ ƒ·¨·   ");
        break;
    case F8:
        if (ishan2board()) {
            hsethan390board(issplitmode());
            hputsxy(43, 1, " ≠A§ÈØ¢ ‘≥");
        } else {
            hsethan2board(issplitmode());
            hputsxy(43, 1, " ñÅ§ÈØ¢ ‘≥");
        }
        break;
    case F9:
        _allowmistyping = (bool)!_allowmistyping;
        if (_allowmistyping) hputsxy(53, 1, " µ°∏a –·∂w ‘≥");
        else hputsxy(53, 1, " µ°∏a ãqª° ‘≥");
        break;
    case F10:
        if (issplitmode()) {
            hputsxy(66, 1, " Œâ¥·≥aã° ãqª° ");
            ishan2board() ? hsethan2board(false) : hsethan390board(false);
        } else {
            hputsxy(66, 1, " Œâ¥·≥aã° –·∂w ");
            ishan2board() ? hsethan2board(true) : hsethan390board(true);
        }
        break;
    case MOULBTN:
        if (checkmouarea(moupx, moupy, *curpp, n)) {
            *curpp += wpx2wx(&inputwin, moupx) - wwherex(&inputwin);
            /* Don't care whether the position of *curpp is valid or not. */
            /* It will be automatically adjusted if not valid.            */
            break;
        }  /* In the other area, continue to the next case to quit input */
    case ALT_X:
        *keycodep = ENTER;  /* If *keycodep = ENTER or ESC, quit input */
        break;
    }

    hlastcurwindow();

    /* If true, hgetline will update the input field           */
    /* from min(*curpp, *lastpp) to the end.                   */
    /* If nothing to be updated, ie. it is not changed at all, */
    /* just return false.                                      */

    return false;
}

void main(void)
{
    byte buffer[MAXLEN + 1] = "";
    int i;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Register Hangul Graphics Characters */

    registerhgrfont(HGR1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 15);

    /* Initialize the delay function */

    delay(0);

    /* Define windows and configure the screen */

    define_windows();
    config_screen();

    /* Show the mouse */

    meq_init(MOU_ARROW);
    mou_show();

    /* Set the shape and color of the cursor */

    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HYELLOW);

    /* Set hook vectors */

    _hookhangulmodetoggle = hookhangulmodetoggle;
    _hookinsertmodetoggle = hookinsertmodetoggle;
    _hookmistyping = hookmistyping;
    _hookhwaitkey = hookhwaitkey;
    _hookhgetline = hookhgetline;

    /* Set options of hgetline, alterable by user */

    _allowinitialcall = false;
    _allowfirstdelline = true;
    _allowcanceldelline = true;
    _restoreline = true;
    _endcursor = true;

    /* Set a default string to the buffer */

    strcpy(buffer, "–eãi ∑≥ùb Ø°–Ò...");

    /* Get a line from keyboard */

    hgotoxy(1, 2);
    hsetcolor(HLIGHTGRAY);
    hprintf("¥a¢Åà·êa %d∏aåaª° ∑≥ùb–a≠A∂a: ", MAXLEN);
    hsetcolor(HWHITE);
    hgetline(buffer, MAXLEN);

    /* Output the input result */

    hgotoxy(1, 4);
    hprintf("∑≥ùbñE êÅ∂w: \"%s\"\n", buffer);
    hprintf("†aª°†b ∑≥ùbñE ãiÆA ≈°óa: ");
    if (_lastkey == MOULBTN) hprintf("†a∂ÅØa ∂EΩ¢ §·Àe íÅüq");
    else hprintf("%#04x", _lastkey);
    hprintf(", †aª°†b ∑≥ùb ∂·√°: %d\n", _lastp);

    /* Wait for a key */

    hsetbkcolor(HRED);
    hprintf("¥a¢Å ãiÆAêa †a∂ÅØa ∂EΩ¢ §·Àe∑i íÅüa≠A∂a...");
    hpause();
}

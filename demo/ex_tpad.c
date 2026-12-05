/* File EX_TPAD.C: An example of the htinypad function */

#include <stdlib.h>
#include <ctype.h>
#include <dos.h>
#include <stdio.h>

#include "ascii.h"
#include "extkey.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanwout.h"

window_t usagewin, resultwin, statuswin;
tpadinfo_t tpad;
int cursorcolor;

void define_windows(void)
{
    /* Usage window */

    hsetwindow(&usagewin, 1, 13, 80, 24, HWHITE, HDARKGRAY, DEFWIN);
    wregisterhanfont(&usagewin, HAN8GD1);

    /* Result window */

    hsetwindow(&resultwin, 1, 13, 80, 24, HWHITE, HDARKGRAY, DEFWIN);

    /* Status window */

    hsetwindow(&statuswin, 1, 25, 80, 25, HWHITE, HBLACK, &usagewin);
    wsetreverse(&statuswin, true);
}

void print_usage(void)
{
    htempcurwindow(&usagewin);

    hclrscr();

    hsetreverse(true);
    hputsxy( 1, 1, " ¨a∂w Õeª≥ ãiÆA ");
    hsetreverse(false);
    hputsxy( 1, 2, "<Alt-X>       : ∑≥ùb π∑ûa");
    hputsxy( 1, 3, "<Enter>       : àÅ–ó/–ó ¶Öü°");
    hputsxy( 1, 4, "<Shift-Space> : –eãi/µw¢Ö ∏Â—≈");
    hputsxy( 1, 5, "<Ins>         : ¨s∑≥/ÆÅ∏˜ ∏Â—≈");
    hputsxy( 1, 6, "<Left>        : π¡ù° –e ƒe ∑°ï∑");
    hputsxy( 1, 7, "<Right>       : ∂Åù° –e ƒe ∑°ï∑");
    hputsxy( 1, 8, "<Ctrl-Left>   : π¡ù° –e îe¥· ∑°ï∑");
    hputsxy( 1, 9, "<Ctrl-Right>  : ∂Åù° –e îe¥· ∑°ï∑");
    hputsxy(40, 2, "<Home>      : –ó∑Å ¨ÂñÅù° ∑°ï∑");
    hputsxy(40, 3, "<End>       : –ó∑Å “Å£°ù° ∑°ï∑");
    hputsxy(40, 4, "<ESC>       : ∑≥ùb ¬·≠°");
    hputsxy(40, 5, "<Backspace> : ¥| ãi∏a ¨bπA/–eãi ∏a°° ∏˜∏˜");
    hputsxy(40, 6, "<Del>       : ƒ·¨· ∂·√° –e ãi∏a ¨bπA");
    hputsxy(40, 7, "<Ctrl-Y>    : ∏Â¡A –ó ¨bπA");
    hputsxy(40, 8, "<Ctrl-T>    : –e îe¥· ¨bπA");
    hputsxy(40, 9, "<Ctrl-G>    : ƒ·¨· ∑°“Å ¨bπA");

    hsetreverse(true);
    hputsxy(1, 10, " ¨a∂w∏a ∏˜∑Å ãiÆA∑Å àbπ∑ µÅ ");
    hsetreverse(false);
    hputsxy(1, 11, "ñÅ§ÈØ¢/≠A§ÈØ¢ ∏aÃe ∏Â—≈:         µÅ) <F8>");
    hputsxy(1, 12, "µ°∏a ∑≥ùb, Œâ¥·≥aã° –·∂w/ãqª°:   µÅ) <F9>, <F10>");

    hlastcurwindow();
}

void hookhangulmodetoggle(bool hangulmode)
{
    htempcurwindow(&statuswin);

    hputsxy(1, 1, hangulmode ? " –eãi ‘≥" : " µw¢Ö ‘≥");
    if (hangulmode) hsetbufcursor(FRAMECURSOR, FRAMECURSOR, cursorcolor);
    else hsetbufcursor(UNDERCURSOR, UNDERCURSOR, cursorcolor);

    hlastcurwindow();
}

void hookinsertmodetoggle(bool insertmode)
{
    htempcurwindow(&statuswin);

    wputsxy(&statuswin, 9, 1, insertmode ? " ¨s∑≥ ‘≥" : " ÆÅ∏˜ ‘≥");
    cursorcolor = insertmode ? HRED : HBROWN;
    hsetbufcursor(NULL, NULL, cursorcolor);

    hlastcurwindow();
}

void hookmistyping(void)
{
    sound(1000);
    delay(100);
    nosound();
}

void hookhtinypad(int *keycodep, tpadinfo_t *tpadinfo)
{
    if (tpadinfo != &tpad) return;  /* If other tinypad, return */

    htempcurwindow(&statuswin);

    /* Initialize the status line before any key input */

    if (keycodep == NULL) {
        hputsxy(17, 1, "                        ‘≥");
        hputsxy(43, 1, " ñÅ§ÈØ¢ ‘≥");
        hputsxy(53, 1, " µ°∏a –·∂w ‘≥");
        hputsxy(66, 1, " Œâ¥·≥aã° –·∂w ");
        hlastcurwindow();
    }

    /* Process user-defined keys */

    if (keycodep != NULL) switch (*keycodep) {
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
    }

    hlastcurwindow();
}

void main(void)
{
    byte *buffer;
    int i, size;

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

    /* Define windows */

    define_windows();

    /* Print usage */

    print_usage();

    /* Set cursor shape and color */

    hsetbufcursor(UNDERCURSOR, UNDERCURSOR, cursorcolor = HRED);

    /* Set hook vectors */

    _hookhangulmodetoggle = hookhangulmodetoggle;
    _hookinsertmodetoggle = hookinsertmodetoggle;
    _hookmistyping = hookmistyping;
    _hookhtinypad = hookhtinypad;

    /* Get the size of a tinypad */

    size = hgettinypadsize(1, 1, 80, 12);
    if (size < NOERROR) puterr("Out of range!", 1);

    /* Allocate memory for the input buffer of the tinypad */

    buffer = (byte *)malloc(size);
    if (buffer == NULL) puterr("Out of memory!", 1);

    /* Define the tinypad */

    hsettinypad(&tpad, buffer, true, true, 1, 1, 80, 12);

    /* Get text with the tinypad */

    hsetreverse(true);
    hsetbkcolor(HWHITE), hsetcolor(HMAGENTA);
    htinypad(&tpad);
    hsetreverse(false);

    /* Print text */

    hsetcurwindow(&resultwin);
    for (i = 1; i <= tpad.height; i++)
        hputsxy(1, i, hgettpadln(&tpad, i));

    /* Wait for a key with a cursor blinking */

    hsetcurwindow(&statuswin);
    hsetbkcolor(HRED);
    hgotoxy(17, 1);
    hprintf("¥a¢Å ãiÆAêa íÅüa≠A∂a...");
    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HWHITE);
    _hangulmode = false;
    hgetch();
}

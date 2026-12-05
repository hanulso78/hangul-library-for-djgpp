/* File: EX_HANJA.C: An example of Hanja input */

#include <stdlib.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hancode.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanwout.h"

#define MAXLEN 40

#define BOX_CPL 10  /* Characters Per Line */

window_t inputwin, usagewin, statuswin, hanjabox;

#ifdef __cplusplus

int min(int value1, int value2)
{
    return ((value1 < value2) ? value1 : value2);
}

#endif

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

    /* Hanja box window */

    hsetwindow(&hanjabox, 31, 4, -(BOX_CPL * 3 + 1), -8, HYELLOW, HRED,
               DEFWIN);
}

void config_screen(void)
{
    int i;

    /* Print a ruler and mark an input field */

    hsetcurwindow(&inputwin);

    hclrscr();
    hgotoxy(31, 1);
    for (i = 1; i <= MAXLEN; i++) hputch('0' + i % 10);
    hsetreverse(true);
    hsetcolor(HWHITE);
    hprintfxy(31, 2, "%*s", MAXLEN, "");
    hsetreverse(false);

    /* Print usage */

    hsetcurwindow(&usagewin);

    hclrscr();

    hsetreverse(true);
    hputsxy(1, 1, " ñ®öù ò®ùE ‹i®A ");
    hsetreverse(false);
    hputsxy(1, 2, "<LeftShift-Space>  : Ğe‹i/îÈçş ò®ùE");
    hputsxy(1, 3, "<RightShift-Space> : Ğe‹i/÷Óñ® ò®ùE");
    hputsxy(1, 4, "<F8>(êUïÄñº òÒğò)  : ÷Óñ® {¸a ëdöÉ");
    hputsxy(1, 5, "<F9>(êUïÄñº òÒğò)  : Ğe‹i<->÷Óñ® {¸a é8ùE");

    hsetreverse(true);
    hputsxy(1, 7, " ìùìÁàp ÷Óñ® ñŸåôìÁ ÷Jô  ‹i®A ");
    hsetreverse(false);
    hputsxy(1, 8, "<Shift-Left>  : ñ4ò“ ÷Óñ®(Å¡—aê¾)");
    hputsxy(1, 9, "<Shift-Right> : ñ4ù­ ÷Óñ®(Å¡—aê¾)");
    hputsxy(1, 10, "<Shift-Up>    : ğ;åÎ Ğe‹i ëdöÉ");
    hputsxy(1, 11, "<Shift-Down>  : ÷Óñ® êÕñ­ ø¼õó");
    hputsxy(1, 12, "<Enter>       : ÷Óñ® êÕñ­ ëdöÉ óæ—");
    hputsxy(1, 13, "‹a ïr ‹i®A    : Ğe‹i êÒö¾µÁ åbñy");

    hsetreverse(true);
    hputsxy(41, 7, " ÷Óñ® êÕñ­ ä>é»µA¬á· ëdöÉ ‹i®A ");
    hsetreverse(false);
    hputsxy(41, 8, "ÑÁ¬iÎa ‹i®A  : Äá¬á ê¾÷»ó§ïÓ ñIåa");
    hputsxy(41, 9, "<Home>/<End> : Äá¬á ëKåy/ù­è= ñIåa");
    hputsxy(41, 10, "ê:÷Jô  ‹i®A  : ëdöÉ óæ—");
    hputsxy(41, 11, "* ¶á· ‹i®A—i·e êUïÄñº òÒğò–E ˆõ·±");

    hsetcurwindow(&inputwin);
}

void hookhangulmodetoggle(bool hangulmode)
{
    if (hangulmode) hsetbufcursor(NULL, NULL, HYELLOW);
    else hsetbufcursor(NULL, NULL, DEFAULTCOLOR);

    wputsxy(&statuswin, 1, 1, hangulmode ? " Ğe‹i Ô³" : " îÈçş Ô³");
}

void hookhanjamodetoggle(bool hanjamode)
{
    if (hanjamode) hsetbufcursor(NULL, NULL, HLIGHTRED);
    else hsetbufcursor(NULL, NULL, DEFAULTCOLOR);

    wputsxy(&statuswin, 1, 1, hanjamode ? " ÷Óñ® Ô³" : "      Ô³");
}

void hookinsertmodetoggle(bool insertmode)
{
    wputsxy(&statuswin, 9, 1, insertmode ? " êºñŸ Ô³" : " ëóòÚ Ô³");
}

void hookmistyping(void)
{
    sound(1000);
    delay(100);
    nosound();
}

void puthanja(int curchar, byte *hanjalist)
{
    int x, y;

    x = 3 * (curchar % BOX_CPL);
    y = curchar / BOX_CPL;
    hputsnpxy(8 + x * hgetcharspace(), 8 + y * hgetlinespace(), 2,
              hanjalist + curchar * 2);
}

void hookhanjabox(int *keycodep, byte *hanjalist, int *curcharp)
{
    int i, n, w, h;
    int curchar = *curcharp;
    long size;
    static void far *image;  /* Must be static! */

    /* Adjust the box size */

    n = strlen(hanjalist) / 2;
    w = min(BOX_CPL, n) * 3;
    h = (n + 9) / 10;
    hsetwindow(&hanjabox, 31, 4, -(w + 1), -(h + 1), HYELLOW, HRED,
               &hanjabox);

    /* Open the box */

    htempcurwindow(&hanjabox);

    if (keycodep == NULL) {
        size = himagesize(0, 0, hgetpwidth(), hgetpheight());
        if ((image = farmalloc(size)) == NULL)
            puterr("Out of memory!", 1);
        hgetimage(0, 0, hgetpwidth(), hgetpheight(), image);

        hclrscr();
        hrectangle(0, 0, hgetmaxpx(), hgetmaxpy(), HWHITE);

        for (i = 0; i < n; i++) puthanja(i, hanjalist);

        hsetreverse((bool)!isreverse());
        puthanja(curchar, hanjalist);
        hsetreverse((bool)!isreverse());
        hlastcurwindow();
        return;
    }

    /* Close the box */

    if (*keycodep == ENTER || *keycodep == ESC) {
        if (*keycodep == ESC) *curcharp = 0, *keycodep = ENTER;
        hputimage(0, 0, image);
        farfree(image);
        hlastcurwindow();
        return;
    }

    /* Output the last character */

    puthanja(curchar, hanjalist);

    /* Move the cursor */

    switch (*keycodep) {
    case LEFTARROW:
        if (curchar > 0) curchar--;
        break;
    case RIGHTARROW:
        if (curchar < n - 1) curchar++;
        break;
    case UPARROW:
        if (curchar >= BOX_CPL) curchar -= BOX_CPL;
        break;
    case DOWNARROW:
        if (curchar < n - BOX_CPL) curchar += BOX_CPL;
        break;
    case HOMEKEY:
        curchar = 0;
        break;
    case ENDKEY:
        curchar = n - 1;
        break;
    }

    /* Output the current character */

    hsetreverse((bool)!isreverse());
    puthanja(curchar, hanjalist);
    hsetreverse((bool)!isreverse());

    /* Update *curcharp */

    *curcharp = curchar;

    hlastcurwindow();
}

int cnvthangul(byte *s)
{
    byte *hanjalist;
    int curchar;
    int keycode;

    hanjalist = code_gethanjalist(s, &curchar);
    if (hanjalist == NULL) return ERROR;

    hookhanjabox(NULL, hanjalist, &curchar);
    do {
        keycode = getxch();
        hookhanjabox(&keycode, hanjalist, &curchar);
    } while (keycode != ENTER);

    code_setcurhanja(s, curchar);  /* s must be Hangul */

    s[0] = hanjalist[curchar * 2];
    s[1] = hanjalist[curchar * 2 + 1];

    code_freehanjalist(hanjalist);  /* hanjalist must be freed */

    return NOERROR;
}

bool hookhgetline(int *keycodep, byte *string, int *curpp, int *lastpp,
                  size_t n)
{
    static bool first;
    bool reprint;
    byte *curpos = string + *curpp;

    lastpp = lastpp;  /* Dummy */

    /* Output the default string */

    if (keycodep == NULL) {
        first = true;
        hsetcolor(HLIGHTCYAN);
        hprintfxy(hwherex() - *curpp, hwherey(), "%-*s", n, string);
        return true;
    } else if (first) {
        first = false;
        hsetcolor(HWHITE);
        hprintfxy(hwherex() - *curpp, hwherey(), "%-*s", n, string);
        return true;
    }

    /* Check if the key code is F8 or F9 */

    if (*keycodep != F8 && *keycodep != F9) return false;

    /* If the character is not a Hangul or a Hanja, */
    /* move the cursor and return                   */

    if (!ishangul1st(curpos, 0)) {
        if (*curpos) (*curpp)++;
        return false;  /* Do not update the input field */
    }

    /* Convert a Hangul to a Hanja or a Hanja to a Hangul */

    reprint = true;
    *curpp += 2;
    switch (*keycodep) {
    case F8:
        if (code_ishanja(curpos))
            code_cnvthanja(curpos, curpos[0], curpos[1]);
        if (ishangul1st(curpos, 0))
            if (cnvthangul(curpos) == ERROR)
                reprint = false;  /* If it was not converted */
        break;
    case F9:
        if (code_ishanja(curpos))
            code_cnvthanja(curpos, curpos[0], curpos[1]);
        else if (ishangul1st(curpos, 0))
            if (cnvthangul(curpos) == ERROR)
                reprint = false;
        break;
    }

    return reprint;  /* Update the input field if reprint is true */
}

void loadhanjatbl(void)
{
    FILE *hjtbl;
    int curchars[N_HANJATBL];

    hjtbl = fopen("hanja.tbl", "rb");
    if (hjtbl == NULL) return;

    if (fread(curchars, sizeof(*curchars), N_HANJATBL, hjtbl) != N_HANJATBL)
        return;

    fclose(hjtbl);

    code_sethanjatbl(curchars);
}

void savehanjatbl(void)
{
    FILE *hjtbl;
    int curchars[N_HANJATBL];

    hjtbl = fopen("hanja.tbl", "wb");
    if (hjtbl == NULL) return;

    code_gethanjatbl(curchars);

    if (fwrite(curchars, sizeof(*curchars), N_HANJATBL, hjtbl) != N_HANJATBL)
        return;

    fclose(hjtbl);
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

    /* Load a Hanja font */

    if (loadhanjafont("hanja.fnt") < NOERROR)
        puterr("HANJA.FNT not found!", 1);

    /* Load the Hanja table */

    loadhanjatbl();

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 15);

    /* Initialize the delay function */

    delay(0);

    /* Define windows and configure the screen */

    define_windows();
    config_screen();

    /* Set the shape and color of the cursor */

    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HYELLOW);

    /* Set hook vectors */

    _hookhangulmodetoggle = hookhangulmodetoggle;
    _hookhanjamodetoggle = hookhanjamodetoggle;
    _hookinsertmodetoggle = hookinsertmodetoggle;
    _hookmistyping = hookmistyping;
    _hookhanjabox = hookhanjabox;
    _hookhgetline = hookhgetline;

    /* Set a default string to the buffer */

    strcpy(buffer, "ìùìÁàp ÷Óñ® ñŸåô ìËø`...");

    /* Set options for the hgetline function, alterable by user */

    _allowmistyping = false;
    _allowfirstdelline = true;
    _endcursor = true;
    _restoreline = true;
    _hanjamode = true;  /* If true, _hangulmode have to be true */

    /* Get a line from keyboard */

    _key.delafter = CTRL_G;
    hgotoxy(1, 2);
    hsetcolor(HLIGHTGRAY);
    hprintf("´a¢ˆáa %dñ®Œa»¡ ñŸåôĞa­A¶a: ", MAXLEN);
    hsetcolor(HWHITE);
    hsetreverse(true);
    hgetline(buffer, MAXLEN);
    hsetreverse(false);

    /* Output results of the input */

    hgotoxy(1, 4);
    hprintf("ñŸåô–E ä>ï»: \"%s\"\n", buffer);
    hprintf(" a»¡ b ñŸåô–E ‹i®A Å¡—a: %#04x\n", _lastkey);

    /* Save the Hanja table */

    savehanjatbl();

    /* Wait for a key with a cursor blinking */

    hsetbkcolor(HRED);
    hprintf("´a¢ ‹i®Aa ’Ÿa­A¶a...");

    hpause();
}

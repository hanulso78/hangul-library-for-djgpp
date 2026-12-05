/* File EX_DETBK.C: An example of autodetecting user's keyboard type */

#include "hanin.h"
#include "haninp.h"
#include "hanlib.h"
#include "hanwout.h"

#define MAXTYPE 4

#define MAXLEN 40

int curtype;
int detectype = 1;

byte *typename[MAXTYPE] = {
    "¸a•·ˆñÂ‰", "–¤é¯¢(KS)", "­A¤é¯¢(390)", "­A¤é¯¢(389)"
};

window_t win[MAXTYPE];

void hookmistyping(void)
{
    /* If any error occurs with the current type,   */
    /* then assume the next keyboard type is valid. */

    if (curtype == detectype) {
        detectype++;
        if (detectype >= MAXTYPE) detectype = 1;
    }
}

void setkbdtype(int type)
{
    if (type == 1) hsethan2board(true);
    else if (type == 2) hsethan390board(true);
    else hsethan389board(true);
}

void detectkbdtype(line_t *type[MAXTYPE])
{
    xkey_t xkey;

    do {
        /* Get a key without waiting */

        getxkey(&xkey);

        /* Set each keyboard types and then                              */
        /* blink the cursor if no input, or process the key input if any */

        for (curtype = 0; curtype < MAXTYPE; curtype++) {
            if (curtype == 0) setkbdtype(detectype);
            else setkbdtype(curtype);
            hsetcurwindow(&win[curtype]);
            line_getln_c(&type[curtype], &xkey);
        }
        hsetcurwindow(DEFWIN);

        /* Output the detected keyboard type */

        hprintfxy(1, 14, "Ñe¸ ˆñÂ‰–E ¤é¯¢: %-11s", typename[detectype]);

        /* Do until ENTER or ESC is pressed */

    } while (!line_isend(type[0]));
}

void main(void)
{
    static byte buffer[MAXTYPE][MAXLEN + 1];
    int i;
    line_t *type[MAXTYPE];

    /* Initialize the library */

    inithanlib(STDMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 15);

    /* Define windows for multi-input */

    hsetwindow(&win[0], 13,  6, -hgetawidth(), -1, HWHITE, HBLUE,    DEFWIN);
    hsetwindow(&win[1], 13,  8, -hgetawidth(), -1, HWHITE, HGREEN,   DEFWIN);
    hsetwindow(&win[2], 13, 10, -hgetawidth(), -1, HWHITE, HMAGENTA, DEFWIN);
    hsetwindow(&win[3], 13, 12, -hgetawidth(), -1, HWHITE, HCYAN,    DEFWIN);

    /* Output messages */

    hsetbkcolor(HDARKGRAY);
    hclrscr();
    hprintf("<< line_... Ðq®Ÿi ·¡¶wÐe Ðe‹i ¸aÌe ¤é¯¢ ¸a•· ˆñÂ‰ µ¹A >>\n\n");
    hprintf("·³b–E Ðe‹i·i ˆñ¬aÐaµa ¸a•··a¡ ¤é¯¢·i ˆñÂ‰Ð º““¡”a.\n");
    hprintf("´a¢ Ðe‹i·¡a ¸a¯¥·¡ ³a‰¡ ·¶“e ¤é¯¢µA  x‰A ·³bÐ ¥¡­A¶a...\n\n");
    for (i = 0; i < MAXTYPE; i++)
        hprintf("%s\n\n", typename[i]);

    /* Set options and a hook vector           */
    /* Note: _fixinputmode must be set to true */

    _hangulmode = true;              /* Hangul only                */
    _fixinputmode = true;            /* To fix Hangul mode         */
    _allowmistyping = false;         /* To activate _hookmistyping */
    _hookmistyping = hookmistyping;  /* To detect mistyping        */

    /* Intialize input */

    for (i = 0; i < MAXTYPE; i++) {
        hsetcurwindow(&win[i]);
        type[i] = line_getln(buffer[i], MAXLEN);
        if (type[i] == NULL) puterr("Out of memory!", 1);
    }
    hsetcurwindow(DEFWIN);

    /* Detect the keyboard type */

    detectkbdtype(type);

    /* Wait for a key */

    hprintf("\n\n´a¢ ‹i®Aa ’Ÿa­A¶a...");
    hpause();
}

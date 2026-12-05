/* File EX_GETXC.C: An example of hgetxch function */

#include <stdlib.h>
#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hanlib.h"
#include "hanin.h"
#include "hanwcord.h"
#include "hanwout.h"

static void usergetln_prockeyinput(int *keycodep, byte *buffer, int *curpp,
                                   int max);

void (*_hookusergetln)(int *keycodep, byte *buffer, int curp);

window_t inputwin, histitlewin, historywin, statuswin;

#ifdef __cplusplus
int min(int value1, int value2)
{
    return ((value1 < value2) ? value1 : value2);
}
#endif

void hookhangulmodetoggle(bool hangulmode)
{
    wputsxy(&statuswin, 1, 1, hangulmode ? " Ðe‹i" : " µw¢…");
}

int usergetln(int x, int y, byte *buffer, int max)
{
    int keycode;
    int curp = 0, lastp;

    if (_hookhangulmodetoggle != NULL) _hookhangulmodetoggle(_hangulmode);
    if (_hookusergetln != NULL) _hookusergetln(NULL, buffer, curp);

    /* Clear the input field */

    hprintfxy(x, y, "%*s", max, "");

    /* Loop */

    hgotoxy(x + curp, y);
    do {
        lastp = curp;

        /* Set a character on the current position to the cursor buffer */
        /* This is effective only if no Hangul is combining.            */

        hsetcursorbuf(buffer + curp);

        /* Get a key input */

        keycode = hgetxch();

        /* Process the key input */

        usergetln_prockeyinput(&keycode, buffer, &curp, max);

        /* Update the input field */

        hgotoxy(x + curp, y);
        hprintfxy(x + min(lastp, curp), y, buffer + min(lastp, curp));
        for (lastp = strlen(buffer); lastp < max; lastp++)
            hprintfxy(x + lastp, y, " ");
    } while (keycode != ENTER && keycode != ESC);

    /* Inactivate the cursor buffer */

    hsetcursorbuf(NULL);

    return keycode;
}

static void usergetln_prockeyinput(int *keycodep, byte *buffer, int *curpp,
                                   int max)
{
    int keycode = *keycodep;
    int curp = *curpp;

    switch (_charkind) {
    case HANCOMBI1ST:  /* Insert 2 byte spaces if possible */
        if (curp <= max - 2) strhins(buffer, curp, max);
        else hclearkeybuf();  /* Ignore */
        break;
    case HANCOMBI:  /* Nothing to do */
        break;
    case HANNULL:  /* Delete 2-byte spaces */
        strndel(buffer, curp, 2);
        break;
    case HANGUL1ST:  /* Store the first Hangul code */
        if (curp <= max - 2) buffer[curp] = keycode;
        break;
    case HANGUL2ND:  /* Store the second Hangul code */
        if (curp <= max - 2) buffer[curp + 1] = keycode;
        if (curp < max - 2) curp += 2;
        break;
    case ASCII:
        if (keycode >= ' ' && keycode < DEL) {  /* If not a control key */
            if (curp <= max - 1) {
                streins(buffer, curp, max);  /* Insert a 1-byte space */
                buffer[curp] = keycode;      /* Store a character     */
                if (curp < max - 1) curp++;  /* Move the current pos  */
            }
        } else switch (keycode) {  /* If a control key */
        case LEFTARROW:
            if (curp > 0 && ishangul2nd(buffer, --curp)) curp--;
            break;
        case RIGHTARROW:
            if (curp < max - 1 && buffer[curp] && ishangul2nd(buffer, ++curp))
                curp++;
            break;
        case BS:
            if (curp > 0)
                if (ishangul2nd(buffer, curp - 1))
                    strhdel(buffer, curp -= 2);
                else strndel(buffer, --curp, 1);
            break;
        case DELKEY:
            strhdel(buffer, curp);
            break;
        case HOMEKEY:
            curp = 0;
            break;
        case ENDKEY:
            curp = strlen(buffer);
            if (curp > max - 1 && ishangul2nd(buffer, --curp)) curp--;
        }
        break;
    }

    /* Call the hook vector */

    if (_hookusergetln != NULL)
        _hookusergetln(keycodep, buffer, curp);

    /* Return the current position */

    *curpp = curp;
}

void hookusergetln(int *keycodep, byte *buffer, int curp)
{
    htempcurwindow(&historywin);

    /* Print the ASCII code of the character */

    if (keycodep == NULL)
        hprintf("None ");
    else hprintf("%04X ", *keycodep);

    /* Print the current position of the cursor */

    hprintf(" %2d  ", curp);

    /* Print the kind of the character */

    switch (_charkind) {
    case HANCOMBI1ST:
        hprintf("%-11s", "HANCOMBI1ST");
        break;
    case HANNULL:
        hprintf("%-11s", "HANNULL");
        break;
    case HANCOMBI:
        hprintf("%-11s", "HANCOMBI");
        break;
    case ASCII:
        hprintf("%-11s", "ASCII");
        break;
    case HANGUL1ST:
        hprintf("%-11s", "HANGUL1ST");
        break;
    case HANGUL2ND:
        hprintf("%-11s", "HANGUL2ND");
        break;
    }

    /* Print the content of the buffer(input field) */

    if (_charkind != HANGUL1ST) hprintf("  \"%s\"", buffer);
    hprintf("\n");

    hlastcurwindow();
}

void main(void)
{
    byte buffer[40 + 1] = "";

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    hallowautoscroll(true);

    /* Set output windows */

    hsetwindow(&histitlewin, 1, 9, -80, -1, YELLOW, BLACK, DEFWIN);
    hsetcurwindow(&histitlewin);
    hsolidbar(1, 1, hgetmaxx(), hgetmaxy(), YELLOW);
    hsetreverse(true);
    hprintf("‹i®A Äá¬á ¢…¸a ¹·ŸA    ·³b ¤áÌá ¶w");

    hsetwindow(&historywin, 1, 10, 80, 24, WHITE, DARKGRAY, DEFWIN);
    wclrscr(&historywin);

    hsetwindow(&statuswin, 1, 25, -80, -1, WHITE, BLACK, DEFWIN);
    hsetcurwindow(&statuswin);
    hsolidbar(1, 1, hgetmaxx(), hgetmaxy(), WHITE);
    hsetreverse(true);

    hsetwindow(&inputwin, 1, 1, 80, 8, WHITE, BLACK, DEFWIN);
    hsetcurwindow(&inputwin);
    hclrscr();

    /* Get a line by the user-defined line input function */

    _hookhangulmodetoggle = hookhangulmodetoggle;
    _hookusergetln = hookusergetln;

    hprintxf("$14c$4b hgetxch Ðq®Ÿi ·¡¶wÐe Ð— ”e¶á ·³b Ðq® ¸b¬÷ µ \n\n");

    hprintf("·³b ¯¡Ðñ: \"%*s\"", 40, "");
    hsetbkcolor(BLUE);
    usergetln(13, 3, buffer, 40);
    hsetbkcolor(BLACK);

    /* Print the result of the input */

    hprintf("\n\n·³b ¶w: \"%s\"\n\n", buffer);
    hprintf("´a¢ ‹i®Aa ’Ÿa­A¶a...");

    _hangulmode = false;
    hgetch();
}

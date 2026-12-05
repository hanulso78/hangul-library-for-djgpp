/* File EX_GNUM.C: An example of the hgetnumdata function */

#include <string.h>

#include "ascii.h"
#include "extkey.h"
#include "hanin.h"
#include "hanlib.h"
#include "hanmeq.h"

#define MAXLEN 20

#define MOULBTN 0x7fff

int moupx, moupy;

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

    left = x2px(hwherex() - curp);
    top = hgetpy();
    right = left + n * _CW->charspace - 1;
    bottom = top + _CW->linespace - 1;

    if (px < left || px > right) return false;
    if (py < top || py > bottom) return false;

    return true;
}

bool hookhgetnumdata(int *keycodep, byte *string, int *curpp, int *lastpp,
                     size_t n)
{
    static bool isfirst;

    /* Dummy to suppress warnings */

    string = string, n = n;

    /* Process the initial call and the first key input */

    if (keycodep == NULL) {  /* Right after hgetdata is called */
        isfirst = true;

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

    switch (*keycodep) {
    case MOULBTN:
        if (checkmouarea(moupx, moupy, *curpp, n))
            break;
        /* In the other area, continue to the next case to quit input */
    case ALT_X:
        *keycodep = ENTER;  /* If *keycodep = ENTER or ESC, quit input */
        break;
    }

    /* If true, hgetdata will update the input field           */
    /* from min(*curpp, *lastpp) to the end.                   */
    /* If nothing to be updated, ie. it is not changed at all, */
    /* just return false.                                      */

    return false;
}

void main(void)
{
    byte buffer[MAXLEN + 1], *picture;
    int result;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    hsetallcolormap();  /* Color mapping */

    /* Clear the entire screen */

    hsetbkcolor(HDARKGRAY);
    hclrscr();

    /* Print message */

    hgotoxy(1, 1);
    hsetcolor(HYELLOW);
    hsetbkcolor(HRED);
    hclrscrxy(1, 1, 80, 1);
    registerhanfont(HAN8GD1);
    hprintf("®Ã¡ ¸aža ·³b ¸å¶w Ðq® hgetnumdata ¯¡Ðñ\n\n");

    hsetcolor(HWHITE);
    hsetbkcolor(HBROWN);
    hclrscrxy(1, 3, 80, 8);
    registerhanfont(DEFHANFONT);
    hprintf("·¡ Ðq®“e ¬w¶w ®Ã¡(µ: 1,234)Ÿi ·³bÐi ® ·¶“e Ðq®¡¬á\n"
            "(1) ­¡®¸ñ ¸÷i ‹¡“w·i ˆa»¡‰¡ ·¶¯s“¡”a.\n"
            "(2) ¤‚¯aÍA·¡¯a ÀáŸ¡Ÿi µÅ¥bÐa‰A Ð–¯s“¡”a(BS, Ctrl-Y)\n");
    hprintf("(3) ¸÷ ®Ã¡Ÿi »¡¸÷Ði ® ·¶¯s“¡”a.\n"
            "(4) ¤áÌáµA ¸á¸w¯¡ ¹Á¶Ãb ¸÷i· ¬åÈ‚·¡ ˆa“wÐs“¡”a.\n"
            "(5) ­¡®¸ñ ·¡ÐaŸi 0·a¡ À¶“e ‹¡“w· ¬åÈ‚·¡ ˆa“wÐs“¡”a.\n\n");

    /* Show the mouse */

    meq_init(MOU_ARROW);
    mou_show();

    /* Set the shape and color of the cursor */

    hsetbufcursor(FRAMECURSOR, FRAMECURSOR, HYELLOW);

    /* Set hook vectors */

    _hookhwaitkey = hookhwaitkey;
    _hookhgetnumdata = hookhgetnumdata;

    /* Set options of the hgetnumdata, alterable by user */

    _filltailblankzero = true;
    _numdataleftjustify = false;
    _cuttail = false;

    /* Set a picture form */

    picture = "#9,999,999.999";

    /* Set a default number to a buffer                      */
    /* Note: strlen(buffer) must be greater                  */
    /*       than strlen(picture) - (number of commas) = 12! */

    strcpy(buffer, "1234.5      ");

    /* Get numeric data */

    hsetbkcolor(HLIGHTGRAY);
    hprintf("‹A¸÷ ´·¯¢(picture form) : %s\n", picture);
    hprintf("¬w¶w ®Ã¡Ÿi ·³bÐa­A¶a  : ");

    hsetbkcolor(HBLACK);
    result = hgetnumdata(buffer, picture);

    /* Print result */

    hsetbkcolor(HLIGHTGRAY);
    if (result < NOERROR) hprintf("\n¸÷ ®Ã¡µA µ¡ŸAˆa ·¶¯s“¡”a.\n");
    else {
        hprintf("\n¤áÌáµA ¸á¸w–E ¶w      : ");
        hsetbkcolor(HBLACK);
        hprintf("%s\n", buffer);
    }

    /* Wait for a key */

    hsetbkcolor(HRED);
    hprintf("´a¢ ‹i®Aa  a¶¯a ¶E½¢ ¤áËe·i ’Ÿa­A¶a...");
    hpause();
}

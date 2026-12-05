/* File EX_LDF24.C: An example of loading fonts */

#include "ascii.h"
#include "hanfnt24.h"
#include "hanlib.h"

DEFCHARSIZE(CHARSIZE24)  /* Set 24 size fonts to the default */

typedef void (*attrfunc_t)(bool flag);

char *fontname[] = {
    " ¡w¹¡ÁA  FNG24_HAN7MD1  FNG24_ENGAUX1 ",
    " ‰¡—¢ÁA  FNG24_HAN7GD1  FNG24_ENGAUX2 ",
    " ¬‘¢‰ÁA  FNG24_HAN5GD1  FNG24_ENGAUX2 ",
};

byte *text[] = {
    " Îaº… ‹i© ¬a¶w µ ",
    "",
    " µ«e Ðe‹i ´aŸq”a¶… ¶Ÿ¡ ˆw¬e ",
    " Turbo C ÐeœaÏa¡ 24x24 Ðe‹i ",
    " !@#$%^&*()_+|~ABCDEFGHIJKLMNabcdefghijklmn ",
    " ˆaˆˆ¡ˆÁˆá‰A‰a‰‰¡‰Á‰áŠAŠaŠŠ¡ŠÁŠá‹A‹a‹‹¡ ",
    " ˆbˆ‚ˆ¢ˆÂˆâ‰B‰b‰‚‰¢‰Â‰âŠBŠbŠ‚Š¢ŠÂŠâ‹B‹b‹‚‹¢ ",
};

attrfunc_t attrfunc[] = {
    hsetbold24, hsetoutline24, hsetthreed24, hsetfaint24, hsetshadow24,
    hsetframe24, hsetblock24, hsetreverse24, hsetunder24,
};


void hputxsxy(int x, int y, int charcolor, int attrcolor, attrfunc_t attrfunc,
              byte *s)
{
    int color = hgetcolor();

    attrfunc(true);
    hsetcolor(attrcolor);
    hputsxy(x, y, s);
    attrfunc(false);

    hsetoutputmode(OVERLAP24);
    hsetcolor(charcolor);
    hputsxy(x, y, s);
    hsetoutputmode(OVERWRITE24);

    hsetcolor(color);
}

void display_text(int fontnum)
{
    int i;

    hsettextjustify(CENTER_TEXT);

    hsetcolor(HYELLOW), hsetbkcolor(HRED);
    hputsxy(hgetmaxx() / 2, 3, fontname[fontnum]);

    hsetcolor(HWHITE), hsetbkcolor(HCOLOR(1 + fontnum));
    for(i = 0; i < sizeof(text) / sizeof(*text); i++)
        hputsxy(hgetmaxx() / 2, 5 + i, text[i]);

    hsetbkcolor(HYELLOW), hsetcolor(HBLUE);
    hputsxy(hgetmaxx() / 2, 14, " ­¢¬÷ ¬a¶w µ ");

    _blockheight = hgetlinespace() / 2;
    for(i = 0; i < sizeof(attrfunc) / sizeof(*attrfunc); i++) {
        hsetcolor(HWHITE), hsetbkcolor(HCOLOR(1 + i));
        attrfunc[i](true);
        hputsxy(hgetmaxx() / 2, 16 + i,
                " Ð ¸á¢… ­¡´·ˆwµA Ñ×Ñ¥·¡ »¡¡e... "
                "I'm on the top of the world lookin'... ");
        attrfunc[i](false);
    }
    hsetbkcolor(HBLACK);

    hputxsxy(hgetmaxx() / 2, hgetmaxy() - 6, HRED, HYELLOW, hsetthreed24,
             " ·³ÁA ‹i¸a ");
    hputxsxy(hgetmaxx() / 2, hgetmaxy() - 4, HBLUE, HWHITE, hsetoutline24,
             " ÉA–Ÿ¡ ‹i¸a ");
    hputxsxy(hgetmaxx() / 2, hgetmaxy() - 2, HLIGHTCYAN, HYELLOW,
             hsetunder24, " ¯aÍA·¡¯a¤aŸi ’Ÿa¡e ¸q¯¡  ñÂ““¡”a. ");
}

void main(void)
{
    int c, fontnum = -1;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(HIRESSTDMODE, HANSVGA1024LO, NULL, NULL);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in 1024x768x16 mode!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* Load fonts */

    if (loadhanfont24(0, "han7md1.f24", HINFO7X2X3) < NOERROR)
        puterr("Font cannot be loaded!", 1);
    if (loadauxfont24(0, "engaux1.f24") < NOERROR)
        puterr("Font cannot be loaded!", 1);
    if (loadhanfont24(1, "han7gd1.f24", HINFO7X2X2) < NOERROR)
        puterr("Font cannot be loaded!", 1);
    if (loadauxfont24(1, "engaux2.f24") < NOERROR)
        puterr("Font cannot be loaded!", 1);
    if (loadhanfont24(2, "han5gd1.f24", HINFO5X2X2) < NOERROR)
        puterr("Font cannot be loaded!", 1);

    /* Print usage */

    hputspxy(4, 4, "ESC ¹·ža");

    /* Main loop */

    do {
        /* Change the Hangul font */

        switch (fontnum = ++fontnum % 3) {
        case 0: changehanfont(0);
                changeauxfont(0);
                break;
        case 1: changehanfont(1);
                changeauxfont(1);
                break;
        case 2: changehanfont(2);
                changeauxfont(1);
                break;
        }

        /* Display text */

        display_text(fontnum);

        /* When space bar pressed, pause displaying */

        if ((c = getkey()) == ' ') while (!keypressed());

    } while (c != ESC);
}

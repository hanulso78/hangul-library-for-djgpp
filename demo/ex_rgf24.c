/* File EX_RGF24.C: An example of registering font segments */

#include "ascii.h"
#include "hanfntsg.h"
#include "hanlib.h"

DEFCHARSIZE(CHARSIZE24_FSG)  /* Set 24 size font segments to the default */

typedef void (*attrfunc_t)(bool flag);

char *fontname[] = {
    " ¡w¹¡ÁA  FSG24_HGMJ  FSG24_ENMJ ",
    " ‰¡—¢ÁA  FSG24_HGGT  FSG24_ENGT ",
    " ¬‘¢‰ÁA  FSG24_HGSM  FSG24_ENSS ",
    " Ï©‹¡ÁA  FSG24_HGPG  FSG24_ENPG ",
};

byte *text[] = {
    " Font Segment Type ‹i© ¬a¶w µ ",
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

    inithanlib(HIRESSTDMODE, HANSVGA1024LO, FSG24_DEFHAN, FSG24_DEFENG);
    if (hgraphresult() < NOERROR)
        puterr("This program runs ONLY in 1024x768x16 mode!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* Print usage */

    hputspxy(4, 4, "ESC ¹·ža");

    /* Main loop */

    do {
        /* Change the Hangul font */

        switch (fontnum = ++fontnum % 4) {
        case 0: registerhanfont(FSG24_HGMJ);
                registerengfont(FSG24_ENMJ);
                break;
        case 1: registerhanfont(FSG24_HGGT);
                registerengfont(FSG24_ENGT);
                break;
        case 2: registerhanfont(FSG24_HGSM);
                registerengfont(FSG24_ENSS);
                break;
        case 3: registerhanfont(FSG24_HGPG);
                registerengfont(FSG24_ENPG);
                break;
        }

        /* Display text */

        display_text(fontnum);

        /* When space bar pressed, pause displaying */

        if ((c = getkey()) == ' ') while (!keypressed());

    } while (c != ESC);
}

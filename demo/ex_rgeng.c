/* File EX_RGENG.C: An example of the registerengfont function */

#include "ascii.h"
#include "hanlib.h"

char *engfont_title[13] = {
    " µw¢… Îaº… ¡w¹¡ ¥¢¬å 1 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… Îaº… ¡w¹¡ ¥¢¬å 2 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… Îaº… ¡w¹¡ ¥¢¬å 3 (Ðe‹i ”e¤éÁA¶w) ",
    " µw¢… Îaº… ¡w¹¡ ¥¢¬å 4 (Ðe‹i ”e¤éÁA¶w) ",
    " µw¢… Îaº… ‰¡—¢ ¥¢¬å 5 (Ðe‹i ”e¤éÁA¶w) ",
    " µw¢… Îaº… ¡w¹¡ ¥¢¬å 6 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… Îaº… ‰¡—¢ ”e¬å 6 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ ¡w¹¡ ¥¢¬å 1 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ ‰¡—¢ ”e¬å 2 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ ¬wÀñ¸a    3 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ ÐaÀñ¸a    4 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ ·¡È‰Ÿ¢    5 (Ðe‹i ”a¤éÁA¶w) ",
    " µw¢… ¥¡¹¡ Ï©‹¡ÁA    6 (Ðe‹i ”a¤éÁA¶w) ",
};

char *engfont_name[13] = {
    " Îaº…¡w: ENGMD1  ",
    " Îaº…¡w: ENGMD2  ",
    " Îaº…¡w: ENGMD3  ",
    " Îaº…¡w: ENGMD4  ",
    " Îaº…¡w: ENGGD5  ",
    " Îaº…¡w: ENGMD6  ",
    " Îaº…¡w: ENGGS6  ",
    " Îaº…¡w: ENGAUX1 ",
    " Îaº…¡w: ENGAUX2 ",
    " Îaº…¡w: ENGAUX3 ",
    " Îaº…¡w: ENGAUX4 ",
    " Îaº…¡w: ENGAUX5 ",
    " Îaº…¡w: ENGAUX6 ",
};

char *msg[7] = {
    " ŠŠ·e¢…¸a   : ",
    " ·E‰Â¬å¢…¸a : ",
    " 3Àa¶¥¢…¸a  : ",
    " ÓaŸ¥¢…¸a   : ",
    " ·qµw¢…¸a   : ",
    " µb¬w¢…¸a   : ",
    " £»º‰¢…¸a   : ",
};

void display_text(int fontnum)
{
    int i, attrnum;

    hsettextjustify(CENTER_TEXT);

    hsetreverse(true);
    hsetbkcolor(HWHITE), hsetcolor(HRED);
    hputsxy(hgetmaxx() / 2, 3, engfont_title[fontnum]);
    hsetreverse(false);
    hsetcolor(HWHITE), hsetbkcolor(HBLACK);
    hputsxy(hgetmaxx() / 2, 4, engfont_name[fontnum++]);

    hsetreverse(true);
    hsetbkcolor(HBLACK), hsetcolor(HYELLOW);
    hputsxy(hgetmaxx() / 2, 6, "--------<< ¥¡É·¢…¸a >>--------");
    hsetreverse(false);

    hsetcolor(HWHITE), hsetbkcolor(_colormap[1 + fontnum % 7]);
    for (i = 0; i < 128; i++)
        _eputchxy(i, 9 + i % 64, 8 + i / 64);

    hsetreverse(true);
    hsetbkcolor(HBLACK), hsetcolor(HYELLOW);
    hputsxy(hgetmaxx() / 2, 11, "--------<< ¥eÑw¢…¸a >>--------");
    hsetreverse(false);

    hsetcolor(HWHITE), hsetbkcolor(_colormap[1 + fontnum % 7]);
    for (attrnum = 0; attrnum < 7; attrnum++) {
        hnormattr();
        switch (attrnum) {
        case 0: hsetbold(true);
                break;
        case 1: hsetoutline(true);
                break;
        case 2: hsetthreed(true);
                break;
        case 3: hsetfaint(true);
                break;
        case 4: hsetshadow(true);
                break;
        case 5: hsetreverse(true);
                break;
        case 6: hsetunder(true);
                break;
        }

        hgotoxy(1, 13 + attrnum);
        hputs(msg[attrnum]);
        hputs(" 0123456789 ");
        hputs("ABCDEFGHIJKLMNOPQRSTUVWXYZ ");
        hputs("abcdefghijklmnopqrstuvwxyz ");
    }
    hnormattr();

    hsetunder(true);
    hsetcolor(HLIGHTCYAN), hsetbkcolor(HBLACK);
    hputsxy(hgetmaxx() / 2, hgetmaxy() - 2,
            " ¯aÍA·¡¯a¤aŸi ’Ÿa¡e ¸q¯¡  ñÂ““¡”a. ");
    hsetunder(false);
}

void main(void)
{
    int c, fontnum = -1;

    /* Initialize the library, Fix-Res Mode, Autodetecting */

    inithanlib(FIXRESMODE, HANDETECT, HAN8GD1, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not run in MDA, CGA or EGA!", 1);

    /* Color mapping */

    hsetallcolormap();

    /* Print usage */

    hputsxy(1, 1, "ESC ¹·ža");

    /* Main loop */

    do {
        /* Change the English font */

        registerhanfont(HAN8GD1);
        registerauxfont(NULL);  /* Cancel use of ENGAUXx font */

        switch (fontnum = ++fontnum % 13) {
        case 0:  registerengfont(ENGMD1);
                 break;
        case 1:  registerengfont(ENGMD2);
                 break;
        case 2:  registerengfont(ENGMD3);
                 registerhanfont(HAN212GD1);
                 break;
        case 3:  registerengfont(ENGMD4);
                 registerhanfont(HAN212GD1);
                 break;
        case 4:  registerengfont(ENGGD5);
                 registerhanfont(HAN212GD1);
                 break;
        case 5:  registerengfont(ENGMD6);
                 break;
        case 6:  registerengfont(ENGGS6);
                 break;
        case 7:  registerauxfont(ENGAUX1);
                 break;
        case 8:  registerauxfont(ENGAUX2);
                 break;
        case 9:  registerauxfont(ENGAUX3);
                 break;
        case 10: registerauxfont(ENGAUX4);
                 break;
        case 11: registerauxfont(ENGAUX5);
                 break;
        case 12: registerauxfont(ENGAUX6);
                 break;
        }

        /* Display text */

        display_text(fontnum);

        /* When space bar pressed, pause displaying */

        if ((c = getkey()) == ' ') while (!keypressed());

    } while (c != ESC);
}

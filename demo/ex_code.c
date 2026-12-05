/* File EX_CODE.C: An example to use various codes */

#include <string.h>

#include "extkey.h"
#include "hancode.h"
#include "hanin.h"
#include "hanlib.h"

void codetest_put(void)
{
    int i, bkcolor;
    byte item[80], content[80];
    static struct {
        code_t *code;
        byte *name;
    } codes[] = {
        {NULL,           "¬åÈ‚ Å¡—a¡w    Š¹¡  "},
        {CODE_KSSM,      "<F1> KSSM      ¹¡ĞsÑw"},
        {CODE_KS,        "<F2> KS        µÅ¬÷Ñw"},
        {CODE_IYGKS,     "<F3> ·¡´¡‹¡ KS µÅ¬÷Ñw"},
        {CODE_COMMON,    "<F4> ¬w¶w/¬q¥¡ ¹¡ĞsÑw"},
        {CODE_SAMSUNG,   "<F5> ¬q¬÷      ¹¡ĞsÑw"},
        {CODE_GOLDSTAR,  "<F6> ‹q¬÷/KS   ¹¡ĞsÑw"},
        {CODE_OLDKS,     "<F7> ŠKS      ¹¡ĞsÑw"},
        {CODE_DKBII,     "<F8> •¡Œ§¡ II ¹¡ĞsÑw"},
        {CODE_7BITFIXED, "<F9> 7§¡Ëa     µÅ¬÷Ñw"},
    };
    static byte *message[] = {
        "ÓeĞeĞe‹i  —a¢…Ğe‹i    Ğe¸a    TG Ëb®   KS Ëb® ",
        "ĞeœaÏa¡  ²w²w­â±â  äŞ÷ÛèUâĞ  ÔÔ¨ÔÔú  ÚQÚRÜçİA",
        "ÇÑ¶óÇÁ·Î     x      ÓŞùÛÚÅÏĞ     x      £Á£Â¨ç©±",
        "ÇÑ¶óÇÁ·Î     x      ÓŞùÛÚÅÏĞ  ­°­É­¯®½  £Á£Â¨ç©±",
        "ĞeœaÏa¡  ²w²w­â±â     x         x         x    ",
        "Ìd˜`Ë`™   ®u®u©á­á     x         x         x    ",
        "øD¤@÷@¥€  ÚWÚWÕÁÙÁ     x         x         x    ",
        "ğE¼AïA½¡  ÒVÒVÍâÑâ     x         x         x    ",
        "ød˜`÷`™   ®u®u©á­á     x         x         x    ",
        "}uhG}giW     x         x         x         x    ",
    };
    static byte *line[] = {
        "TG ‰á¬å ¢…¸a              KS ‰á¬å ¢…¸a            ",
        "ÔÚÔÂÔ¿ÔÉÔËÔ»ÔÖÔÒÔ·ÔÕÔÑÔ¸  Û£Û¨Û¤Û®Û³Û¯Û£ÛÔÛ¯ÛÈÛÑÛÁ",
        "  x     x     x     x     ¦£¦¨¦¤¦®¦³¦¯¦£¦Ô¦¯¦È¦Ñ¦Á",
        "­û­ã­à­ê­ì­Ü­÷­ó­Ø­ö­ò­Ù  ¦£¦¨¦¤¦®¦³¦¯¦£¦Ô¦¯¦È¦Ñ¦Á",
    };

    /* Backup the background color */

    bkcolor = hgetbkcolor();

    /* Print out various characters of codes */

    for (i = 0; i <= 9; i++) {
        if (i == 0) hsetbkcolor(HRED);
        else if (codes[i].code == code_get()) hsetbkcolor(HBLUE);
        else hsetbkcolor(HBLACK);

        code_cnvts(code_get(), CODE_KSSM, item, codes[i].name);
        if (i == 0) code_cnvts(code_get(), CODE_KSSM, content, message[i]);
        else strcpy(content, message[i]);
        hprintxfxy(1, 1 + i, "$14c%s$c %s\n", item, content);
    }

    /* Print out line characters */

    for (i = 0; i <= 3; i++) {
        if (i == 0) hsetbkcolor(HRED);
        else if (codes[i].code == code_get()) hsetbkcolor(HBLUE);
        else hsetbkcolor(HBLACK);

        code_cnvts(code_get(), CODE_KSSM, item, codes[i].name);
        if (i == 0) code_cnvts(code_get(), CODE_KSSM, content, line[i]);
        else strcpy(content, line[i]);
        hprintxfxy(1, 12 + i, "$14c%s$c %s\n", item, content);
    }

    /* Restore the background color */

    hsetbkcolor(bkcolor);
}

bool hookhgetline(int *keycodep, byte *string, int *curpp, int *lastpp,
                  size_t n)
{
    static isfirst = false;
    static code_t *codes[] = {
        CODE_KSSM, CODE_KS, CODE_IYGKS, CODE_COMMON, CODE_SAMSUNG,
        CODE_GOLDSTAR, CODE_OLDKS, CODE_DKBII, CODE_7BITFIXED,
    };

    /* Dummy expressions to suppress warnings */

    curpp = curpp, n = n;

    /* Skip the first and second callings */

    if (keycodep == NULL) return (isfirst = true, false);
    else if (isfirst) return (isfirst = false, false);

    /* Convert the characters in the input field */

    if (*keycodep >= F1 && *keycodep <= F9) {
        code_cnvts(codes[(*keycodep - F1) >> 8], code_get(), string, string);
        code_set(codes[(*keycodep - F1) >> 8]);
        codetest_put();
    }

    /* Force to reprint out the entire input field */

    return (*lastpp = 0, true);
}

void main(void)
{
    byte buffer[41] = "";

    inithanlib(FIXRESMODE, HANDETECT, HAN212GD1, ENGMD3);
    hsetallcolormap();

    /* Register TG and KS special characters */

    registerhgrfont(HGR1);  /* TG's */
    registerkssfont(KSS1);  /* KS's */

    if (loadhanjafont("hanja.fnt") < NOERROR) {
        hprintf("Ğe¸a ¸aÑw·¡ ´ô¯s“¡”a.\n");
        hprintf("Ñe¸ —¡BÉ¡Ÿ¡µA hanja.fntˆa ·¶´á´¡ Ğs“¡”a.\n");
        hprintf("´a¢ ‹i®Aa ’Ÿa¯³¯¡µ¡.\n");
        pause();
    }

    hprintxfxy(1, 25, "$7c%s", "7§¡Ëa µÅ¬÷Ñw·e '”aŸeÅ¡—aÔš7§¡Ëa' ¥eÑÅ e·¡ "
               "ˆa“w. ‹a µb¥eÑÅ‰Á »¢¸ó ·³Â‰b·e ¦‰ˆa.");

    codetest_put();

    _hookhgetline = hookhgetline;
    _restoreline = false;
    _allowcanceldelline = false;

    hgotoxy(1, 18);
    hprintf("·³b ¯¡Ğñ: ");
    hsetbkcolor(HDARKGRAY);
    hgetline(buffer, 30);
    hsetbkcolor(HBLACK);

    hprintf("\n\n           \"%s\"\r", buffer);
    code_set(CODE_KSSM);
    hprintf("·³b ¶w:\n\n");
    hprintf("´a¢ ‹i®Aa ’Ÿa­A¶a...");

    _hangulmode = false;
    hgetch();
}

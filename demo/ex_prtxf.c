/* File EX_PRTXF.C: An example for hprintxf... functions */

#include <dos.h>
#include "ascii.h"
#include "extkey.h"
#include "hanlib.h"
#include "hanwout.h"

#define MAXEXAM (sizeof(xfmt_page) / sizeof(*xfmt_page))

void xfmt_page1(void);
void xfmt_page2(void);
void xfmt_page3(void);
void xfmt_page4(void);
void xfmt_page5(void);
void xfmt_page6(void);
void xfmt_page7(void);
void xfmt_page8(void);
void xfmt_page9(void);

window_t win_maintitle, win_page, win_status;

void (*xfmt_page[])(void) = {
    xfmt_page1, xfmt_page2, xfmt_page3, xfmt_page4, xfmt_page5,
    xfmt_page6, xfmt_page7, xfmt_page8, xfmt_page9,
};

void xfmt_page1(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$16l\n");
    hsetoutputmode(OVERWRITE_ENLARGE);
    hsetenlarge(1, 2);
    hprintxf("$0b$6a >>> É·Ðs ¬á¯¢/­¢¬÷ Â‰b‹¡ hprintxf... Ðq® <<< $40l\n");
    hprintxf("");
    hsetoutputmode(OVERWRITE);

    hprintxf("$g$18l$2f$3f");
    hprintxf("    $14chprintxf... Ðq®$c“e ‹¡¹¥· hprintf... Ðq®Ÿi Ðe "
             "Àa¶¥ ‘¼‰A ¤i¸å¯¡Ç¥ ¬¡¶… ‹¡“w·i ¹A‰·Ðs“¡”a. ");
    hprintxf("·¡ŸqÐaµa $11cÑÂ¸w ¬á¯¢(e$14cx$11ctended $14cf$11cormat)$c"
             "·¡œa“e ·¡ ‹¡“w·e ‹¡¹¥· ¢…¸aµi ¬á¯¢ Â‰bµA $11cˆb¹· ­¢¬÷");
    hprintxf("$11c ¬é¸÷ ‹¡“w·i É·Ðs$cÐ º‘·a¡°á, ¥¢¸sÐe ­¢¬÷ ¬é¸÷·¡ Ï©¶aÐe "
             "¢…¸aµi Â‰bµA ­¡¶a–A“e ®~¯³µa º‰ ¦…œ·· Å¡—aŸi ");
    hprintxf("$13c”e Ðe– º‰$cµA { º““¡”a.\n");
    hprintxf("    ·¡“e ¡¡—e ­¢¬÷—i·i hprintxf...· ¬á¯¢ »¡¸÷ ¢…¸aµi µA¬á "
             "¬é¸÷Ði ® ·¶´á¬á ¥i•¡· ­¢¬÷ ¬é¸÷ Ðq®—i·i ³i Ï©¶aˆa ");
    hprintxf("´ô´á»¡‰¡, ”á¦‰´á ‹a ¬é¸÷ Ðq® Ñ¡Â‰¡ ·¥Ð ¬e¬e·¡ ½¡ˆ¹v”å "
             "¢…¸aµi—i·¡ Ðaa· ¢…¸aµi¡ ¡¡´a»¡‹¡ ˜¢…·³“¡”a.\n");
    hprintxf("(µa‹¡¬á $11c­¢¬÷$c·e ¬‚¬w/¢…¸a­¢¬÷/‹i©/Äá¬á¶áÃ¡ —w·i É·Ëi·q)\n");
    hprintxf("$g$f$1f");

    hprintxf("\n$0b$6a Å¡—aœ··¡ º‰´á—a“e ¯© $24l\n");
    hprintxf("$g$16l");
    hprintxf(" hprintf(\"Å¡—aœ··¡\");\n");
    hprintxf(" hsetcolor(HYELLOW);\n");
    hprintxf(" hsetoutline(true);\n");
    hprintxf(" hprintf(\"¸÷ i\");\n");
    hprintxf(" hsetoutline(false);\n");
    hprintxf(" hsetcolor(HWHITE);\n");
    hprintxf(" hprintf(\"º‰´á—iŒa?\");\n");

    hsetoutputmode(OVERWRITE_ENLARGE);
    hsetenlarge(2, 2);
    hprintfpxy(190, 296, "=>");
    hsetoutputmode(OVERWRITE);
    hprintxfxy(30, 20,
               "hprintxf(\"Å¡—aœ··¡ $$14c$$1a¸÷ i$$a$$c º‰´á—iŒa?\");\n");
    hprintxfxy(30, 22, "$13cÂ‰b ‰i‰Á$c Å¡—aœ··¡ $14c$1a¸÷ i$a$c º‰´á—iŒa?");
}

void xfmt_page2(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$18l");
    hprintxf("\n$0b$6a hprintxf... Ðq® ¬a¶w¤ó $24l\n");
    hprintxf("$g$2f$3f");
    hprintxf("hprintxf...· ¬a¶w¤ó·e ‹¡¥¥¸â·a¡ hprintf... Ðq®µÁ "
             "µÅ¸åÓ¡ •··©Ðs“¡”a.\n");
    hprintxf("(µ¶A¡, ¸÷i(text justify) ‹¡“w·e ¹A‰·Ða»¡ ´g¯s“¡”a.)\n");
    hprintxf("»b, hprintxf == hprintf, hprintxfxy == hprintfxy, hprintxfpxy "
             "== hprintfpxy\n");
    hprintxf("·¡ Ðq®—i·e ‹¡¹¥· ¬á¯¢ %...µA $11cÂˆa¡$c "
             "ÑÂ¸w ¬á¯¢ $14c$$...$cŸi ¹A‰·Ðs“¡”a.\n");
    hprintxf("$5a$0f$1f$12cº·! %...·¡ ¸åˆ–A´á Â‰b–I ¢…¸aµi· Á·‹©·¡ˆa "
             "255¢…¸aŸi Á¡‰ÁÐa¡e À‚·± ´e »±!\n");
    hprintxf("$g$f$1f");

    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ ¢…¤ó $24l\n");
    hprintxf("$14c$$[+|-][$4fn$5f]$4fspec$5f\n");
    hprintxf("$11c +,-$c: ¬á¯¢· ‹¡“w·i ˆbˆb on, off¯¡Ç±(¬—œ¢Ða¡e +)\n");
    hprintxf("$11c   $4fn$5f$c: ¬á¯¢·¡ ÂáÐa“e ´·· ®Ã¡"
             "(0~32767, ¬—œ¢Ða¡e -1)\n");
    hprintxf("$11c$4fspec$5f$c: ¬á¯¢ »¡¸÷(format specifier), "
             "º´á»¥ ‹¡“w·i ®Ð—Ðq\n");

    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ ¬a¶w µ $24l\n");
    hprintxf("$13cÅ¡—a$c hprintxf(\"Ëb¸÷ ¦¦… $$14c$$5aˆw¹¡$$a$$c· µ\");\n");
    hprintxf("$13cÂ‰b$c Ëb¸÷ ¦¦… $14c$5aˆw¹¡$a$c· µ\n");
    hprintxf("$13c¬é¡w$c $11c$$14c$c->‘¡œe¬‚ ¬é¸÷, "
             "$11c$$c$c->Ñ¡Â‰ ·¡¸å· ¬‚·a¡ ÑÅ¶¥\n");
    hprintxf("$6x$11c$$5a$c->£»º‰ ¬é¸÷, $11c$$a$c->¸÷¬w ­¢¬÷·a¡ ÑÅ¶¥"
             "(”e, $$5aˆa £»º‰¡ ¸÷·–A´ö·i ‰w¶)\n");
}

void xfmt_page3(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$22l");
    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ »¡¸÷ ¢…¸a· ¹·ŸA $24l\n");
    hprintxf("$13c¢…¸a ‹¡“w ¬é¡w$24l\n");
    hprintxf("  $14ca$c  ¢…¸a ­¢¬÷($11ca$cttribute)·i ¬é¸÷(hsetbold, "
             "hsetunder, ...)\n");
    hprintxf("  $14cf$c  ‹i©($11cf$cont)·i ¬é¸÷(register...font)\n");
    hprintxf("  $14cc$c  ¸å‰w¬‚(foreground $11cc$color)·i ¬é¸÷(hsetcolor)\n");
    hprintxf("  $14cb$c  ¤‰w¬‚($11cb$cackground color)·i ¬é¸÷(hsetbkcolor)\n");
    hprintxf("  $14cl$c  Ð—ˆe($11cl$cinespace)·i ¬é¸÷(_CW->linespace, "
             "hsetlinespace)\n");

    hprintxf("\n  $14cx$c  Äá¬á $11cx$c ¶áÃ¡ ¬é¸÷(hgotoxy)\n");
    hprintxf("  $14cy$c  Äá¬á $11cy$c ¶áÃ¡ ¬é¸÷(hgotoxy)\n");
    hprintxf("  $14cm$c  Ñe¸ ¶áÃ¡ ‹¡º… 8¤wÐ· Äá¬á ·¡•·($11cm$cove)\n");
    hprintxf("  $14cd$c  $$mµA¬á Äá¬á ·¡•· ˆáŸ¡($11cd$cistance) ¬é¸÷\n");

    hprintxf("\n  $14cg$c  ¸åµb¸â($11cg$clobal)/»¡µb¸â(local) ­¢¬÷ ¬é¸÷ "
             "µa¦ »¡¸÷\n");
    hprintxf("  $14c$$$c  '$11c$$$c' ¢…¸aŸi Â‰b\n");
}

void xfmt_page4(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$17l");
    hprintxf("\n$0b$6a ¢…¸a ­¢¬÷ ¬é¸÷ ¬á¯¢ $24l\n");
    hprintxf("¢…¤ó: $14c$$[$4fn$5f]a\n");
    hprintxf("   $11c$4fn$5f$c: haddattrxf Ðq®µA ·Ð —w¢–E "
             "$11c¢…¸a ­¢¬÷ ¤åÑ¡$c(0~9)\n");
    hprintxf("$7x¬—œ¢Ða¡e ¸÷¬w(normal) ­¢¬÷·a¡ ¬é¸÷. "
             "»b, ¡¡—e ¢…¸a ­¢¬÷·i ¹AˆáÐq.\n");
    hprintxf("\n$0b$6a haddattrxf Ðq®µA ·Ðe ­¢¬÷ —w¢ $24l\n");
    hprintxf("µ) haddattrxf(hsetbold, XFMT_NEW);     "
             "-> ŠŠ·e ­¢¬÷ —w¢   -> $14c$$0a\n");
    hprintxf("    haddattrxf(hsetoutline, XFMT_ADD);  "
             "-> ·E‰Â¬å ­¢¬÷ —w¢ -> $14c$$1a\n");
    hprintxf("    haddattrxf(hsetthreed, XFMT_ADD);   "
             "-> 3Àa¶¥ ­¢¬÷ —w¢  -> $14c$$2a\n");
    hprintxf("    haddattrxf(hsetfaint, XFMT_ADD);    "
             "-> ÓaŸ¥ ­¢¬÷ —w¢   -> $14c$$3a\n");
    hprintxf("    haddattrxf(hsetshadow, XFMT_ADD);   "
             "-> ·qµw ­¢¬÷ —w¢   -> $14c$$4a\n");
    hprintxf("    haddattrxf(hsetunder, XFMT_ADD);    "
             "-> £»º‰ ­¢¬÷ —w¢   -> $14c$$5a\n");
    hprintxf("    haddattrxf(hsetreverse, XFMT_ADD);  "
             "-> µb¬w —w¢        -> $14c$$6a\n");
    hprintxf("$g$2f$3f");
    hprintxf("\n    ¶áµÁ ˆ{·¡ Ða¡e, XFMT_NEW¡ $11cÂAÁ¡ —w¢–E ­¢¬÷·i "
             "0$c·a¡ Ða‰¡ XFMT_ADD¡ $11cÂˆa–E ­¢¬÷$c·e 1, 2, 3, ...· "
             "¤åÑ¡Ÿi ˆx¯s“¡”a. ");
    hprintxf(" e´¢ ·¡ ®…¬áŸi ¤aŽˆáa —w¢¯¡Ç¥ ­¢¬÷ ¹·ŸAŸi ”iŸ¡Ða¡e, "
             "­¢¬÷ ¤åÑ¡•¡ ˆá‹¡µA ˜aœa ®…¬áˆa ¤aŽó“¡”a. ");
    hprintxf("—w¢–A»¡ ´g·e ­¢¬÷·e ¯©Ð— Ìa·©µA ¸åÑa Ÿ·Ça–A»¡ ´g·a£a¡ "
             "·©¹·· $11c¬a¶w¸a ¬åÈ‚¸â Ÿ·Ça$cœa‰¡ Ði ® ·¶¯s“¡”a. ");
    hprintxf("·¡œý‰A ­¢¬÷·¡ —w¢–A¡e ·¡Ò¦Èá hprintxf...µA $$a ¬á¯¢·i "
             "¬a¶wÐi ® ·¶¯s“¡”a.");
    hprintxf("$g$f$1f");
}

void xfmt_page5(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$18l");
    hprintxf("\n$0b$6a ‹i© —w¢ ¬á¯¢ $24l\n");
    hprintxf("¢…¤ó: $14c$$[$4fn$5f]f\n");
    hprintxf("   $11c$4fn$5f$c: haddfontxf Ðq®µA ·Ð —w¢–E $11c‹i© ¤åÑ¡"
             "$c(0~9)\n");
    hprintxf("$7x¬—œ¢Ða¡e 0¤å ‹i©·i —w¢Ðq\n");
    hprintxf("\n$0b$6a haddfontxf Ðq®µA ·Ðe ‹i© —w¢ $24l\n");
    hprintxf("µ) haddfontxf(registerhanfont, HAN212GD1, XFMT_NEW);"
             "-> Ðe‹i ¨iœ© —w¢ -> $14c$$0f\n");
    hprintxf("    haddfontxf(registerengfont, ENGGD5, XFMT_ADD);   "
             "-> µw¢… ‰¡—¢ÁA —w¢ -> $14c$$1f\n");
    hprintxf("    haddfontxf(registerhanfont, HAN10MD1, XFMT_ADD); "
             "-> Ðe‹i ¡w¹¡ÁA —w¢ -> $14c$$2f\n");
    hprintxf("    haddfontxf(registerengfont, ENGMD1, XFMT_ADD);   "
             "-> µw¢… ¡w¹¡ÁA —w¢ -> $14c$$3f\n");
    hprintxf("    haddfontxf(registerauxfont, ENGAUX5, XFMT_ADD);  "
             "-> ·¡È‰Ÿ¢ÁA —w¢¶w  -> $14c$$4f\n");
    hprintxf("    haddfontxf(registerauxfont, NULL, XFMT_ADD);     "
             "-> ·¡ÉIŸ¢ÁA Ð¹A¶w  -> $14c$$5f\n");

    hprintxf("$g$2f$3f");
    hprintxf("\n    ¶áµÁ ˆ{·¡ Ða¡e, XFMT_NEW¡ $11cÂAÁ¡ —w¢–E ‹i©·i "
             "0$c·a¡ Ða‰¡ XFMT_ADD¡ $11cÂˆa–E ‹i©$c·e 1, 2, 3, ...· "
             "¤åÑ¡Ÿi ˆx¯s“¡”a. ");
    hprintxf(" e´¢ ·¡ ®…¬áŸi ¤aŽˆáa —w¢¯¡Ç¥ ‹i© ¹·ŸAŸi ”iŸ¡Ða¡e, "
             "‹i© ¤åÑ¡•¡ ˆá‹¡µA ˜aœa ®…¬áˆa ¤aŽó“¡”a. ");
    hprintxf("—w¢–A»¡ ´g·e ‹i©·e ¯©Ð— Ìa·©µA ¸åÑa Ÿ·Ça–A»¡ ´g·a£a¡ "
             "·©¹·· $11c¬a¶w¸a ¬åÈ‚¸â Ÿ·Ça$cœa‰¡ Ði ® ·¶¯s“¡”a. ");
    hprintxf("·¡œý‰A ‹i©·¡ —w¢–A¡e ·¡Ò¦Èá hprintxf...µA $$f ¬á¯¢·i "
             "¬a¶wÐi ® ·¶¯s“¡”a.");
    hprintxf("$g$f$1f");
}

void xfmt_page6(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$18l");
    hprintxf("\n$0b$6a ¬‚¬w/Ð—ˆe ¬é¸÷ ¬á¯¢ $24l\n");
    hprintxf("¢…¤ó: $14c$$[$4fn$5f]c$c $11c¸å‰w¬‚$c·i ¬‚¬w ¤åÑ¡ $11c$4fn$5f$c"
             "(0~32767)·a¡ ¬é¸÷Ðq\n");
    hprintxf("$13x¬—œ¢Ða¡e Ñ¡Â‰ ·¡¸å· ¸å‰w¬‚·a¡ ÑÅ¶¥–Q\n");
    hprintxf("$7x$14c$$[$4fn$5f]b$c $11c¤‰w¬‚$c·i ¬‚¬w ¤åÑ¡ $11c$4fn$5f$c"
             "(0~32767)·a¡ ¬é¸÷Ðq\n");
    hprintxf("$13x¬—œ¢Ða¡e Ñ¡Â‰ ·¡¸å· ¤‰w¬‚·a¡ ÑÅ¶¥–Q\n");
    hprintxf("$7x$14c$$[$4fn$5f]l$c $11cÐ—ˆe$c·i $11c$4fn$5f$c·a¡ ¬é¸÷Ðq\n");
    hprintxf("$13x¬—œ¢Ða¡e Ñ¡Â‰ ·¡¸å· Ð—ˆe·a¡ ÑÅ¶¥–Q\n");

    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ ¬a¶w µ $24l\n");
    hprintxf("¬‚¬w ¥e‰w: $13cÅ¡—a$c hprintxf(\"·¡œý‰A"
             "$$14c$$1b¤aŽá´ö”aˆa$$b$$c”a¯¡¶¥œ”¡...\\n\");\n"
             "$12x$13cÂ‰b$c ");
    hprintxf("·¡œý‰A$14c$1b¤aŽá´ö”aˆa$b$c”a¯¡¶¥œ”¡...$24l\n");
    hprintxf("Ð—ˆe ¥e‰w: $13cÅ¡—a$c "
             "hprintxf(\"·¡ º‰·e Ðe Äe ˆe‰b\\n·¡ º‰·e – Äe ˆe‰b$$32l\\n$$l"
             "\"\n$26x\"µa‹¥ ”a¯¡ ¶¥œ”¡\\n a»¡ b º‰...\\n\");$24l\n"
             "$12x$13cÂ‰b$c ");
    hprintxf("$g$16l");
    hprintxf("·¡ º‰·e Ðe Äe ˆe‰b\n$17x·¡ º‰·e – Äe ˆe‰b$32l\n$l"
             "$17xµa‹¥ ”a¯¡ ¶¥œ”¡\n$17x a»¡ b º‰...\n");
}

void xfmt_page7(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$18l");
    hprintxf("\n$0b$6a Äá¬á ¶áÃ¡ ¬é¸÷ ¬á¯¢ $24l\n");
    hprintxf("¢…¤ó: $14c$$[$4fn$5f]x$c Äá¬á· $11cx ¶áÃ¡$cŸi $11c$4fn$5f$c"
             "(1~hgetmaxx())·a¡ ¬é¸÷Ðq(¬—œ¢Ða¡e ¶¥¸ñ)\n");
    hprintxf("$7x$14c$$[$4fn$5f]y$c Äá¬á· $11cy ¶áÃ¡$cŸi $11c$4fn$5f$c"
             "(1~hgetmaxy())·a¡ ¬é¸÷Ðq(¬—œ¢Ða¡e ¶¥¸ñ)$24l\n");
    hprintxf("$7x$14c$$$4fn$5fm$c    a»¡ b Â‰b ¢…¸aµA¬á Äá¬áŸi "
             "$11c$4fn$5f$c(1~9)·a¡ ¸÷Ð»¥ ¤wÐ··a¡\n"
             "$13xº´á»¥ ˆáŸ¡ eÇq $11c·¡•·$c¯¡Ç±\n");
    hprintxfxy(71, 6, "$12l$11c7  8  9$c$2m$5d$4m\\ | /"
               "$2m$5d$4m$11c4$c- $14c$4fn$5f$c -$11c6$c"
               "$2m$5d$4m/ | \\$2m$5d$4m$11c1  2  3\n");
    hprintxf("$7x$14c$$$4fn$5fd$c   »¢Ò· $$m ¬á¯¢µA¬á ·¡•·Ði $11cˆáŸ¡"
             "(Äe ®)$cŸi »¡¸÷\n$13x($$m·¡ ®Ð—–A¡e ˆáŸ¡“e 1¡ ÑÅ¶¥–Q)\n");

    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ ¬a¶w µ $24l\n");
    hprintxf("Äá¬á ¶áÃ¡ »¡¸÷: $13cÅ¡—a$c "
             "hprintxf(\"$$10x|<-10¤å¼ Äe\\n\");\n"
             "$17x$13cÂ‰b$c ");
    hprintxf("$31x|<-10¤å¼ Äe\n");
    hprintxf("$22x$7c123456789012345678901$24l\n");
    hprintxf("Äá¬á ¬w” ·¡•·: $13cÅ¡—a$c hprintxf(\"$$14c$$1b$$6m$$6mÐe"
             "$$2m$$4m$$4mœa$$2m$$6m$$6mÏa\"\n"
             "$31x\"$$8m$$6m$$6m¡$$4d$$6mÐe‹i œa·¡§aœáŸ¡\");\n");
    hprintxf("$g$16l");
    hprintxf("$17x$13cÂ‰b$c ");
    hprintxf("$14c$1b$6m$6mÐe$2m$4m$4mœa$2m$6m$6mÏa$8m$6m$6m¡"
             "$4d$6mÐe‹i œa·¡§aœáŸ¡");
}

void xfmt_page8(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$18l");
    hprintxf("\n$0b$6a ‹¡Èa ¬á¯¢ $24l\n");
    hprintxf("¢…¤ó: $14c$$[+|-]g$c $11c+$c·¡¡e ¬é¸÷ˆt·e $11c¸åµb¸â(global)"
             "$c·±.\n$15x»b, Ðq® Ñ¡Â‰ ·¡ÒµA•¡ ‹a Òa‰Áˆa q·q.\n");
    hprintxf("$15x$11c-$c·¡¡e ¬é¸÷ˆt·e $11c»¡µb¸â(local)$c·±.\n"
             "$15x»b, Ñ¡Â‰ ·¡ÒµA“e ¡¡—e ¬é¸÷ˆt·¡ Ñ¡Â‰ ·¡¸å ¬wÈ¡ ¶¥¬w "
             "¥¢Šá–Q.\n");
    hprintxf("$15x+/-Ÿi ¬—œ¢Ða¡e +¡ ˆeº–Q($$g == $$+g).\n");
    hprintxf("$15xÐaa· ¬á¯¢ ¢…¸aµi µA¬á ˆa¸w  a»¡ b $$g ¬á¯¢ e Òa‰Á "
             "·¶·q.\n");
    hprintxf("$15x$11c$$g ¬á¯¢·¡ ¸åÑa ´ô“e$c ¬á¯¢ ¢…¸aµi · ¬é¸÷ˆt—i·e "
             "$11c»¡µb¸â$c·±.$24l\n");
    hprintxf("$7x$14c$$$$$c      '$$' ¢…¸aŸi Â‰bÐq.\n");

    hprintxf("\n$0b$6a ÑÂ¸w ¬á¯¢ ¬a¶w µ $24l\n");
    hprintxf("$13cÅ¡—a$c "
             "hprintxf(\"$$1a»¡µb­¢¬÷\");\n"
             "$6xhprintxf(\"¶¥œ”¡\");\n"
             "$6xhprintxf(\"$$g$$1a¸åµb­¢¬÷\");\n"
             "$6xhprintxf(\"$$14c‰­¢q·q\");$24l\n");
    hprintxf("$13cÂ‰b$c ");
    hprintxf("$1a»¡µb­¢¬÷");
    hprintxf("¶¥œ”¡");
    hprintxf("$g$1a¸åµb­¢¬÷");
    hprintxf("$14c‰­¢q·q");
    hprintxf("$g$a");
}

void xfmt_page9(void)
{
    hsetcurwindow(&win_page);
    hclrscr();

    hprintxf("$g$16l");
    hprintxf("\n$0b$6a ¬a¶w¸a ÑÂ¸w ¬á¯¢(£¡·¥¯¢ ¬á¯¢ ˆa¡À‹¡) $24l\n");
    hprintxf("  ¬å´å: extern void (*$14c_hookxfmt$c)(bool $11cenable$c, "
             "int $11cnum$c, char $11cxfmt$c);\n");
    hprintxf("$11cenable$c: +/-ˆt, +·¡¡e true, -·¡¡e false(¬—œ¢¯¡ true)\n");
    hprintxf("   $11cnum$c: $4fn$5fˆt, 0~32767(¬—œ¢¯¡ -1)\n");
    hprintxf("  $11cxfmt$c: £¡·¥¯¢ ¬á¯¢ »¡¸÷ ¢…¸a(µw¢…¸a, ”­¡¢…¸a Š¥i "
             "·¶·q)$30l\n");

    hprintxf("$0b$6a ˆa¡À‹¡ Ðq®· µ $24l\n");

    hprintxf("$g$14l");
    hprintxf("void hookxfmt(bool enable, int num, char xfmt)\n");
    hprintxf("{\n");
    hprintxf("    if (xfmt == 'D') delay(num);\n");
    hprintxf("    else if (xfmt == 'S') {\n");
    hprintxf("        if (enable) sound(num);\n");
    hprintxf("        else nosound();\n");
    hprintxf("    }\n");
    hprintxf("}$24l\n");
    hprintxf("$13c¬éÃ¡$c _hookxfmt = hookxfmt;$30l\n");

    hprintxf("$g$16l");
    hprintxf("$0b$6a ¬a¶w¸a ÑÂ¸w ¬á¯¢· ¬a¶w µ $24l\n");

    hprintxf("$13cÅ¡—a$c hprintxf(\"$$500S$$500D$$-S\");\n");
    hprintxf("$13cÂ‰b$c '«¢~~'\n");
    hprintxf("$500S$500D$-S");
}

void hookxfmt(bool enable, int num, char xfmt)
{
    switch (xfmt) {
    case 'D':
        delay(num);
        break;
    case 'S':
        if (enable) sound(num);
        else nosound();
        break;
    }
}

void main(void)
{
    int c, n;

    /* Initialize the library */

    inithanlib(FIXRESMODE, HANDETECT, HAN8GD1, DEFENGFONT);
    if (hgraphresult() < NOERROR)
        puterr("This program does not support MDA or CGA!", 1);
    hsetallcolormap();

    /* Initialize delay function */

    delay(0);

    /* Add attributes and fonts to the extended formats */

    haddattrxf(hsetbold, XFMT_NEW);     /* $0a */
    haddattrxf(hsetoutline, XFMT_ADD);  /* $1a */
    haddattrxf(hsetthreed, XFMT_ADD);   /* $2a */
    haddattrxf(hsetfaint, XFMT_ADD);    /* $3a */
    haddattrxf(hsetshadow, XFMT_ADD);   /* $4a */
    haddattrxf(hsetunder, XFMT_ADD);    /* $5a */
    haddattrxf(hsetreverse, XFMT_ADD);  /* $6a */

    haddfontxf((void (*)())registerhanfont, HAN212GD1, XFMT_NEW); /* $0f */
    haddfontxf((void (*)())registerengfont, ENGGD5, XFMT_ADD);    /* $1f */
    haddfontxf((void (*)())registerhanfont, HAN10MD1, XFMT_ADD);  /* $2f */
    haddfontxf((void (*)())registerengfont, ENGMD1, XFMT_ADD);    /* $3f */
    haddfontxf((void (*)())registerauxfont, ENGAUX5, XFMT_ADD);   /* $4f */
    haddfontxf((void (*)())registerauxfont, NULL, XFMT_ADD);      /* $5f */

    /* Set the hook vector for user-specified extended formats */

    _hookxfmt = hookxfmt;

    /* Define output windows */

    hsetwindow(&win_maintitle, 1, 1, 80, 1, HYELLOW, HBLUE, DEFWIN);
    hsetwindow(&win_page, 1, 2, 80, 24, HWHITE, HDARKGRAY, DEFWIN);
    hsetwindow(&win_status, 1, 25, 80, 25, HWHITE, HMAGENTA, DEFWIN);

    /* Configure the main title window and the status window */

    hsetcurwindow(&win_maintitle);
    hclrscr();
    hprintxf("$14cÑÂ¸w ¬á¯¢(extended format)$c Â‰b µ¹A: EX_PRTXF");
    hsettextjustify(RIGHT_TEXT);

    hsetcurwindow(&win_status);
    hclrscr();
    hprintxfxy(1, 1, "$14c<PgDn>$c ”a·q ÑÁ¡e  $14c<PgUp>$c ·¡¸å ÑÁ¡e  "
               "$14c<1>$c~$14c<9>$c »¡¸÷ ÑÁ¡e");
    hprintxfxy(71, 1, "$14c<ESC>$c ¹·ža");

    hsetcurwindow(&win_page);
    registerhanfont(HAN212GD1);
    registerengfont(ENGGD5);

    /* Display some examples */

    n = 0;
    do {
        hsetcurwindow(&win_maintitle);
        hprintfxy(80, 1, "(%d/%d)", n + 1, MAXEXAM);

        xfmt_page[n]();

        c = getxch();
        if (n < MAXEXAM - 1 && c == PGDNKEY) n++;
        else if (n > 0 && c == PGUPKEY) n--;
        else if (c >= '1' && c <= '9') n = c - '1';
    } while (c != ESC);
}

/* File DISPTEXT.INC: A Text Display Subroutine */

char *fontname[6] = {
    "    Á¡¬÷10¤é ¡w¹¡ÁA     HAN10MD1  ",
    "  Á¡¬÷8¤é ‰¡—¢ÁA ¥¢¬å   HAN8GD1   ",
    " Á¡¬÷4¤é ¯¥‰¡—¢ÁA ”e¬å  HAN412GS1 ",
    "  Á¡¬÷2¤é ¨iœ© ¡w¹¡   HAN212MD1 ",
    "  Á¡¬÷2¤é ¨iœ© ‰¡—¢   HAN212GD1 ",
    "  Á¡¬÷1¤é ¬‘¢‰ÁA ‰¡—¢   HAN113GD1 ",
};

static byte *spec[] = {
    " Ðe œa Ïa ¡ ·  ¬a ´· ",
    "",
    " ¬a¶w ÄñÌa·©œá: Èá¥¡ C 2.0, ¥©œ…—a C++ ",
    " »¡¶¥ ¡A¡¡Ÿ¡ ¡¡•I: Small, Medium, Compact, Large ¡¡•I »¡¶¥ ",
    " »¡¶¥ §¡—¡µ¡ ¥¡—a: HGC(ÐáÇIŸ¡¯a), EGA, VGA, SuperVGA, ¸a•· ˆñÂ‰ ",
    " »¡¶¥ Ð¬w•¡: 640x350, 640x400, 640x480, 800x600, 1024x768 ",
    " »¡¶¥ ¬‚¬w: ”e¬‚, 16¬‚, 256¬‚, 32768¬‚ ",
    " »¡¶¥ Ðe‹i Å¡—a: ¬w¶w ¹¡ÐsÑw Å¡—a, TG Å¡—a(NKP Ðe‹i), KSSM Å¡—a ",
    " ¸w/¸â¸ ˆa“wÐe ‹¡¥¥¸â·¥ Ðe‹i/µw¢… ¸aÑw: ´ñ¬å–E 14/13¹· ",
};


void display_text(int fontnum)
{
    int i;

    hsettextjustify(CENTER_TEXT);

    hsetreverse(true);
    hsetbkcolor(HWHITE), hsetcolor(HRED);
    hputsxy(hgetmaxx() / 2, 3, fontname[fontnum]);
    hsetreverse(false);

    hsetcolor(HWHITE), hsetbkcolor(_colormap[1 + fontnum]);
    for(i = 0; i < sizeof(spec) / sizeof(*spec); i++)
        hputsxy(hgetmaxx() / 2, 5 + i, spec[i]);

    hsetcolor(HLIGHTCYAN), hsetbkcolor(HBLACK);
    hsetunder(true);
    hputsxy(hgetmaxx() / 2, hgetmaxy() - 2,
            " ¯aÍA·¡¯a¤aŸi ’Ÿa¡e ¸q¯¡  ñÂ““¡”a. ");
    hsetunder(false);
}

/* File EX_UTF8.C: An example of the UTF-8 conversion (DJGPP port) */

/*
 *      The library works in the Johab code.  code_hantoutf8 and
 *      code_utf8tohan (hanutf8.h) convert strings from and to UTF-8, so
 *      that a program can read and write UTF-8 text files.
 *
 *      This example writes some lines to UTF8.TXT in UTF-8, reads the file
 *      back and shows it.  A UTF-8 file given on the command line is shown
 *      instead.
 *
 *      UTF-8 master of ex_utf8.c (convert with src/tools/u2johab.py).
 */

#include <stdio.h>
#include <string.h>

#include "hanlib.h"
#include "hanutf8.h"

static const char *lines[] = {
    "Ðe‹i œa·¡§aœáŸ¡ ÐeœaÏa¡ 3.0",
    "÷Óñ®µÁ ‹¡Ñ¡•¡ –S“¡”a: ÜçÜèÜé ÙjÙi Ùß ÙY",
    "{¸a: ˆA A ”A „a „¡ „á",
    NULL
};

int main(int argc, char *argv[])
{
    static byte utf[512], han[512];
    const char *name = (argc > 1) ? argv[1] : "UTF8.TXT";
    FILE *fp;
    int i;

    /* Write the lines in UTF-8 */

    if (argc <= 1) {
        fp = fopen(name, "wb");
        if (fp == NULL) return 1;
        for (i = 0; lines[i] != NULL; i++) {
            code_hantoutf8(utf, (const byte *)lines[i], sizeof(utf));
            fprintf(fp, "%s\r\n", utf);
        }
        fclose(fp);
    }

    inithanlib(FIXRESMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    registerkssfont(KSS1);         /* Fonts of the KS symbols */
    loadhanjafont("hanja.fnt");    /* and of the Hanja        */
    hclrscr();
    hprintf("%s Ìa·©· ¶w (UTF-8 -> ¹¡ÐsÑw)\n\n", name);

    /* Read the file and show it */

    fp = fopen(name, "rb");
    if (fp == NULL) puterr("Cannot open the file", 1);
    while (fgets((char *)utf, sizeof(utf), fp) != NULL) {
        utf[strcspn((char *)utf, "\r\n")] = '\0';
        code_utf8tohan(han, utf, sizeof(han));
        hprintf("%s\n", han);
    }
    fclose(fp);

    hprintf("\n´a¢ ‹i®Aa ’Ÿa­A¶a...");
    hgetch();
    return 0;
}

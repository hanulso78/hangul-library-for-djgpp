/* File VPCX.C: An example for displaying a 16/256 color PCX file */

#include <ctype.h>
#include <time.h>

#include "hanlib.h"

#include "vpcx.h"

#define REPEAT 5

#define X0 0  /* The origin of the horizontal position */
#define Y0 0  /* The origin of the vertical position   */

/* Reduce the size of the near heap in the small data models         */
/* to make more far heap so that this program be executed in the IDE */

#ifdef __SMALL__ || __MEDIUM__
unsigned _heaplen = 4096;
#endif

int (*pcx_openfile)(pcxinfo_t *pcxinfo, char *filename);
int (*pcx_readfile)(const pcxinfo_t *pcxinfo, int px, int py);
void (*pcx_setcolormap)(const pcxinfo_t *pcxinfo);

struct {
    initmode_t initmode;
    int hanmode;
    int width, height, ncolors;
} modeinfo[] = {
    {STDMODE,      HANVGA,            640,  349,  16},
    {STDMODE,      HANEGA,            640,  350,  16},
    {STDMODE,      HANVGA,            640,  399,  16},
    {FIXRESMODE,   HANVGA640X400,     640,  400,  16},
    {STDMODE,      HANVGA,            640,  480,  16},
    {HIRESSTDMODE, HANSVGA800LO,      800,  600,  16},
    {HIRESSTDMODE, HANSVGA1024LO,    1024,  768,  16},
    {HIRESSTDMODE, HANSVGA1280LO,    1280, 1024,  16},
    {STDMODE,      HANVGA320HI,       320,  200, 256},
    {HIRESSTDMODE, HANSVGA640HI,      640,  399, 256},
    {HIRESSTDMODE, HANSVGA640X400HI,  640,  400, 256},
    {HIRESSTDMODE, HANSVGA640HI,      640,  480, 256},
    {HIRESSTDMODE, HANSVGA800HI,      800,  600, 256},
    {HIRESSTDMODE, HANSVGA1024HI,    1024,  768, 256},
    {HIRESSTDMODE, HANSVGA1280HI,    1280, 1024, 256},
};

int pcx_unpackfile(pcxinfo_t *pcxinfo, char *filename, int x0, int y0)
{
    int result;

    /* Open the PCX file and check its header */

    result = pcx_openfile(pcxinfo, filename);
    if (result < NOERROR) {
        pcx_closefile(pcxinfo);
        return result;
    }

    /* Set the palette to the PCX color map */

    pcx_setcolormap(pcxinfo);

    /* Read and display the PCX file */

    result = pcx_readfile(pcxinfo, x0, y0);

    /* Close the PCX file */

    pcx_closefile(pcxinfo);

    return result;
}

int main(int argc, char *argv[])
{
    char *pcxfile;
    int i;
    int result;
    pcxinfo_t pcxinfo;
    clock_t start, end;

    /* Check for arguments */

    if (argc < 2) puterr("Usage: vpcx pcxfile", 0);
    pcxfile = argv[1];

    /* Check the PCX file */

    result = pcx_checkfile(&pcxinfo, pcxfile);
    if (result < NOERROR) puterr(pcx_geterrormsg(result), 1);
    if (pcxinfo.xsize > 1280 || pcxinfo.ysize > 1024)
        puterr("Picture size too large", 1);

    /* Initialize the library according to the size of the picture */

    LINK_EGA_all();   /* For <=  800x600x16  */
    LINK_E1K_all();   /* For >= 1024x768x16  */
    LINK_V32_all();   /* For ==  320x200x256 */
    LINK_VGA_all();   /* For >=  640x400x256 */
    LINK_SVGA_all();  /* For Hi-Res modes    */
    for (i = 0; i < sizeof(modeinfo) / sizeof(*modeinfo); i++) {
        if (pcxinfo.xsize <= modeinfo[i].width &&
            pcxinfo.ysize <= modeinfo[i].height &&
            pcxinfo.ncolors <= modeinfo[i].ncolors) {
            inithan(modeinfo[i].initmode, modeinfo[i].hanmode, DEFHANFONT,
                    DEFENGFONT);
            break;
        }
    }
    if (hgraphresult() < NOERROR)
        puterr("This program requires VGA or compatibles!", 1);
    SELECT_all(AUTOSELECT);

    /* In the tweaked 640x400x16 mode the EGA/VGA palettes are set to RGBI   */
    /* coding(only 16 possible colors) rather than RrGgBb coding(64 possible */
    /* colors) which is the default setting of the other 16 color modes.     */
    /* Therefore the VGA palette in that mode must be reset to RrGgBb        */
    /* coding, so that the palette be implemented correctly.                 */

    if (_hanmode == HANVGA640X400) {
        hresetpalette();        /* Reset the EGA palette to RrGgBb coding */
        hresetallrgbpalette();  /* Reset the VGA palette to RrGgBb coding */
    }

    /* Set function pointers */

    switch (pcxinfo.ncolors - 1) {
    case MAXLOCOLOR:
        pcx_openfile = pcx16_openfile;
        pcx_readfile = pcx16_readfile;
        pcx_setcolormap = pcx16_setcolormap;
        break;
    case MAXMIDCOLOR:
        pcx_openfile = pcx256_openfile;
        pcx_readfile = pcx256_readfile;
        pcx_setcolormap = pcx256_setcolormap;
        break;
    default:
        return 1;
    }

    /* Unpack the PCX file several times */

    start = clock();
    for (i = 0; i < REPEAT; i++) {
        result = pcx_unpackfile(&pcxinfo, pcxfile, X0, Y0);
        if (result < NOERROR) puterr(pcx_geterrormsg(result), 1);
    }
    end = clock();

    /* Print result */

    hsetcolor(pcx_getwhite(&pcxinfo));    /* Set to the brightest color */
    hsetbkcolor(pcx_getblack(&pcxinfo));  /* Set to the darkest color   */
    hgotoxy(1, hgetmaxy() - 2);

    hprintf("%dx%dx%d\n", pcxinfo.xsize, pcxinfo.ysize, pcxinfo.ncolors);
    hprintf("%s Š¹¡\n", pcxinfo.isplanar ? "Planar" : "Packed Pixel");
    hprintf("%dÒA ¤e¥¢ ¯¡ˆe %.2fÁ¡", REPEAT, (end - start) / CLK_TCK);

    /* Wait for a key */

    pause();

    return 0;
}

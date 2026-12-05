/*
 *      File SVGATEST.C
 *      Super VGA & VESA BIOS Tester
 *      Written by Inkeon Lim
 */

#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "extkey.h"
#include "hanlib.h"
#include "hansvga.h"


svgainfo_t far *svga;

char *chipfamily[] = {
    "Unknown", "VESA", "ARKx000", "ATI18800", "ATI28800", "ATI68800", "AVGA",
    "CL-GD510/520", "CL-GD54xx/62xx/754x", "CL-GD64xx", "ET3000", "ET4000AX",
    "ET4000/W32", "KS82C605", "M3121", "OTI08x", "OTI0x7", "RTG310x",
    "TVGA8800BR", "TVGA8800CS", "TVGA8900", "WD90C00", "WD90Cxx", "User",
};

struct chiprev_t {
    int ID;
    char *name;
} chiprev[] = {
    {SVGACHIP_UNKNOWN,     "Unknown chip"},
    {SVGACHIP_VESA,        "VESA"},
    {SVGACHIP_ARK1000VL,   "ARK1000VL"},
    {SVGACHIP_ATI18800,    "18800, VGAWONDER V3"},
    {SVGACHIP_ATI18800_1,  "18800-1, VGAWONDER V4/V5"},
    {SVGACHIP_ATI28800_2,  "28800-2, VGAWONDER+ (V6)"},
    {SVGACHIP_ATI28800_4,  "28800-4, VGAWONDER (1MB)"},
    {SVGACHIP_ATI28800_5,  "28800-5, VGAWONDER (1MB)/XL"},
    {SVGACHIP_ATI28800_6,  "28800-6, VGAWONDER XL24"},
    {SVGACHIP_ATI68800_3,  "ATI68800-3(mach32)"},
    {SVGACHIP_ATI68800_6,  "ATI68800-6(mach32)"},
    {SVGACHIP_ATI68800LX,  "ATI68800LX(mach32)"},
    {SVGACHIP_ATI68800AX,  "ATI68800AX(mach32)"},
    {SVGACHIP_ATI68800DX,  "ATI68800DX(mach32)"},
    {SVGACHIP_ATI88800GX,  "ATI88800GX(mach64)"},
    {SVGACHIP_ATI88800CX,  "ATI88800CX(mach64)"},
    {SVGACHIP_AVGA2,       "AVGA2"},
    {SVGACHIP_CLGD5X0,     "CL-GD510/520"},
    {SVGACHIP_CLGD6X0,     "CL-GD610/620"},
    {SVGACHIP_CLGD5410,    "CL-GD5410"},
    {SVGACHIP_CLGD6410,    "CL-GD6410"},
    {SVGACHIP_CLGD6412,    "CL-GD6412"},
    {SVGACHIP_CLGD6416,    "CL-GD6416"},
    {SVGACHIP_CLGD6420,    "CL-GD6420"},
    {SVGACHIP_CLGD6440,    "CL-GD6440"},
    {SVGACHIP_CLGD5401,    "CL-GD5401(AVGA1)"},
    {SVGACHIP_CLGD5402,    "CL-GD5402(AVGA2)"},
    {SVGACHIP_CLGD5402r1,  "CL-GD5402r1"},
    {SVGACHIP_CLGD5420,    "CL-GD5420"},
    {SVGACHIP_CLGD5420r1,  "CL-GD5420r1"},
    {SVGACHIP_CLGD5422,    "CL-GD5422"},
    {SVGACHIP_CLGD5424,    "CL-GD5424"},
    {SVGACHIP_CLGD5425,    "CL-GD5425"},
    {SVGACHIP_CLGD5426,    "CL-GD5426"},
    {SVGACHIP_CLGD5428,    "CL-GD5428"},
    {SVGACHIP_CLGD5429,    "CL-GD5429"},
    {SVGACHIP_CLGD6205,    "CL-GD6205"},
    {SVGACHIP_CLGD6215,    "CL-GD6215"},
    {SVGACHIP_CLGD6225,    "CL-GD6225"},
    {SVGACHIP_CLGD6235,    "CL-GD6235"},
    {SVGACHIP_CLGD6245,    "CL-GD6245"},
    {SVGACHIP_CLGD5430,    "CL-GD5430/5440"},
    {SVGACHIP_CLGD5432,    "CL-GD5432"},
    {SVGACHIP_CLGD5434,    "CL-GD5434"},
    {SVGACHIP_CLGD5436,    "CL-GD5436"},
    {SVGACHIP_CLGD7541,    "CL-GD7541"},
    {SVGACHIP_CLGD7542,    "CL-GD7542"},
    {SVGACHIP_CLGD7543,    "CL-GD7543"},
    {SVGACHIP_CLGD7548,    "CL-GD7548"},
    {SVGACHIP_ET3000,      "ET3000AX/BX/BP"},
    {SVGACHIP_ET4000AX,    "ET4000AX"},
    {SVGACHIP_ET4000W32,   "ET4000/W32"},
    {SVGACHIP_ET4000W32i,  "ET4000/W32i"},
    {SVGACHIP_ET4000W32p,  "ET4000/W32p"},
    {SVGACHIP_KS82C605,    "KS82C605"},
    {SVGACHIP_M3121,       "M3121"},
    {SVGACHIP_OTI037C,     "OTI-037C"},
    {SVGACHIP_OTI057,      "OTI-057"},
    {SVGACHIP_OTI067,      "OTI-067"},
    {SVGACHIP_OTI077,      "OTI-077"},
    {SVGACHIP_OTI083,      "OTI-083"},
    {SVGACHIP_OTI087,      "OTI-087"},
    {SVGACHIP_TVGA8800BR,  "TVGA8800BR"},
    {SVGACHIP_TVGA8800CS,  "TVGA8800CS"},
    {SVGACHIP_TVGA8900C,   "TVGA8900C"},
    {SVGACHIP_TVGA9000,    "TVGA9000"},
    {SVGACHIP_TVGA8900CL,  "TVGA8900CL(TVGA8900D)"},
    {SVGACHIP_TVGA9000i,   "TVGA9000i"},
    {SVGACHIP_TVGA8900CXr, "TVGA8900CXr"},
    {SVGACHIP_TLCD9100B,   "TLCD9100B"},
    {SVGACHIP_TGUI9420,    "TGUI9420"},
    {SVGACHIP_TVGALX8200,  "TVGALX8200"},
    {SVGACHIP_TGUI9400CXi, "TGUI9400CXi"},
    {SVGACHIP_TLCD9320,    "TLCD9320"},
    {SVGACHIP_PVGA1A,      "PVGA1A"},
    {SVGACHIP_WD90C00,     "WD90C00"},
    {SVGACHIP_WD90C10,     "WD90C10"},
    {SVGACHIP_WD90C11,     "WD90C11"},
    {SVGACHIP_WD90C20,     "WD90C20"},
    {SVGACHIP_WD90C20A,    "WD90C20A"},
    {SVGACHIP_WD90C22,     "WD90C22"},
    {SVGACHIP_WD90C24,     "WD90C24"},
    {SVGACHIP_WD90C26A,    "WD90C26A"},
    {SVGACHIP_WD90C30,     "WD90C30"},
    {SVGACHIP_WD90C31,     "WD90C31"},
    {SVGACHIP_WD90C33,     "WD90C33"},
    {SVGACHIP_WD90C35,     "WD90C35"},
    {SVGACHIP_USER,        "User chip"},
};

struct mode_t {
    char *name;
    int width, height;
    unsigned maxcolors;
} modes[] = {
    {"640x400x256",    640,  400, 255},
    {"640x480x256",    640,  480, 255},
    {"800x600x16",     800,  600,  15},
    {"800x600x256",    800,  600, 255},
    {"1024x768x16",   1024,  768,  15},
    {"1024x768x256",  1024,  768, 255},
    {"1280x1024x16",  1280, 1024,  15},
    {"1280x1024x256", 1280, 1024, 255},
    {"", 0, 0, 0},
    {"", 0, 0, 0},
    {"640x480x32K",    640,  480, 32767 },
    {"640x480x64K",    640,  480, 65535U},
    {"800x600x32K",    800,  600, 32767 },
    {"800x600x64K",    800,  600, 65535U},
    {"1024x768x32K",  1024,  768, 32767 },
    {"1024x768x64K",  1024,  768, 65535U},
    {"1280x1024x32K", 1280, 1024, 32767 },
    {"1280x1024x64K", 1280, 1024, 65535U},
    {"", 0, 0, 0},
    {"", 0, 0, 0},
    {"640x480x16M",    640,  480, 0     },
    {"", 0, 0, 0},
    {"800x600x16M",    800,  600, 0     },
    {"", 0, 0, 0},
    {"1024x768x16M",  1024,  768, 0     },
    {"", 0, 0, 0},
    {"1280x1024x16M", 1280, 1024, 0     },
    {"", 0, 0, 0},
    {"", 0, 0, 0},
    {"", 0, 0, 0},
};


int fcmp(const void *p1, const void *p2)
{
    return (((struct chiprev_t *)p1)->ID - ((struct chiprev_t *)p2)->ID);
}

char *search_chiprev(int chipID)
{
    struct chiprev_t *rev;

    chiprev[0].ID = chipID;
    rev = bsearch(&chiprev[0], &chiprev[1],
                  sizeof(chiprev) / sizeof(*chiprev) - 1, sizeof(*chiprev),
                  fcmp);

    return ((rev == NULL) ? "" : rev->name);
}

int get_modenum(int hanmode)
{
    if (!svga->checkmemsize(hanmode)) return 0;
    else return svga->getmodenum(hanmode);
}

void detect_chip(void)
{
    int i;
    struct mode_t *mode;

    /* Link all SVGA informations */

    LINK_SVGA_all();

    /* Detect a chip */

    svga = _detectsvga();
    if (svga == NULL) {
        if (_detectVESAonly) cprintf("No VESA driver installed!\r\n");
        else cprintf("No Super VGA board detected!\r\n");
        exit(1);
    }

    /* Print SVGA information */

    clrscr();

    highvideo();
    cprintf("Super VGA & VESA BIOS Tester V%d.%d\r\n\n",
            sizeof(chipfamily) / sizeof(*chipfamily) - 2,
            sizeof(chiprev) / sizeof(*chiprev) - 2);
    normvideo();

    cprintf("Chip family detected   ");
    highvideo();
    cprintf("%s\r\n", chipfamily[svga->ID]);
    normvideo();
    cprintf("Chip revision detected ");
    highvideo();
    cprintf("%s\r\n", search_chiprev(svga->chipID));
    normvideo();
    cprintf("Memory size detected   ");
    highvideo();
    if (svga->memsize == 0) cprintf("Unknown\r\n");
    else cprintf("%dK bytes\r\n", svga->memsize);
    normvideo();
    cprintf("R/W Dual Bank support  ");
    highvideo();
    cprintf("%s\r\n", svga->rwbank ? "Yes" : "No");
    normvideo();

    /* Print mode numbers */

    cprintf("\nMode numbers in hex(0 = Unsupported)\r\n");
    for (i = 10; i <= 17; i++) {
        mode = &modes[i - 10];
        gotoxy(1, 9 + i - 10);
        cprintf("F%d: %-13s [%4X]", i - 10 + 1, mode->name, get_modenum(i));
    }
    for (i = 20; i <= 27; i++) {
        mode = &modes[i - 10];
        gotoxy(27, 9 + i - 20);
        cprintf("@F%d: %-13s [%4X]", i - 20 + 1, mode->name, get_modenum(i));
    }
    for (i = 30; i <= 37; i++) {
        mode = &modes[i - 10];
        gotoxy(54, 9 + i - 30);
        cprintf("^F%d: %-13s [%4X]", i - 30 + 1, mode->name, get_modenum(i));
    }
    cprintf("\r\n");
}

void test_mode(int hanmode)
{
    int i, px, py, x0, y0, W, H, color;

    /* Check mode supporting */

    if (get_modenum(hanmode) == 0) {
        cprintf("%s mode is not supported by this SVGA board!\r\n",
                modes[hanmode - 10].name);
        cprintf("Press any key...");
        pause();
        return;
    }

    /* Initialize the graphics mode                                 */
    /* Note: hanmode is variable so that inithanlib can not be used */

    if (hanmode >= 10 && hanmode < 20) {
        LINK_EGA_all();
        LINK_E1K_all();
        LINK_VGA_all();
        LINK_SVGA_all();
        inithan(HIRESSTDMODE, hanmode, DEFHANFONT, DEFENGFONT);
        SELECT_all(AUTOSELECT);
    } else if (hanmode >= 20 && hanmode < 30) {
        LINK_HIC_all();
        LINK_HICOL_all();
        inithan(HICOLSTDMODE, hanmode, DEFHANFONT, DEFENGFONT);
        SELECT_all(AUTOSELECT);
    } else if (hanmode >= 30 && hanmode < 40) {
        LINK_TRC_all();
        LINK_TRUECOL_all();
        inithan(TRUESTDMODE, hanmode, DEFHANFONT, DEFENGFONT);
        SELECT_all(AUTOSELECT);
    } else return;

    if (hgraphresult() < NOERROR) {
        cprintf("Graphics mode initialization error!\r\n");
        cprintf("SVGA BIOS does not support %s mode.\r\n",
                modes[hanmode - 10].name);
        cprintf("Maybe because of lower dot clock frequency, "
                "wrong RAMDAC or old BIOS version.\r\n");
        cprintf("Press any key...");
        pause();
        return;
    }

    /* Draw color tiles */

    hsetallcolormap();

    W = hgetmaxpx(), H = hgetmaxpy();
    switch ((unsigned)hgetmaxcolor()) {
    case MAXLOCOLOR:
    case MAXMIDCOLOR:
        for (i = 0; i <= hgetmaxcolor(); i++) {
            px = i % 16 * (W + 1) / 16;
            py = i / 16 * (H + 1) / 16;
            hsolidbarpxy(px, py, -((W + 1) / 16),
                         -((H + 1) / ((hgetmaxcolor() + 1) / 16)), i);
        }
        break;
    case MAXHICOLOR:
        if (hgetmaxcolor24() == MAXHICOLOR)
            for (py = 0; py <= H; py += 2)
                for (px = 0; px <= W; px += 2) {
                    color = hicolor((px + py) * 256L / (W + H),
                                    py * 256L / H, px * 256L / W);
                    hsolidbarpxy(px, py, -2, -2, color);
                }
        else
            for (py = 0; py <= H; py++)
                for (px = 0; px <= W; px++) {
                    color = truecolor((px + py) * 256L / (W + H),
                                      py * 256L / H, px * 256L / W);
                    hputpixel(px, py, color);
                }
        break;
    case MAXHICOLOR16:
        for (py = 0; py <= H; py += 2)
            for (px = 0; px <= W; px += 2) {
                color = hicolor16((px + py) * 256L / (W + H), py * 256L / H,
                                  px * 256L / W);
                hsolidbarpxy(px, py, -2, -2, color);
            }
        break;
    }

    /* Draw a border */

    hhline(0, 0, hgetpwidth(), HLIGHTRED);
    hhline(0, hgetmaxpy(), hgetpwidth(), HLIGHTRED);
    hvline(0, 0, hgetpheight(), HLIGHTRED);
    hvline(hgetmaxpx(), 0, hgetpheight(), HLIGHTRED);

    /* Clear an area */

    hwindowpxy(hgetpwidth() / 2 - 144, hgetpheight() / 2 - 64,
               hgetpwidth() / 2 + 144, hgetpheight() / 2 + 64);
    hsetbkcolor(HYELLOW);
    hsetcolor(HBLACK);
    hclrscr();

    /* Print the mode information */

    hsettextjustify(CENTER_TEXT);
    x0 = (hgetmaxx() + 1) / 2;
    y0 = (hgetmaxy() + 1) / 2 - 2;
    hprintfxy(x0, y0, "‹aœÏ¢ ¡¡—a %s", modes[hanmode - 10].name);
    hprintfxy(x0, y0 + 1, "¡¡—a ¤åÑ¡ %02XH",
              _cursvgainfo->getmodenum(hanmode));
    hprintfxy(x0, y0 + 2, "´a¢ ‹i®Aa ’Ÿa­A¶a...");

    /* Draw color bars */

    hsettextjustify(LEFT_TEXT);
    for (i = 0; i <= MAXCOLORS; i++) {
        hsetbkcolor(_colormap[i]);
        hputsxy(x0 - 15 + i * 2, y0 + 4, "  ");
    }
    if (hgetmaxcolor() >= MAXHICOLOR) hsetwindowspalette(0);
    else for (i = 0; i <= MAXCOLORS; i++) _wcolormap[i] = i;
    for (i = 0; i <= MAXCOLORS; i++) {
        hsetbkcolor(_wcolormap[i]);
        hputsxy(x0 - 15 + i * 2, y0 + 5, "  ");
    }

    /* Wait for a key */

    pause();

    /* Return to the text mode */

    closehan();
}

void test_chip(void)
{
    int c;
    int hanmode;

    for (; ; ) {

        /* Detect a chip */

        detect_chip();

        /* Get a key to select a mode */

        cprintf("\r\nPress a function key to select a graphics mode "
                "or any other key to help...");

        c = getxch();

        if (c >= F1 && c <= F8)
            hanmode = 10 + (c >> 8) - (F1 >> 8);
        else if (c >= ALT_F1 && c <= ALT_F8)
            hanmode = 20 + (c >> 8) - (ALT_F1 >> 8);
        else if (c >= CTRL_F1 && c <= CTRL_F8)
            hanmode = 30 + (c >> 8) - (CTRL_F1 >> 8);
        else break;

        cprintf("\r\n\n");

        /* Test the mode */

        test_mode(hanmode);
    }

    cprintf("\r\n");
}

void list_chips(FILE *output)
{
    int i;

    fprintf(output, "Super VGA & VESA BIOS Tester V%d.%d\n",
            sizeof(chipfamily) / sizeof(*chipfamily) - 2,
            sizeof(chiprev) / sizeof(*chiprev) - 2);

    LINK_SVGA_all();

    for (svga = _svgainfolist; svga != NULL; svga = svga->nextinfo) {

        /* Detect a chip */

        if (!svga->detectsvga()) continue;

        /* Print the chip family and the chip revision */

        fprintf(output, "\nChip: %s", chipfamily[svga->ID]);

        /* Print the chip revision */

        fprintf(output, "(%s), ", search_chiprev(svga->chipID));

        /* Print memory size detected */

        fprintf(output, "Memory: ");
        if (svga->memsize == 0) fprintf(output, "Unknown, ");
        else fprintf(output, "%dK, ", svga->memsize);

        /* Print R/W Dual Bank support */

        fprintf(output, "R/W Bank support: %s\n", svga->rwbank ? "Yes" : "No");

        /* Print mode numbers */

        fprintf(output, "HiRes Modes:   [%X", get_modenum(10));
        for (i = 11; i <= 17; i++) fprintf(output, ",%X", get_modenum(i));
        fprintf(output, "]\nHiColor Modes: [%X", get_modenum(20));
        for (i = 21; i <= 27; i++) fprintf(output, ",%X", get_modenum(i));
        fprintf(output, "]\n");
    }
}

void help(void)
{
    cprintf("Super VGA & VESA BIOS Tester V%d.%d\r\n\n"
            "Usage: svgatest [/s|/v|/l]\r\n"
            "Options: /s  Test Super VGA by direct I/O port accessing\r\n"
            "         /v  Test Super VGA via VESA BIOS\r\n"
            "         /l  List Super VGA(s) detected to the screen and a file\r\n"
            "         /?  This message\r\n",
            sizeof(chipfamily) / sizeof(*chipfamily) - 2,
            sizeof(chiprev) / sizeof(*chiprev) - 2);
}

void main(int argc, char *argv[])
{
    FILE *output;

    if (argc == 1) test_chip();
    else if (argc != 2 || argv[1][0] != '/') help();
    else switch (tolower(argv[1][1])) {
        case 'v':
            _detectVESAonly = true;
        case 's':
            test_chip();
            break;
        case 'l':
            list_chips(stdout);
            output = fopen("svgatest.out", "wt");
            if (output != NULL) {
                list_chips(output);
                fclose(output);
            }
            break;
        case '?':
        default:
            help();
            break;
    }
}

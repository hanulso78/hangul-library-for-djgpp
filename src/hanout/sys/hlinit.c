/*
 *      File HLINIT.C
 *      Initialize the graphics modes of the Standard Modes
 *
 *      DJGPP port of INITFHAN.C, INITSHAN.C, INITHRSH.C, INITHCSH.C,
 *      INITTCSH.C and INITXHAN.C.  Only the VGA and the Super VGA (VESA)
 *      modes are supported:
 *
 *        initfixreshan    HANDETECT, HANVGA640X400
 *        initstdhan       HANDETECT, HANEGA, HANVGA, HANVGA320HI
 *        inithiresstdhan  HANSVGA...   (16 and 256 colors)
 *        inithicolstdhan  HANHICOL...  (32K and 64K colors)
 *        inittruestdhan   HANTRUE...   (16M colors, 3 or 4 bytes/pixel)
 *
 *      HANHGC, HANCGA and the X Modes report ERR_NOTDETECTED.
 */


#include <stdlib.h>
#include "hancolor.h"
#include "hancoord.h"
#include "handetec.h"
#include "hanerror.h"
#include "hanmode.h"
#include "hanout.h"
#include "hanselct.h"
#include "hansvga.h"
#include "hansw.h"
#include "hlvideo.h"
#include "_hanout.h"


/** Macro constants ********************************************************/

#define BIOSDATA 0x0040
#define SCWORD   0x0010     /* System Configuration Word            */

#define CRTC      0x3d4     /* CRT Controller Address Register      */
#define CRTC_MSLR 0x09      /* Maximum Scan Line Register           */


/** Static variables *******************************************************/

static int fore0, back0;    /* The default colors of the current mode */


/** Common subroutines *****************************************************/

static void setconfig(int hanmode, int bpsl, int width, int height,
                      unsigned maxcolor, unsigned long maxcolor24)
{
    *(int *)&_hanmode = hanmode;
    if (bpsl != 0) *(int *)&_bpsl = bpsl;
    *(int *)&_pxwidth = width;
    *(int *)&_pyheight = height;
    *(int *)&_pxmax = width - 1;
    *(int *)&_pymax = height - 1;
    *(unsigned *)&_hmaxcolor = maxcolor;
    *(unsigned long *)&_hmaxcolor24 = maxcolor24;
    *(bool *)&_isstdmode = true;
}

static int finishinit(void)
{
    if (!_isgraphmode) return (_errorcode = ERR_OUTOFRANGE);

    /* When exit, graphics mode closed */

    if (!_atexitinstalled) {
        atexit(closehan);
        _atexitinstalled = true;
    }
    _BGIclosehan = NULL;

    /* Initialize Hangul window */

    _CW = &_defwin;
    hsetwindowpxy(_CW, _homepx, _homepy, _pxmax, _pymax, fore0, back0, NULL);
    _fullscrwin = *_CW;

    /* Set normal attribute */

    hnormattr();

    return NOERROR;
}

/* Remember the text mode and make the BIOS believe in a color adapter */

static void entergraph(void)
{
    word SCW;

    _crtmode = hl_int10(0x0f00, 0, 0, 0) & 0xff;
    SCW = _lastSCW = hl_peekw(BIOSDATA, SCWORD);
    SCW = (SCW & 0xffcf) | 0x0020;
    hl_pokew(BIOSDATA, SCWORD, SCW);
    /* Set Primary Display Field of System Configuration Word
       to CGA 80-column Mode (bit 3-4 == (10)) */
}

static void leavegraph(void)
{
    hl_pokew(BIOSDATA, SCWORD, _lastSCW);
    /* Restore Primary Display Field of System Configuration Word */
    hl_int10(_crtmode & 0xff, 0, 0, 0);
    hl_video_release();
    *(bool *)&_isgraphmode = false;
}


/** Standard VGA modes *****************************************************/

static void far std_hsetgraphmode(void)
{
    if (_isgraphmode) return;

    entergraph();
    if (_page != 0 && _page != 1) _page = 0;
    switch (_hanmode) {
    case HANEGA:
        hl_int10(0x0010, 0, 0, 0);          /* EGAHI */
        hl_int10(0x0500 | _page, 0, 0, 0);
        _dispseg = (_page == 0) ? 0xa000 : 0xa800;
        break;
    case HANVGA:
        hl_int10(0x0012, 0, 0, 0);          /* VGAHI */
        _dispseg = 0xa000;
        _page = 0;
        break;
    case HANVGA320HI:
        hl_int10(0x0013, 0, 0, 0);
        _dispseg = 0xa000;
        _page = 0;
        break;
    case HANVGA640X400:
        hl_int10(0x000e, 0, 0, 0);          /* VGALO */
        _dispseg = 0xa000;
        _page = 0;
        /* MSLR(Maximum Scan Line Register) */
        /* Set 2T4(bit 7) field to 0        */
        outportb(CRTC, CRTC_MSLR);
        outportb(CRTC + 1, 0x40);
        break;
    default:
        hl_pokew(BIOSDATA, SCWORD, _lastSCW);
        return;
    }
    hl_video_setwindow(_dispseg);
    _bank = 0;
    _CW->forecolor = WHITE;
    _CW->backcolor = BLACK;
    *(bool *)&_isgraphmode = true;

    if (_hanmode == HANVGA640X400) {
        /* The BIOS cleared only 200 rows of the 400 that are shown now */
        hl_vfill(0, 0, 80U * 400U);
    }
}

static void far std_hrestorecrtmode(void)
{
    if (!_isgraphmode || _crtmode == 0) return;
    leavegraph();
}

static int initvga(int hanmode, int bpsl, int width, int height,
                   unsigned maxcolor)
{
    _isega = false;
    setconfig(hanmode, bpsl, width, height, maxcolor, maxcolor);
    fore0 = WHITE;
    back0 = BLACK;

    /* Set function pointers */

    hrestorecrtmode = std_hrestorecrtmode;
    hsetgraphmode = std_hsetgraphmode;

    /* Set graphics mode */

    if (_allowmodesetting) std_hsetgraphmode();
    else {
        if (_page != 0 && _page != 1) _page = 0;
        if (hanmode != HANEGA) _page = 0;
        _dispseg = (_page == 0) ? 0xa000 : 0xa800;
        hl_video_setwindow(_dispseg);
        _bank = 0;
        *(bool *)&_isgraphmode = true;
    }
    return finishinit();
}

/** Initialize Normal Standard Mode ****************************************/

int initstdhan(int hanmode)
{
    if (_detectgraph() != VGA) return (_errorcode = ERR_NOTDETECTED);

    switch (hanmode) {
    case HANDETECT:
    case HANVGA:
        return initvga(HANVGA, 80, 640, 480, MAXLOCOLOR);
    case HANEGA:
        return initvga(HANEGA, 80, 640, 350, MAXLOCOLOR);
    case HANVGA320HI:
        return initvga(HANVGA320HI, 320, 320, 200, MAXMIDCOLOR);
    case HANHGC:
    case HANCGA:
        return (_errorcode = ERR_NOTDETECTED);
    }
    return (_errorcode = ERR_OUTOFRANGE);
}

/** Initialize Fixed Resolution Mode ***************************************/

int initfixreshan(int hanmode)
{
    if (_detectgraph() != VGA) return (_errorcode = ERR_NOTDETECTED);

    switch (hanmode) {
    case HANDETECT:
    case HANVGA640X400:
        return initvga(HANVGA640X400, 80, 640, 400, MAXLOCOLOR);
    case HANHGC:
        return (_errorcode = ERR_NOTDETECTED);
    }
    return (_errorcode = ERR_OUTOFRANGE);
}


/** Super VGA modes ********************************************************/

static void far svga_hsetgraphmode(void)
{
    if (_isgraphmode) return;

    entergraph();
    if (_cursvgainfo->setmode(_hanmode) == ERROR) {
        hl_pokew(BIOSDATA, SCWORD, _lastSCW);
        return;
    }
    _dispseg = 0xa000;
    _page = 0;
    _bank = 255;
    _CW->forecolor = fore0;
    _CW->backcolor = back0;
    *(bool *)&_isgraphmode = true;
}

static void far svga_hrestorecrtmode(void)
{
    if (!_isgraphmode || _crtmode == 0) return;
    if (_cursvgainfo->resetmode != NULL) _cursvgainfo->resetmode();
    leavegraph();
}

static int initsvga(int hanmode, unsigned maxcolor, unsigned long maxcolor24,
                    int forecolor, int backcolor)
{
    static const int xres[] = {640, 800, 1024, 1280, 1600};
    static const int yres[] = {480, 600, 768, 1024, 1200};
    int bpp, res, width, height;

    /* Detect SVGA */

    _is386 = true;
    _isega = false;
    _cursvgainfo = _detectsvga();
    if (_cursvgainfo == NULL) return (_errorcode = ERR_NOTDETECTED);
    if (_cursvgainfo->getmodenum(hanmode) == 0x00)
        return (_errorcode = ERR_OUTOFRANGE);
    if (!_cursvgainfo->checkmemsize(hanmode))
        return (_errorcode = ERR_NOTENOUGHMEM);

    /* Set configuration parameters */
    /* (the bytes per scan line are set by the mode setting function) */

    svga_getbppres(hanmode, &bpp, &res);
    width = xres[res];
    height = (hanmode == HANSVGA640X400HI) ? 400 : yres[res];
    setconfig(hanmode, 0, width, height, maxcolor, maxcolor24);
    fore0 = forecolor;
    back0 = backcolor;

    /* Set function pointers */

    hrestorecrtmode = svga_hrestorecrtmode;
    hsetgraphmode = svga_hsetgraphmode;

    /* Set graphics mode */

    if (_allowmodesetting) svga_hsetgraphmode();
    else {
        /* The caller has set the mode: assume the 64K window */
        static const int bytes[] = {0, 1, 2, 2, 3, 4};

        *(int *)&_bpsl = (bpp == BPP4) ? width / 8 : width * bytes[bpp];
        hl_video_setbanked(0xa000, 1, false);
        _dispseg = 0xa000;
        _page = 0;
        *(bool *)&_isgraphmode = true;
    }
    return finishinit();
}

/** Initialize Hi-Res Standard Mode ****************************************/

int inithiresstdhan(int hanmode)
{
    int bpp, res;

    if (hanmode < HANSVGA640X400HI || hanmode > HANSVGA1280HI)
        return (_errorcode = ERR_OUTOFRANGE);
    svga_getbppres(hanmode, &bpp, &res);
    if (bpp == BPP4)
        return initsvga(hanmode, MAXLOCOLOR, MAXLOCOLOR, WHITE, BLACK);
    return initsvga(hanmode, MAXMIDCOLOR, MAXMIDCOLOR, WHITE, BLACK);
}

/** Initialize Hi-Color Standard Mode **************************************/

int inithicolstdhan(int hanmode)
{
    if (hanmode < HANHICOL640LO || hanmode > HANHICOL1280HI)
        return (_errorcode = ERR_OUTOFRANGE);
    if ((hanmode - HANHICOL640LO) & 1)
        return initsvga(hanmode, MAXHICOLOR16, MAXHICOLOR16,
                        (int)MAXHICOLOR16, 0);
    return initsvga(hanmode, MAXHICOLOR, MAXHICOLOR, MAXHICOLOR, 0);
}

/** Initialize True-Color Standard Mode ************************************/

int inittruestdhan(int hanmode)
{
    if (hanmode < HANTRUE640LO || hanmode > HANTRUE1280HI)
        return (_errorcode = ERR_OUTOFRANGE);
    return initsvga(hanmode, MAXHICOLOR, MAXTRUECOLOR, HIWHITE, HIBLACK);
}

/** Initialize X Mode ******************************************************/

int initxhan(int hanmode)
{
    if (hanmode < HANXMODE320X200 || hanmode > HANXMODE376X308)
        return (_errorcode = ERR_OUTOFRANGE);
    return (_errorcode = ERR_NOTDETECTED);  /* Not part of the DJGPP port */
}

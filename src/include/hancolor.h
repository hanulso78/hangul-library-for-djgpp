/*
 *      File HANCOLOR.H
 *      Colors
 *      '92.2.5, 5.10, 9.13
 *      '93.12.13
 *      '94.8.21, 11.14,18
 *      '95.2.16, 5.2
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#ifndef _HANCOLOR_H_
#define _HANCOLOR_H_

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constants ********************************************************/

/* Hangul standard colors */

#define HBLACK        _colormap[BLACK]
#define HBLUE         _colormap[BLUE]
#define HGREEN        _colormap[GREEN]
#define HCYAN         _colormap[CYAN]
#define HRED          _colormap[RED]
#define HMAGENTA      _colormap[MAGENTA]
#define HBROWN        _colormap[BROWN]
#define HLIGHTGRAY    _colormap[LIGHTGRAY]
#define HDARKGRAY     _colormap[DARKGRAY]
#define HLIGHTBLUE    _colormap[LIGHTBLUE]
#define HLIGHTGREEN   _colormap[LIGHTGREEN]
#define HLIGHTCYAN    _colormap[LIGHTCYAN]
#define HLIGHTRED     _colormap[LIGHTRED]
#define HLIGHTMAGENTA _colormap[LIGHTMAGENTA]
#define HYELLOW       _colormap[YELLOW]
#define HWHITE        _colormap[WHITE]

/* MS-Windows compatible colors */

#define WBLACK      _wcolormap[0]
#define WDARKRED    _wcolormap[1]
#define WDARKGREEN  _wcolormap[2]
#define WGOLDGREEN  _wcolormap[3]
#define WDARKBLUE   _wcolormap[4]
#define WPURPLE     _wcolormap[5]
#define WBLUEGRAY   _wcolormap[6]
#define WDARKGRAY   _wcolormap[7]
#define WLIGHTGRAY  _wcolormap[8]
#define WLIGHTRED   _wcolormap[9]
#define WLIGHTGREEN _wcolormap[10]
#define WYELLOW     _wcolormap[11]
#define WLIGHTBLUE  _wcolormap[12]
#define WMAGENTA    _wcolormap[13]
#define WCYAN       _wcolormap[14]
#define WWHITE      _wcolormap[15]

#define MAXMONOCOLOR 1
#define MAXLOCOLOR   15
#define MAXMIDCOLOR  255
#define MAXHICOLOR   32767
#define MAXHICOLOR16 65535U
#define MAXTRUECOLOR 16777215L


/** Type definitions *******************************************************/

/* Standard colors for 4/8 bpp modes */

#if !defined(__COLORS) && !defined(__DJGPP__)
    #define __COLORS
    enum COLORS {
        BLACK,     /* dark colors */
        BLUE,
        GREEN,
        CYAN,
        RED,
        MAGENTA,
        BROWN,
        LIGHTGRAY,
        DARKGRAY,  /* light colors */
        LIGHTBLUE,
        LIGHTGREEN,
        LIGHTCYAN,
        LIGHTRED,
        LIGHTMAGENTA,
        YELLOW,
        WHITE,
    };
#endif

#ifndef MAXCOLORS
    #define MAXCOLORS 15
#endif

/* 32K Hi-Colors for 15 bpp modes */

enum hicolor_t {              /*   Red   Green   Blue */
    HIBLACK        = 0x0000,  /*   0.0%   0.0%   0.0% */
    HIBLUE         = 0x0015,  /*   0.0%   0.0%  66.7% */
    HIGREEN        = 0x02a0,  /*   0.0%  66.7%   0.0% */
    HICYAN         = 0x02b5,  /*   0.0%  66.7%  66.7% */
    HIRED          = 0x5400,  /*  66.7%   0.0%   0.0% */
    HIMAGENTA      = 0x5415,  /*  66.7%   0.0%  66.7% */
    HIBROWN        = 0x5540,  /*  66.7%  33.3%   0.0% */
    HILIGHTGRAY    = 0x56b5,  /*  66.7%  66.7%  66.7% */
    HIDARKGRAY     = 0x294a,  /*  33.3%  33.3%  33.3% */
    HILIGHTBLUE    = 0x295f,  /*  33.3%  33.3% 100.0% */
    HILIGHTGREEN   = 0x2bea,  /*  33.3% 100.0%  33.3% */
    HILIGHTCYAN    = 0x2bff,  /*  33.3% 100.0% 100.0% */
    HILIGHTRED     = 0x7d4a,  /* 100.0%  33.3%  33.3% */
    HILIGHTMAGENTA = 0x7d5f,  /* 100.0%  33.3% 100.0% */
    HIYELLOW       = 0x7fea,  /* 100.0% 100.0%  33.3% */
    HIWHITE        = 0x7fff,  /* 100.0% 100.0% 100.0% */
};

/* 64K Hi-Colors for 16 bpp modes */

enum hicolor16_t {              /*   Red   Green   Blue */
    HIBLACK16        = 0x0000,  /*   0.0%   0.0%   0.0% */
    HIBLUE16         = 0x0015,  /*   0.0%   0.0%  66.7% */
    HIGREEN16        = 0x0540,  /*   0.0%  66.7%   0.0% */
    HICYAN16         = 0x0555,  /*   0.0%  66.7%  66.7% */
    HIRED16          = 0xa800,  /*  66.7%   0.0%   0.0% */
    HIMAGENTA16      = 0xa815,  /*  66.7%   0.0%  66.7% */
    HIBROWN16        = 0xaaa0,  /*  66.7%  33.3%   0.0% */
    HILIGHTGRAY16    = 0xad55,  /*  66.7%  66.7%  66.7% */
    HIDARKGRAY16     = 0x52aa,  /*  33.3%  33.3%  33.3% */
    HILIGHTBLUE16    = 0x52bf,  /*  33.3%  33.3% 100.0% */
    HILIGHTGREEN16   = 0x57ea,  /*  33.3% 100.0%  33.3% */
    HILIGHTCYAN16    = 0x57ff,  /*  33.3% 100.0% 100.0% */
    HILIGHTRED16     = 0xfaaa,  /* 100.0%  33.3%  33.3% */
    HILIGHTMAGENTA16 = 0xfabf,  /* 100.0%  33.3% 100.0% */
    HIYELLOW16       = 0xffea,  /* 100.0% 100.0%  33.3% */
    HIWHITE16        = 0xffff,  /* 100.0% 100.0% 100.0% */
};

/* 16M True-Colors for 24 bpp modes */

                                 /*   Red   Green   Blue */
#define TBLACK        0x000000L  /*   0.0%   0.0%   0.0% */
#define TBLUE         0x0000aaL  /*   0.0%   0.0%  66.7% */
#define TGREEN        0x00aa00L  /*   0.0%  66.7%   0.0% */
#define TCYAN         0x00aaaaL  /*   0.0%  66.7%  66.7% */
#define TRED          0xaa0000L  /*  66.7%   0.0%   0.0% */
#define TMAGENTA      0xaa00aaL  /*  66.7%   0.0%  66.7% */
#define TBROWN        0xaa5500L  /*  66.7%  33.3%   0.0% */
#define TLIGHTGRAY    0xaaaaaaL  /*  66.7%  66.7%  66.7% */
#define TDARKGRAY     0x555555L  /*  33.3%  33.3%  33.3% */
#define TLIGHTBLUE    0x5555ffL  /*  33.3%  33.3% 100.0% */
#define TLIGHTGREEN   0x55ff55L  /*  33.3% 100.0%  33.3% */
#define TLIGHTCYAN    0x55ffffL  /*  33.3% 100.0% 100.0% */
#define TLIGHTRED     0xff5555L  /* 100.0%  33.3%  33.3% */
#define TLIGHTMAGENTA 0xff55ffL  /* 100.0%  33.3% 100.0% */
#define TYELLOW       0xffff55L  /* 100.0% 100.0%  33.3% */
#define TWHITE        0xffffffL  /* 100.0% 100.0% 100.0% */

#define ALTCOLOR   0x8000  /* Force to use _forecolor24 */
#define ALTBKCOLOR 0x8001  /* Force to use _backcolor24 */

typedef byte rgbpalette_t[3];

enum rgb_t {RGB_RED, RGB_GREEN, RGB_BLUE};


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Set the color map */

void hsetallcolormap(void);
void hsetcolormap(int colornum, int value);

/* Set/get EGA palettes (EGA/VGA/SVGA 16 color modes only) */

void hsetpalette(int colornum, int color);
void hresetpalette(void);

int hgetpalette(int colornum);  /* VGA only */

/* Set/get indivisual RGB palettes (VGA/SVGA 16/256 color modes only) */

void hsetrgbpalette(int colornum, const rgbpalette_t palette);
void hgetrgbpalette(int colornum, rgbpalette_t palette);
void hresetallrgbpalette(void);

/* Set/get RGB palettes (VGA/SVGA 256 color modes only) */

void hsetallrgbpalette(int first, int number, const rgbpalette_t palettes[]);
void hgetallrgbpalette(int first, int number, rgbpalette_t palettes[]);

/* Set MS-Windows compatible RGB palettes (VGA/SVGA 16/256 color modes only) */

void hsetwindowspalette(int first);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Set the current foreground and background colors */

#define hsetcolor(color)   (_CW->forecolor = (color))
#define hsetbkcolor(color) (_CW->backcolor = (color))

#define hsetcolor24(color)   (_CW->forecolor = ALTCOLOR, \
                              _forecolor24 = (color))
#define hsetbkcolor24(color) (_CW->backcolor = ALTBKCOLOR, \
                              _backcolor24 = (color))

/* Get the current foreground and background colors */

#define hgetcolor()   (_CW->forecolor)
#define hgetbkcolor() (_CW->backcolor)

#define hgetcolor24()   _forecolor24
#define hgetbkcolor24() _backcolor24

/* Get the maximum value of colors in the current Hangul mode */

#define hgetmaxcolor() _hmaxcolor

#define hgetmaxcolor24() _hmaxcolor24

/* Get a color number of Hangul standard colors */
/* or MS-Windows compatible colors              */

#define HCOLOR(color) _colormap[color]
#define WCOLOR(color) _wcolormap[color]

/* Convert RGB values to a 15/16-bit Hi-Color value */

#define hicolor(r, g, b)   ((int)((((uchar)(r) >> 3) << 10) | \
                            (((uchar)(g) >> 3) << 5) | ((uchar)(b) >> 3)))
#define hicolor16(r, g, b) ((int)((((uchar)(r) >> 3) << 11) | \
                            (((uchar)(g) >> 2) << 5) | ((uchar)(b) >> 3)))

/* Convert RGB values to a 24-bit True-Color value */

#define truecolor(r, g, b)   (_forecolor24 = ((long)(uchar)(r) << 16) | \
                              ((word)(uchar)(g) << 8) | (uchar)(b), ALTCOLOR)
#define truebkcolor(r, g, b) (_backcolor24 = ((long)(uchar)(r) << 16) | \
                              ((word)(uchar)(g) << 8) | (uchar)(b), ALTBKCOLOR)

#define TC(color)  (_forecolor24 = (color), ALTCOLOR)
#define TBC(color) (_backcolor24 = (color), ALTBKCOLOR)


/** External variables *****************************************************/

/* A pointer to the current output window */

extern window_t *_CW;

/* The maximum value of colors */

extern /*const*/ unsigned _hmaxcolor;         /* For 4/8/15/16 bpp modes */
extern /*const*/ unsigned long _hmaxcolor24;  /* For 24 bpp modes        */

/* The color map used to make video-mode-independent programs */
/* Refer to the setallcolormap and setcolormap functions      */
/* The default is for 16/256 color modes                      */

extern int _colormap[];

/* MS-Windows compatible color map */

extern int _wcolormap[];

/* Alternate 24-bit color variables */

extern long _forecolor24;
extern long _backcolor24;
extern long _getcolor24;

/* True-Color mapping table for standard colors */

extern long _truecolors[MAXCOLORS + 1];

#endif

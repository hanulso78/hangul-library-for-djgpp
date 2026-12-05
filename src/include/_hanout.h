/*
 *      File _HANOUT.H
 *      A Kernel for Hangul Output Library
 *      '90.7.20-25
 *      '91.2.15-16, 5.5, 7.4,10,15, 8.25, 9.15, 11.17, 12.1,29
 *      '92.1.1, 2.5, 4.23, 5.10,13,23-25, 7.7
 *      '93.1.5, 10.17
 *      '94.12.30-31
 *      '95.3.5, 4.29, 5.16,29-30, 6.7,9,19
 *      '96.1.1,3,5, 2.10,18
 *      Written by Inkeon Lim
 */


#ifndef _HANOUT_KERN_
#define _HANOUT_KERN_

#ifndef _HANCOORD_H_
    #include "hancoord.h"
#endif

#ifndef _HANGET_H_
    #include "hanget.h"
#endif


/** Macro constants ********************************************************/

#define BPB 8  /* Bit per byte */

#define DEFAULT_MAXTEMPWINDOWLEVEL    10
#define DEFAULT_MAXTEMPCURWINDOWLEVEL 10

#define XFMTMAXATTR 10
#define XFMTMAXFONT 10


/** Type definitions *******************************************************/

struct tempwindow_t {
    window_t *lastwinp;
    window_t tempwin;
};

#ifndef MOUHIDAREA_T
    #define MOUHIDAREA_T
    struct mouhidarea_t {
        bool installed;
        int px1, py1, px2, py2;
    };
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

int _hputch16x16(codeidx_t *codeidx, int apx, int apy);
int _eputch8x16(byte c, int apx, int apy);
int _hputch24x24(codeidx_t *codeidx, int apx, int apy);
int _eputch12x24(byte c, int apx, int apy);
int _hmakefont(byte *fontbuf, codeidx_t *codeidx, int fontsize);
byte far *_emakefont(byte c, int fontsize);

int _hputch16x16_fsg(codeidx_t *codeidx, int apx, int apy);
int _eputch8x16_fsg(byte c, int apx, int apy);
int _hputch24x24_fsg(codeidx_t *codeidx, int apx, int apy);
int _eputch12x24_fsg(byte c, int apx, int apy);
int _hmakefontseg(byte *fontbuf, codeidx_t *codeidx, int fontsize);
byte far *_emakefontseg(byte c, int fontsize);

void _hmakefontattr(byte *fontbuf);
void _emakefontattr(byte *fontbuf);

void _makebold8x16(void far *fontbuf);
void _makeoutline8x16(void far *fontbuf);
void _makethreed8x16(void far *fontbuf);
void _makefaint8x16(void far *fontbuf);
void _makeshadow8x16(void far *fontbuf);
void _makeunder8x16(void far *fontbuf);
void _makeframe8x16(void far *fontbuf);
void _makeblock8x16(void far *fontbuf);
void _makereverse8x16(void far *fontbuf);

void _makebold16x16(void far *fontbuf);
void _makeoutline16x16(void far *fontbuf);
void _makethreed16x16(void far *fontbuf);
void _makefaint16x16(void far *fontbuf);
void _makeshadow16x16(void far *fontbuf);
void _makeunder16x16(void far *fontbuf);
void _makeframe16x16(void far *fontbuf);
void _makeblock16x16(void far *fontbuf);
void _makereverse16x16(void far *fontbuf);

void _makebold12x24(void far *fontbuf);
void _makeoutline12x24(void far *fontbuf);
void _makethreed12x24(void far *fontbuf);
void _makefaint12x24(void far *fontbuf);
void _makeshadow12x24(void far *fontbuf);
void _makeunder12x24(void far *fontbuf);
void _makeframe12x24(void far *fontbuf);
void _makeblock12x24(void far *fontbuf);
void _makereverse12x24(void far *fontbuf);

void _makebold24x24(void far *fontbuf);
void _makeoutline24x24(void far *fontbuf);
void _makethreed24x24(void far *fontbuf);
void _makefaint24x24(void far *fontbuf);
void _makeshadow24x24(void far *fontbuf);
void _makeunder24x24(void far *fontbuf);
void _makeframe24x24(void far *fontbuf);
void _makeblock24x24(void far *fontbuf);
void _makereverse24x24(void far *fontbuf);

void _calcwin(int xcoord, int ycoord, wincoord_t *win, window_t *CW);

int _calcrectsize(int x1, int y1, int *x2, int *y2, int *width, int *hegiht);
int _calcrectpsize(int px1, int py1, int *px2, int *py2,
                   int *width, int *hegiht);

void _calcxy(int *apx, int *apy, int x, int y);
void _calcpxy(int *apx, int *apy, int px, int py);

void _linefeed(wincoord_t *wc, window_t *win, int *py);
void _linefeed2(wincoord_t *wc, window_t *win, int *py);

void _hputsnpxy(wincoord_t *win, int px, int py, size_t n, const byte *s);
void _eputspxy(wincoord_t *win, int px, int py, const byte *s);

const byte *_hsetxf(const byte *xfmt, window_t *defwin);

int _strcpyleftjustify(char *dest, const char *src, int destlen);
int _numdatalign(char *string, const char *picture);
int _movedot(char *string, const char *picture,
             int srcdotpos, int destdotpos);

void _sethgcgraphmode(int page, byte pattern);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

#ifndef mou_ismelted
    #define mou_ismelted() (_moufrozenlevel == 0)
    #define mou_isfrozen() (_moufrozenlevel != 0)
    #define mou_freeze()   ((*(int *)&_moufrozenlevel)--)
    #define mou_melt() \
            (mou_ismelted() ? _dummy++ : (*(int *)&_moufrozenlevel)++)
#endif

#define isinBGI() _inBGI


/** External variables *****************************************************/

/* 386 processor */

extern bool _is386;

/* Extended keyboard BIOS */

extern bool _extkbdbios;

/* Last text mode number */

extern int _crtmode;

/* Last value of system configuration word at 0040:0010 */

extern word _lastSCW;

/* The starting segment address of the active display segment */

extern word _dispseg;

/* The current bank when Hi-Res and Hi-Color Modes */

extern byte _bank;

/* Bytes per scan line */

extern /*const*/ int _bpsl;

/* Whether closehan is registered by atexit */

extern bool _atexitinstalled;

/* The information of the temporary window */

extern struct tempwindow_t _tempwininfo[DEFAULT_MAXTEMPWINDOWLEVEL];

/* BGI close */

extern void (far *_BGIclosehan)(void);

/* A pointer to put Hanja */

extern void (*__hputhanja)(byte hanjafont[], int hanjapos, int hanjasize);

/* Attribute and font tables used by hprintxf... functions */

extern void (*_setattr[XFMTMAXATTR])(bool);
extern void (*_registerfont[XFMTMAXFONT])();
extern void far *_fontlist[XFMTMAXFONT];

extern bool _xfmtglobal;
extern int _distance;
extern int _cursormove;

/* The character from ungetxch */

extern xkey_t _unbegotext;

/* Mouse activation checking */

extern /*const*/ bool _mouactive;

/* Mouse autohidden */

extern /*const*/ bool _mouautohidden;

/* Check reentrance of mou_entry and mou_exit */

extern int _moureentrancecnt;

/* The default mouse hidden area */

extern struct mouhidarea_t _mouhidarea0;
extern volatile bool _mouinhidarea;

/* The mouse frozen level */

extern /*const*/ int _moufrozenlevel;

/* Function pointers to control the mouse */

extern void (*mou__showp)(void);
extern void (*mou__hidep)(void);
extern bool (*mou__checkinhidarea0p)(void);
extern bool (*mou__checkinhidareap)(void);

/* The In-BGI-function flag */

extern bool _inBGI;

extern void (far *__BGIsetbank)(int);
extern int (far *__BGIgetbank)(void);

/* The last error number */

extern int _errorcode;

extern void (*_hookputerr)(void);

extern int _dummy;

#endif

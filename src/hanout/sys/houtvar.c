/*
 *      File HOUTVAR.C
 *      External Variables Used by Hangul Output Library
 *      '90.7.12-8.2
 *      '91.2.13, 7.10, 8.25, 9.15, 11.16
 *      '92.1.25, 4.23, 5.10-11,13, 6.14, 7.7
 *      '93.5.15
 *      '94.10.5, 11.14,19
 *      '95.3.4-5, 4.28, 6.8, 9.26
 *      '96.1.3,5, 2.10
 *      Written by Inkeon Lim
 */


#include "hanclip.h"
#include "hancode.h"
#include "hancolor.h"
#include "hancoord.h"
#include "handetec.h"
#include "hanout.h"
#include "hansw.h"
#include "_hanclip.h"
#include "_hanout.h"


/** Static functions *******************************************************/

static void dummy(void);
static void far dummyfar(void);


/** External variables *****************************************************/

/* First byte of Hangul graphics character code */

byte _HGR1st = 212;  /* If 0, Hangul graphics character is diabled      */
byte _HGR2nd = 128;  /* Offset to 2nd byte of Hangul graphics character */

/* 386 processor */

bool _is386;  /* = false */

/* Extended keyboard BIOS */

bool _extkbdbios;  /* = false */

/* Graphics driver */

bool _isega;  /* = false */

/* Active display page */

int _page;  /* = 0 */

/* Allow mode setting */

bool _allowmodesetting = true;

/* Last text mode number */

int _crtmode;  /* = 0 */

/* Last value of system configuration word at 0040:0010 */

word _lastSCW;

/* Starting segment of active display page */

word _dispseg;

/* Current bank */

byte _bank = 255;

/* Byte per scan line */

/*const*/ int _bpsl;

/* Indicate whether in Standard Modes or in BGI Modes */

/*const*/ bool _isstdmode = true;

/* Indicate whether in graphics mode or in text mode */

/*const*/ bool _isgraphmode;  /* = false */

/* Screen boundaries */

/*const*/ int _homepx, _homepy;
/*const*/ int _pxmax, _pymax;
/*const*/ int _pxwidth, _pyheight;

/* Current Hangul mode */

/*const*/ int _hanmode;

/* Maximum value of color */

/*const*/ unsigned _hmaxcolor;
/*const*/ unsigned long _hmaxcolor24;

/* Alternate 24-bit color variables */

long _forecolor24;
long _backcolor24;
long _getcolor24;

/* BGI close */

void (far *_BGIclosehan)(void);

/* Whether closehan is registered by atexit */

bool _atexitinstalled;  /* = false */

/* Pointers, hrestorecrtmode and hsetgraphmode */

void (far *hrestorecrtmode)(void) = dummyfar;
void (far *hsetgraphmode)(void) = dummyfar;

/* Output windows */

window_t *_CW = &_defwin;

window_t _defwin;

window_t *_FW = &_fullscrwin;

window_t _fullscrwin;

window_t far *_sprwinp = &_fullscrwin;

/* Output options */

bool _clearblank = true;

bool _clearblankline = true;

bool _islinefeednewline = true;

bool _noctrlcode;  /* = false */

int _blockheight = 8;

/* Options for numeric data output */

int _outputradix = 10;

bool _putplussign;  /* = false */
bool _signafterprefix;  /* = false */
bool _putcomma = true;

/* A hook vector to hook no code */

int (*_hooknocode)(byte code1, byte code2,
                   void *fontbuf, int width, int height);

/* A hook vector to hook character output */

void (*_hookputch)(window_t *win, byte c, int apx, int apy);

/* A pointer to put Hanja */

void (*__hputhanja)(byte hanjafont[], int hanjapos, int hanjasize);

/* Error code */

int _errorcode;  /* = NOERROR */

/* Mouse interface */

/*const*/ bool _mouactive;  /* = false */

/*const*/ bool _mouautohidden;  /* = false */

struct mouhidarea_t _mouhidarea0;  /* = {false, 0, 0, 0, 0} */
volatile bool _mouinhidarea;       /* = false               */

/*const*/ int _mouhiddenlevel = -1;
/*const*/ int _moufrozenlevel;  /* = 0 */

void (*mou__showp)(void);
void (*mou__hidep)(void);
bool (*mou__checkinhidarea0p)(void);
bool (*mou__checkinhidareap)(void);

/* BGI interface */

bool _inBGI;  /* = false */
void (far *__BGIsetbank)(int) = (void far *)dummy;
int (far *__BGIgetbank)(void) = (void far *)dummy;

/* Clipping */

bool _isclip;  /* = false */

void (far *_checkarea)(void);  /* = NULL */
void (far *_cliparea)(void);  /* = NULL */
void (far *_clippnt)(void);  /* = NULL */

/* The last key input */

int _lastkey;
xkey_t _lastxkey;

#ifdef __COMPACT__ || __LARGE__ || __HUGE__
bool _isfardataptr = true;
#else
bool _isfardataptr = false;
#endif

int _dummy;


/** Static functions *******************************************************/

static void dummy(void)
{
}

static void far dummyfar(void)
{
}

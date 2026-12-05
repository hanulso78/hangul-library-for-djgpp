/*
 *      File HANOUT.H
 *      A Header for Hangul Output Library
 *      '90.7.14-8.26
 *      '91.2.15-16, 4.22, 5.5-6, 7.10,15-16, 8.18,24,26
 *      '91.9.15, 10.17, 11.1,17, 12.26-29
 *      '92.1.4,6,25, 2.5, 5.10,24, 7.7
 *      '93.5.6,15
 *      '94.10.10, 11.18, 12.30
 *      '95.1.2, 4.30, 5.16,29, 6.7,9, 9.10
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#ifndef _HANOUT_H_
#define _HANOUT_H_

#ifndef _HANPUT_H_
    #include "hanput.h"
#endif

#ifndef _HANGET_H_
    #include "hanget.h"
#endif


/** Macro constants ********************************************************/

#define CHARSIZE16     OVERWRITE,   PUTCH16
#define CHARSIZE24     OVERWRITE24, PUTCH24
#define CHARSIZE16_FSG OVERWRITE,   PUTCH16_FSG
#define CHARSIZE24_FSG OVERWRITE24, PUTCH24_FSG

#define XFMT_NEW 0
#define XFMT_ADD 1


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Output characters to the current window */

int  hprintf(const byte *format, ...);
int  hprintfxy(int x, int y, const byte *format, ...);
int  hprintfpxy(int px, int py, const byte *format, ...);
void hputs(const byte *s);
void hputsxy(int x, int y, const byte *s);
void hputspxy(int px, int py, const byte *s);
void hputsnxy(int x, int y, size_t n, const byte *s);
void hputsnpxy(int px, int py, size_t n, const byte *s);

void eputs(const byte *s);
void eputsxy(int x, int y, const byte *s);
void eputspxy(int px, int py, const byte *s);

int hputch(int c);
int eputch(int c);

int haddattrxf(void (*attr)(bool), int whence);
int haddfontxf(void (*registerfont)(), void far *font, int whence);

int hprintxf(const byte *format, ...);
int hprintxfxy(int x, int y, const byte *format, ...);
int hprintxfpxy(int px, int py, const byte *format, ...);

/* Low level output */

int  _hputch(byte code1, byte code2);
void _eputch(byte c);

int  _hputchxy(byte code1, byte code2, int x, int y);
void _eputchxy(byte c, int x, int y);

int  _hputchpxy(byte code1, byte code2, int px, int py);
void _eputchpxy(byte c, int px, int py);

/* Output a number */

int hputnumdata(const char *string, const char *picture);
int hchecknumpicture(const char *string, const char *picture);

void hputlval(long lval, const byte *prefix);
int  hputdval(double dval, int width, int prec, const byte *prefix);

/* Set the current attribute */

void hsetbold(bool flag);
void hsetoutline(bool flag);
void hsetthreed(bool flag);
void hsetfaint(bool flag);
void hsetshadow(bool flag);
void hsetunder(bool flag);
void hsetframe(bool flag);
void hsetblock(bool flag);
void hsetreverse(bool flag);

void hsetbold24(bool flag);
void hsetoutline24(bool flag);
void hsetthreed24(bool flag);
void hsetfaint24(bool flag);
void hsetshadow24(bool flag);
void hsetunder24(bool flag);
void hsetframe24(bool flag);
void hsetblock24(bool flag);
void hsetreverse24(bool flag);

/* Set to the normal attribute */

void hnormattr(void);

/* Query the current attribute */

bool isbold(void);
bool isoutline(void);
bool isthreed(void);
bool isfaint(void);
bool isshadow(void);
bool isunder(void);
bool isframe(void);
bool isblock(void);
bool isreverse(void);

bool isbold24(void);
bool isoutline24(void);
bool isthreed24(void);
bool isfaint24(void);
bool isshadow24(void);
bool isunder24(void);
bool isframe24(void);
bool isblock24(void);
bool isreverse24(void);

/* Allow autoscroll when scroll needed */

void hallowautoscroll(bool allow);

/* Manipulate the graphics screen */

void hclrscr(void);
int  hclrscrxy(int x1, int y1, int x2, int y2);
int  hclrscrpxy(int px1, int py1, int px2, int py2);
int  hsolidbar(int x1, int y1, int x2, int y2, int color);
int  hsolidbarpxy(int px1, int py1, int px2, int py2, int color);

void hscroll(void);
void hbackscroll(void);
int  hscrollxy(int x1, int y1, int x2, int y2, int line);
int  hscrollpxy(int px1, int py1, int px2, int py2, int line);
int  hbackscrollxy(int x1, int y1, int x2, int y2, int line);
int  hbackscrollpxy(int px1, int py1, int px2, int py2, int line);

long htextsize(int x1, int y1, int x2, int y2);
int  hgettext(int x1, int y1, int x2, int y2, void far *destin);
int  hputtext(int x1, int y1, int x2, int y2, void far *source);
long himagesize(int px1, int py1, int px2, int py2);
int  hgetimage(int px1, int py1, int px2, int py2, void far *bitmap);
int  hputimage(int px, int py, void far *bitmap);

void hhline(int px, int py, int length, int color);
void hvline(int px, int py, int length, int color);
int  hrectangle(int left, int top, int right, int bottom, int color);

int  hgetpixel(int px, int py);
void hputpixel(int px, int py, int color);

int  hputsprite(int px1, int py1, int px2, int py2,
                void far *shape, void far *bitmask);

/* Set Hangul/graphics coordinates in the current window */

void hgotoxy(int x, int y);
void hgotopxy(int px, int py);

/* Set text justification, refer to settextjustify function of Turbo C */

void hsettextjustify(int horiz);

/* Set tab size */

void hsettabsize(int tabsize);

/* Set output mode and putch functions */

void hsetoutputmode(putfont_t *mode);
void hsetputch(putch_t *putch);

/* Set magnification factors of enlarged font */

void hsetenlarge(int xmag, int ymag);

/* Get/set bank(display page) of SVGA                       */
/* Use only in interrupt handlers or BGI interface routines */

int       hgetbank(void);
word      hgetbankseg(void);
void far *hsetbank(int bank);

/* Miscellaneos */

void far farmemset(void far *s, int c, size_t n);
void far farmemcpy(void far *dest, const void far *src, size_t n);
int  far farmemcmp(const void far *s1, const void far *s2, size_t n);
void far farmemadd(void far *dest, void far *src, int n);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Set the default character size                 */
/* Must be located at the outer area of functions */
/* where external variables are located           */
/* and after #include "hanout.h" or "hanlib.h"    */
/* The default is DEFCHARSIZE(CHARSIZE16)         */

#define DEFCHARSIZE(...) _DEFCHARSIZE(__VA_ARGS__)
#define _DEFCHARSIZE(putfont, putch) \
        putfont_t *_defputfont = (putfont); \
        putch_t *_defputch = (putch);

/* True-Color version of hgetpixel function */

#define hgetpixel24(px, py) (hgetpixel(px, py), _getcolor24)

/* Handle low level key input */

#define pause() ((void)getxch())


/** External variables *****************************************************/

/* The default putfont and putch to set the default character size */

extern putfont_t *_defputfont;
extern putch_t *_defputch;

/* Function pointers, hrestorecrtmode and hsetgraphmode */

extern void (far *hrestorecrtmode)(void);
extern void (far *hsetgraphmode)(void);

/* Function pointers(switches), _hgetpixel/_hputpixel   */
/* Faster than hgetpixel/hputpixel functions,           */
/* but uses absolute coordinates                        */
/* Use these functions only in speed-dependent routines */

extern int  (far *_hgetpixel)(int px, int py);
extern void (far *_hputpixel)(int px, int py, int color);

/* A variable which has a value of 24-bit color */

extern long _getcolor24;

/* A hook vector to hook user-specified extended formats */
/* for hprintxf... functions                             */
/* The default is NULL                                   */

extern void (*_hookxfmt)(bool enable, int num, char xfmt);

/* If false, blanks won't be cleared when backspace characters('\b') output */
/* The default is true                                                      */

extern bool _clearblank;

/* The height of the reversed portion of characters */
/* having block attribute                           */
/* Range: 0 ~ 16                                    */
/* The default is 8 (half height)                   */

extern int _blockheight;

/* If true, '\n'(LF) will be a newline(CR/LF pair), */
/* otherwise '\n' will be a linefeed(LF) only       */
/* The default is true                              */

extern bool _islinefeednewline;

/* If true, all control code will not be recognized */
/* The default is false                             */

extern bool _noctrlcode;

/* An option of hputch                                 */
/* If true, the cursor will advance                    */
/* when the 1st byte of the Hangul character is passed */
/* The default is false                                */

extern bool _allowhan1stcursormove;

/* An option of hgetnumdata, hputnumdata and hstrnumtopic functions */
/* If true, blanks after point '.' will be filled with zero '0'     */
/* otherwise will be left                                           */
/* The default is true                                              */

extern bool _filltailblankzero;

/* An option of hgetnumdata, hputnumdata and hchecknumpicture functions */
/* If false, the parameter picture will not be checked anyway           */
/* Otherwise picture will fully be checked for safety                   */
/* Normally, if picture is a (valid) string constant                    */
/* this option may be set false to speed up, especially for hputnumdata */
/* The default is true                                                  */

extern bool _checknumpicture;

/* Options of hputlval and hputdval functions */

extern bool _putplussign;      /* The default is false */
extern bool _signafterprefix;  /* The default is false */

/* Options of hputlval function */

extern int  _outputradix;  /* The default is 10   */
extern bool _putcomma;     /* The default is true */

/* Options of hputdval function */

extern const char *_hugedval;  /* The default is "+OVERFLOW" */

#endif

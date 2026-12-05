/*
 *      File HANPUT.H
 *      A Header for Output Functions
 *      '92.4.24-25, 5.3,24
 *      '93.5.6, 7.13, 8.4
 *      '95.5.16,29, 6.7,9
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#ifndef _HANPUT_H_
#define _HANPUT_H_

#ifndef _CHKVER_H_
    #include "chkver.h"
#endif

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constants ********************************************************/

/* Output modes, parameters to hsetoutputmode function */

#define OVERWRITE         (&_putfont16)     /* 8x16, 16x16 font  */
#define OVERLAP           (&_putORfont16)
#define OVERWRITE_ENLARGE (&_putfontx16)    /* Enlarged font     */
#define OVERLAP_ENLARGE   (&_putORfontx16)
#define OVERWRITE24       (&_putfont24)     /* 12x24, 24x24 font */
#define OVERLAP24         (&_putORfont24)

/* Putch functions, parameters to hsetputch function */

#define PUTCH16     (&_putch16)      /* 16 font, Standard Format     */
#define PUTCH24     (&_putch24)      /* 24 font, Standard Format     */
#define PUTCH16_FSG (&_putch16_fsg)  /* 16 font, Font Segment Format */
#define PUTCH24_FSG (&_putch24_fsg)  /* 24 font, Font Segment Format */


/** Type definitions *******************************************************/

typedef struct {
    void (far **hputfont)(int, int, void far *, int, int, int, int);
    void (far **eputfont)(int, int, void far *, int, int, int, int);
    int charspace, linespace;
    int xmag, ymag;
} putfont_t;

typedef struct {
    int (*hputchapxy)(codeidx_t *codeidx, int apx, int apy);
    int (*eputchapxy)(byte c, int apx, int apy);
} putch_t;

#ifndef ONOFF_T
    #define ONOFF_T
    typedef enum {OFF, ON} onoff_t;
#endif

#if !defined(__GRAPHX_DEF_) && !defined(__GRAPHICS_H)
    enum text_just {
        LEFT_TEXT = 0,
        CENTER_TEXT = 1,
        RIGHT_TEXT = 2,
        BOTTOM_TEXT = 0,  /* Not supported */
        TOP_TEXT = 2,     /* Not supported */
    };
#endif

#ifndef XKEY_T
    #define XKEY_T
    typedef struct {
        int key;
        int scan;
        word status;
    } xkey_t;
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Mouse interface */

int mou__entry(int px, int py, int width, int height);
int mou__exit(void);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Mouse interface */

#define mou_entry(px, py, width, height) \
        ((void)((_mouhiddenlevel == 0) ? \
        mou__entry(px, py, width, height) : 0))
#define mou_exit() ((void)((_mouhiddenlevel == 0) ? mou__exit() : 0))


/** External variables *****************************************************/

/* Information on output modes */

extern putfont_t _putfont16;
extern putfont_t _putORfont16;
extern putfont_t _putfontx16;
extern putfont_t _putORfontx16;
extern putfont_t _putfont24;
extern putfont_t _putORfont24;

/* Information on putch functions */

extern putch_t _putch16;
extern putch_t _putch24;
extern putch_t _putch16_fsg;
extern putch_t _putch24_fsg;

/* A hook vector called right after a character output */
/* by any of Hangul output functions                   */
/* The default is NULL                                 */

extern void (*_hookputch)(window_t *win, byte c, int apx, int apy);

/* A hook vector called when the window is needed to be scrolled  */
/* not by scroll functions (hscroll, etc)                         */
/* but by any of Hangul output functions                          */
/* If allowautoscroll(OFF), this vector will not be called at all */
/* The default is NULL                                            */

extern void (*_hookscroll)(wincoord_t *wc, window_t *win);

/* If false, blank lines won't be cleared when scroll */
/* The default is true                                */

extern bool _clearblankline;

/* The mouse hidden level, used only when the mouse is initialized */

extern /*const*/ int _mouhiddenlevel;

#endif

/*
 *      File _HANMOU.H
 *      A Kernel for Hangul Mouse Library
 *      (Event Handler Based Mouse Functions)
 *      '91.11.10,13-14, 12.4
 *      '92.2.5
 *      Written by Inkeon Lim
 */


#ifndef _HANMOU_KERN_
#define _HANMOU_KERN_

#ifndef _MOUI_H_
    #include "moui.h"
#endif

#ifndef _HANMOU_H_
    #include "hanmou.h"
#endif


/** Macro constants ********************************************************/

#define XFACTOR 0
#define YFACTOR 1
#define XSPEED  2
#define YSPEED  3

#define ARROWWIDTH  12
#define ARROWHEIGHT 20


/** Type definition ********************************************************/

/* The type of a mouse event handler */

#ifndef EVNHAND_T
    #define EVNHAND_T
    typedef void (far *evnhand_t)();
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

moucursor_t *mou__findvalidcursor(moucursor_t *moucursor);

void far mou_evnhandler();
void far mou_hookevn(mouevn_t evn, moubtnstat_t btnstat,
                     word mouapx, word mouapy);

void mou__handlemove(moubtnstat_t btnstat, int mouapx, int mouapy);
void mou__handlebtn(mouevn_t evn, moubtnstat_t btnstat,
                    int mouapx, int mouapy);

void mou__show(int mouapx, int mouapy);
void mou__hide(void);

int  mou__sethidareapxy(int px1, int py1, int px2, int py2);
bool mou_checkinhidarea(int mouapx, int mouapy);
bool mou__checkinhidarea(int mouapx, int mouapy, struct mouhidarea_t *hidarea);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

#define MOUXSPEED(xmax, factor) (int)(8.0 * 640 / (xmax) / (factor) + 0.5)
#define MOUYSPEED(ymax, factor) (int)(8.0 * 480 / (ymax) / (factor) + 0.5)


/** External variables *****************************************************/

extern moucursor_t _moucursor;
extern void far *_mouscrbuf;

extern volatile int _mouconflictcnt;

extern struct mouhidarea_t *_mouhidarea;

extern int _mouxfactor, _mouyfactor;

extern void (*_mouhookevn)(mouevn_t evn, moubtnstat_t btnstat,
                           int mouapx, int mouapy);

extern byte _mouarrowshapemono[(ARROWHEIGHT * ARROWWIDTH + 7) / 8];
extern byte _mouarrowshape16[(ARROWHEIGHT * ARROWWIDTH + 1) / 2];
extern byte _mouarrowshape256[ARROWHEIGHT * ARROWWIDTH];
extern word _mouarrowshape32768[ARROWHEIGHT * ARROWWIDTH];
extern byte _mouarrowmask[(ARROWWIDTH * ARROWHEIGHT + 7) / 8];

#endif

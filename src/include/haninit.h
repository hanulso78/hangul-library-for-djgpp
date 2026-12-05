/*
 *      File HANINIT.H
 *      A Header for Initializing Hangul Library
 *      '91.2.23,25, 3.19, 5.7, 8.26, 11.1,17, 12.26
 *      '92.1.1,6,25, 2.5
 *      '93.1.6, 5.1,15, 6.1, 10.25
 *      '94.11.8,27
 *      '95.3.18, 6.5
 *      '96.2.5
 *      Written by Inkeon Lim
 */


#ifndef _HANINIT_H_
#define _HANINIT_H_

#ifndef _HANCOORD_H_
    #include "hancoord.h"
#endif

#ifndef _HANFONT_H_
    #include "hanfont.h"
#endif

#ifndef _HANLINK_H_
    #include "hanlink.h"
#endif

#ifndef _HANMODE_H_
    #include "hanmode.h"
#endif

#ifndef _HANSELCT_H_
    #include "hanselct.h"
#endif


/** Macro constants ********************************************************/

/* The version of the Hangul Library, currently V2.4 */

#define HANLIBVER  0x0240

/* The date of the Hangul Library, currently 1993.10.25 */

#define HANLIBDATE 0x931025L

/* Default Hangul and English fonts */

#define DEFHANFONT FNT16_HAN10MD1
#define DEFENGFONT FNT16_ENGMD1

/* Calling time, used in _hookclosehan */

#define CLOSEHAN_BEFORE 0
#define CLOSEHAN_AFTER  1


/** Type definition ********************************************************/

typedef int (*initmode_t)(int);


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize the Hangul Library and the graphics mode */

void inithan(initmode_t initmode, int hanmode, hanfont_t hanfont,
             engfont_t engfont);

/* Close the Hangul Library and the graphics mode */

void closehan(void);

/* Change the graphics mode */

void changehan(initmode_t initmode, int hanmode, window_t *defwin);

int _gethanmode(int graphdriver, int graphmode);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Initialize the Hangul System */

/* If Turbo C++ 1.0, Borland C++ 2.0 or later */
#if defined(__DJGPP__) || __TCPLUSPLUS__ >= 0x0100 || __TURBOC__ == 0x0295 \
    || __BORLANDC__ >= 0x0200 || __TURBOC__ == 0x0297 || __TURBOC__ >= 0x0400
    #ifdef TEXTEMUL
        #define inithanlib(initmode, hanmode, hanfont, engfont) ( \
            linkhan(initmode##_##hanmode##_TEXTEMUL),             \
            inithan(initmode, hanmode, hanfont, engfont),         \
            selecthan(SELECT_TEXTEMUL, AUTOSELECT)                \
        )
    #else
        #define inithanlib(initmode, hanmode, hanfont, engfont) ( \
            linkhan(initmode##_##hanmode##_ALL),                  \
            inithan(initmode, hanmode, hanfont, engfont),         \
            selecthan(SELECT_ALL, AUTOSELECT)                     \
        )
    #endif
/* If Turbo C 2.0 or 2.01 */
#elif __TURBOC__ == 0x0201 || __TURBOC__ == 0x0200 || __TURBOC__ == 0x018d
    #ifdef TEXTEMUL
        #define inithanlib(initmode, hanmode, hanfont, engfont) ( \
            linkhan(__##initmode##hanmode##textemul__),           \
            inithan(initmode, hanmode, hanfont, engfont),         \
            selecthan(SELECT_TEXTEMUL, AUTOSELECT)                \
        )
    #else
        #define inithanlib(initmode, hanmode, hanfont, engfont) ( \
            linkhan(__##initmode##hanmode##all__),                \
            inithan(initmode, hanmode, hanfont, engfont),         \
            selecthan(SELECT_ALL, AUTOSELECT)                     \
        )
    #endif
/* If Turbo C 1.0 or 1.5 */
#elif defined(__TURBOC__)
    #error Turbo C 1.0 and 1.5 are not supported. Use later version.
/* Other C compilers */
#else
    #error Compile with Turbo C 2.0, Turbo C++ 1.0, Borland C++ 2.0 or later.
#endif

#define initgraph(graphdriver, graphmode, pathtodriver)  \
        (_pathtodriver = pathtodriver,                   \
        linkhan(BGIHAN_HANDETECT_ALL),                   \
        initbgihan(_gethanmode(graphdriver, graphmode)), \
        selecthan(SELECT_ALL, AUTOSELECT))


/** External variables *****************************************************/

/* Link tables for Turbo C 2.0 */

extern linkerptr_t far *__initfixreshan0all__;
extern linkerptr_t far *__initfixreshan1all__;
extern linkerptr_t far *__initfixreshan5all__;
extern linkerptr_t far *__initstdhan0all__;
extern linkerptr_t far *__initstdhan1all__;
extern linkerptr_t far *__initstdhan2all__;
extern linkerptr_t far *__initstdhan3all__;
extern linkerptr_t far *__initstdhan4all__;
extern linkerptr_t far *__initstdhan6all__;
extern linkerptr_t far *__initbgihan0all__;
extern linkerptr_t far *__initbgihan1all__;
extern linkerptr_t far *__initbgihan2all__;
extern linkerptr_t far *__initbgihan3all__;
extern linkerptr_t far *__initbgihan4all__;
extern linkerptr_t far *__initbgihan6all__;
extern linkerptr_t far *__inithiresstdhan10all__;
extern linkerptr_t far *__inithiresstdhan11all__;
extern linkerptr_t far *__inithiresstdhan12all__;
extern linkerptr_t far *__inithiresstdhan13all__;
extern linkerptr_t far *__inithiresstdhan14all__;
extern linkerptr_t far *__inithiresstdhan15all__;
extern linkerptr_t far *__inithiresstdhan16all__;
extern linkerptr_t far *__inithiresstdhan17all__;
extern linkerptr_t far *__inithiresbgihan10all__;
extern linkerptr_t far *__inithiresbgihan11all__;
extern linkerptr_t far *__inithiresbgihan12all__;
extern linkerptr_t far *__inithiresbgihan13all__;
extern linkerptr_t far *__inithiresbgihan14all__;
extern linkerptr_t far *__inithiresbgihan15all__;
extern linkerptr_t far *__inithiresbgihan16all__;
extern linkerptr_t far *__inithiresbgihan17all__;
extern linkerptr_t far *__inithicolstdhan20all__;
extern linkerptr_t far *__inithicolstdhan21all__;
extern linkerptr_t far *__inithicolstdhan22all__;
extern linkerptr_t far *__inithicolstdhan23all__;
extern linkerptr_t far *__inithicolstdhan24all__;
extern linkerptr_t far *__inithicolstdhan25all__;
extern linkerptr_t far *__inithicolstdhan26all__;
extern linkerptr_t far *__inithicolstdhan27all__;
extern linkerptr_t far *__inithicolbgihan20all__;
extern linkerptr_t far *__inithicolbgihan21all__;
extern linkerptr_t far *__inithicolbgihan22all__;
extern linkerptr_t far *__inithicolbgihan23all__;
extern linkerptr_t far *__inithicolbgihan24all__;
extern linkerptr_t far *__inithicolbgihan25all__;
extern linkerptr_t far *__inithicolbgihan26all__;
extern linkerptr_t far *__inithicolbgihan27all__;
extern linkerptr_t far *__inittruestdhan30all__;
extern linkerptr_t far *__inittruestdhan31all__;
extern linkerptr_t far *__inittruestdhan32all__;
extern linkerptr_t far *__inittruestdhan33all__;
extern linkerptr_t far *__inittruestdhan34all__;
extern linkerptr_t far *__inittruestdhan35all__;
extern linkerptr_t far *__inittruestdhan36all__;
extern linkerptr_t far *__inittruestdhan37all__;
extern linkerptr_t far *__inittruebgihan30all__;
extern linkerptr_t far *__inittruebgihan31all__;
extern linkerptr_t far *__inittruebgihan32all__;
extern linkerptr_t far *__inittruebgihan33all__;
extern linkerptr_t far *__inittruebgihan34all__;
extern linkerptr_t far *__inittruebgihan35all__;
extern linkerptr_t far *__inittruebgihan36all__;
extern linkerptr_t far *__inittruebgihan37all__;
extern linkerptr_t far *__initxhan40all__;
extern linkerptr_t far *__initxhan41all__;
extern linkerptr_t far *__initxhan42all__;
extern linkerptr_t far *__initxhan43all__;
extern linkerptr_t far *__initxhan44all__;
extern linkerptr_t far *__initxhan45all__;
extern linkerptr_t far *__initxhan46all__;
extern linkerptr_t far *__initxhan47all__;

extern linkerptr_t far *__initfixreshan0textemul__;
extern linkerptr_t far *__initfixreshan1textemul__;
extern linkerptr_t far *__initfixreshan5textemul__;
extern linkerptr_t far *__initstdhan0textemul__;
extern linkerptr_t far *__initstdhan1textemul__;
extern linkerptr_t far *__initstdhan2textemul__;
extern linkerptr_t far *__initstdhan3textemul__;
extern linkerptr_t far *__initstdhan4textemul__;
extern linkerptr_t far *__initstdhan6textemul__;
extern linkerptr_t far *__initbgihan0textemul__;
extern linkerptr_t far *__initbgihan1textemul__;
extern linkerptr_t far *__initbgihan2textemul__;
extern linkerptr_t far *__initbgihan3textemul__;
extern linkerptr_t far *__initbgihan4textemul__;
extern linkerptr_t far *__initbgihan6textemul__;
extern linkerptr_t far *__inithiresstdhan10textemul__;
extern linkerptr_t far *__inithiresstdhan11textemul__;
extern linkerptr_t far *__inithiresstdhan12textemul__;
extern linkerptr_t far *__inithiresstdhan13textemul__;
extern linkerptr_t far *__inithiresstdhan14textemul__;
extern linkerptr_t far *__inithiresstdhan15textemul__;
extern linkerptr_t far *__inithiresstdhan16textemul__;
extern linkerptr_t far *__inithiresstdhan17textemul__;
extern linkerptr_t far *__inithiresbgihan10textemul__;
extern linkerptr_t far *__inithiresbgihan11textemul__;
extern linkerptr_t far *__inithiresbgihan12textemul__;
extern linkerptr_t far *__inithiresbgihan13textemul__;
extern linkerptr_t far *__inithiresbgihan14textemul__;
extern linkerptr_t far *__inithiresbgihan15textemul__;
extern linkerptr_t far *__inithiresbgihan16textemul__;
extern linkerptr_t far *__inithiresbgihan17textemul__;
extern linkerptr_t far *__inithicolstdhan20textemul__;
extern linkerptr_t far *__inithicolstdhan21textemul__;
extern linkerptr_t far *__inithicolstdhan22textemul__;
extern linkerptr_t far *__inithicolstdhan23textemul__;
extern linkerptr_t far *__inithicolstdhan24textemul__;
extern linkerptr_t far *__inithicolstdhan25textemul__;
extern linkerptr_t far *__inithicolstdhan26textemul__;
extern linkerptr_t far *__inithicolstdhan27textemul__;
extern linkerptr_t far *__inithicolbgihan20textemul__;
extern linkerptr_t far *__inithicolbgihan21textemul__;
extern linkerptr_t far *__inithicolbgihan22textemul__;
extern linkerptr_t far *__inithicolbgihan23textemul__;
extern linkerptr_t far *__inithicolbgihan24textemul__;
extern linkerptr_t far *__inithicolbgihan25textemul__;
extern linkerptr_t far *__inithicolbgihan26textemul__;
extern linkerptr_t far *__inithicolbgihan27textemul__;
extern linkerptr_t far *__inittruestdhan30textemul__;
extern linkerptr_t far *__inittruestdhan31textemul__;
extern linkerptr_t far *__inittruestdhan32textemul__;
extern linkerptr_t far *__inittruestdhan33textemul__;
extern linkerptr_t far *__inittruestdhan34textemul__;
extern linkerptr_t far *__inittruestdhan35textemul__;
extern linkerptr_t far *__inittruestdhan36textemul__;
extern linkerptr_t far *__inittruestdhan37textemul__;
extern linkerptr_t far *__inittruebgihan30textemul__;
extern linkerptr_t far *__inittruebgihan31textemul__;
extern linkerptr_t far *__inittruebgihan32textemul__;
extern linkerptr_t far *__inittruebgihan33textemul__;
extern linkerptr_t far *__inittruebgihan34textemul__;
extern linkerptr_t far *__inittruebgihan35textemul__;
extern linkerptr_t far *__inittruebgihan36textemul__;
extern linkerptr_t far *__inittruebgihan37textemul__;
extern linkerptr_t far *__initxhan40textemul__;
extern linkerptr_t far *__initxhan41textemul__;
extern linkerptr_t far *__initxhan42textemul__;
extern linkerptr_t far *__initxhan43textemul__;
extern linkerptr_t far *__initxhan44textemul__;
extern linkerptr_t far *__initxhan45textemul__;
extern linkerptr_t far *__initxhan46textemul__;
extern linkerptr_t far *__initxhan47textemul__;

/* The path to the BGI drivers, if needed, in BGI Mode */
/* The default is "", ie. the current directory        */

extern char *_pathtodriver;

/* A hook vector called when Hangul Library is closed */
/* by closehan function or program termination        */

extern void (*_hookclosehan)(int when);

/* The stack size is extended from 4096 byte to 8192 byte in Hangul Lib     */
/* This is only valid in large data models like Compact and Large Models    */
/* In small data models like Small and Medium,                              */
/* Total size of the static data, the near heap and the stack is always 64K */
/* If larger size needed, write the following code out of functions,        */
/* then _stklen defined in Hangul Library and Turbo C's Cx.LIB              */
/* will be ignored,                                                         */
/*                                                                          */
/* unsigned _stklen = nnnnn;                                                */
/*                                                                          */
/* where nnnnn is the byte size of the stack                                */

extern unsigned _stklen;

#endif

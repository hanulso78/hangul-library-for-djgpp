/*
 *      File HANDETEC.H
 *      A Header for Detecting Video Boards
 *      '92.2.5
 *      '93.3.11, 7.13, 10.22
 *      '94.8.7,12,23, 11.2
 *      '96.1.3
 *      Written by Inkeon Lim
 */


#ifndef _HANDETEC_H_
#define _HANDETEC_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Type definitions *******************************************************/

/* Information on Super VGA */

#ifndef SVGAINFO_T
    #define SVGAINFO_T
    typedef struct _svgainfo_t {
        int ID;          /* ID of Super VGA chip family     */
        int chipID;      /* ID of Super VGA chip revision   */
        size_t memsize;  /* On-board memory size in K bytes */
        bool rwbank;     /* R/W Dual Bank support           */
        bool (far *detectsvga)(void);
        word (far *getmodenum)(int hanmode);
        bool (far *checkmemsize)(int hanmode);
        int  (far *setmode)(int hanmode);
        word (far *setbank)(void);
        word (far *setrbank)(void);
        word (far *setwbank)(void);
        void (far *resetmode)(void);
        struct _svgainfo_t far *nextinfo;
    } svgainfo_t;
#endif

#if !defined(__GRAPHX_DEF_) && !defined(__GRAPHICS_H)
    enum graphics_drivers {
        DETECT,
        CGA, MCGA, EGA, EGA64, EGAMONO, IBM8514,
        HERCMONO, ATT400, VGA, PC3270,
        CURRENT_DRIVER = -1
    };
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Autodetect graphics drivers */

int  far _detectgraph(void);  /* Autodetect HGC/EGA/Standard VGA */
bool far _detecthgc(void);    /* Autodetect HGC                  */

svgainfo_t far *far _detectsvga(void);  /* Autodetect Super VGAs */

/* Detect CPUs */

bool far _detect80286(void);  /* Detect 80286 or higher CPUs */
bool far _detect80386(void);  /* Detect 80386 or higher CPUs */
bool far _detect80486(void);  /* Detect 80486 or higher CPUs */

/* Detect BIOS */

bool far _detectatbios(void);      /* Detect AT BIOS                */
bool far _detectextkbdbios(void);  /* Detect extended keyboard BIOS */

/* Miscellaneos */

int far farmemcmp(const void far *s1, const void far *s2, size_t n);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* If graphics adapter is EGA, true. Otherwise false */

extern bool _isega;

/* If true, detect VESA only */
/* The default is false      */

extern bool _detectVESAonly;

#endif

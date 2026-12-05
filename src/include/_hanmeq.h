/*
 *      File _HANMEQ.H
 *      A Kernel for Hangul Mouse Library
 *      (Event Queue Based Mouse Functions)
 *      '92.1.7, 2.5
 *      '93.8.8
 *      '96.2.10
 *      Written by Inkeon Lim
 */


#ifndef _HANMEQ_KERN_
#define _HANMEQ_KERN_

#ifndef _HANMEQ_H_
    #include "hanmeq.h"
#endif


/** Macro functions ********************************************************/

#ifndef mou_ismelted
    #define mou_ismelted() (_moufrozenlevel == 0)
    #define mou_isfrozen() (_moufrozenlevel != 0)
    #define mou_freeze()   ((*(int *)&_moufrozenlevel)--)
    #define mou_melt() \
            (mou_ismelted() ? _dummy++ : (*(int *)&_moufrozenlevel)++)
#endif


/** External variables *****************************************************/

extern mouevnque_t *_meq;
extern volatile int _meqcurpos, _meqlastpos;
extern volatile clock_t _meqlastldown, _meqlastrdown;

extern /*const*/ bool _mouactive;
extern /*const*/ int _moufrozenlevel;

extern int _dummy;

#endif

/*
 *      File _HANCLIP.H
 *      Clipping
 *      '95.2.15, 3.3-5
 *      '96.1.18
 *      Written by Inkeon Lim
 */


#ifndef __HANCLIP_H_
#define __HANCLIP_H_

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void far __checkarea(void);
void far __cliparea(void);
void far __clippnt(void);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

extern wincoord_t __defclipwin;

extern void (far *_checkarea)(void);
extern void (far *_cliparea)(void);
extern void (far *_clippnt)(void);

extern bool _isfardataptr;

#endif

/*
 *      File HANCLIP.H
 *      Clipping
 *      '95.2.15, 3.3-5,12
 *      '96.1.15, 2.4
 *      Written by Inkeon Lim
 */


#ifndef _HANCLIP_H_
#define _HANCLIP_H_

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constant *********************************************************/

#define DEFCLIPWIN _defclipwin


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void hsetclip(bool on);

int hsetclipwin(int left, int top, int right, int bottom);
int hsetclipwinpxy(int left, int top, int right, int bottom);

void _hsetcurclipwin(wincoord_t **clipwin);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

#define hsetcurclipwin(clipwin) _hsetcurclipwin((wincoord_t **)&(clipwin))

#define isclip() _isclip

#define hgetCCW() (*_CCWp)
#define hgetCCWp() _CCWp

#define hsetvcoord(on) (_CW->vcoord = (on), hsetclip((on) ? true : _isclip))
#define isvcoord() (_CW->vcoord)


/** External variables *****************************************************/

extern wincoord_t *_defclipwin;
extern wincoord_t **_CCWp;

extern bool _isclip;

extern window_t *_CW;

#endif

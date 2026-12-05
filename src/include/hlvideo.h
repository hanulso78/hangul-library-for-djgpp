/*
 *      File HLVIDEO.H
 *      Display memory access of the DJGPP port (internal header)
 *
 *      The original device drivers addressed display memory through
 *      segment registers and switched 64K banks by hand.  Here every
 *      driver sees the frame buffer as one linear range of bytes that
 *      starts at offset 0; this module maps an offset to
 *
 *        - the VGA window at A000:0000 (standard VGA modes),
 *        - a 64K VESA window with bank switching, or
 *        - a VESA linear frame buffer.
 */


#ifndef _HLVIDEO_H_
#define _HLVIDEO_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif

#include <sys/farptr.h>


/** Type definition ********************************************************/

typedef struct {
    int sel;             /* Selector that reaches display memory          */
    unsigned long base;  /* Offset of the frame buffer in that selector   */
    int banked;          /* Nonzero: 64K window, needs hl_setbank         */
    int bankunits;       /* VBE window position units per 64K             */
    int dualwin;         /* Nonzero: window B must follow window A        */
    int curbank;         /* Current bank (64K units), -1 if unknown       */
    int lfbsel;          /* Selector allocated for the linear frame buffer */
    unsigned long lfblinear;  /* Linear address of the mapping            */
    unsigned long lfbsize;    /* Size of the mapping                      */
} hlvideo_t;


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Select how display memory is reached */

void hl_video_setwindow(unsigned seg);       /* Plain window, no banks    */
void hl_video_setbanked(unsigned seg, int bankunits, int dualwin);
int  hl_video_setlfb(unsigned long physaddr, unsigned long size);
void hl_video_release(void);                 /* Free the LFB mapping      */

/* Bank switching (bank = 64K unit) */

void hl_setbank(int bank);

/* Block transfer between program memory and the frame buffer */

void hl_vwrite(unsigned long off, const void *buf, unsigned n);
void hl_vread(unsigned long off, void *buf, unsigned n);
void hl_vfill(unsigned long off, int value, unsigned n);

#ifdef __cplusplus
}
#endif


/** External variable ******************************************************/

extern hlvideo_t hl_video;

/* Nonzero while a device driver function is drawing.  The mouse      */
/* interrupt does not draw the mouse cursor while it is nonzero.      */

extern volatile int _hldevbusy;

/* Called when a device driver function ends, if not NULL.  The mouse   */
/* module handles here the events that came while the driver was busy. */

extern void (*volatile _hlafterdraw)(void);

#define hl_devleave() \
        do { \
            if (--_hldevbusy == 0 && _hlafterdraw != NULL) _hlafterdraw(); \
        } while (0)


/** Inline functions *******************************************************/

/* Translate a frame buffer offset into an offset of hl_video.sel,  */
/* switching the bank if necessary.  Valid until the next call.     */

static __inline__ unsigned long hl_vaddr(unsigned long off)
{
    if (hl_video.banked) {
        int bank = (int)(off >> 16);

        if (bank != hl_video.curbank) hl_setbank(bank);
        return hl_video.base + (off & 0xffffUL);
    }
    return hl_video.base + off;
}

static __inline__ unsigned hl_vpeekb(unsigned long off)
{
    return _farpeekb(hl_video.sel, hl_vaddr(off));
}

static __inline__ void hl_vpokeb(unsigned long off, unsigned value)
{
    _farpokeb(hl_video.sel, hl_vaddr(off), value);
}

#endif

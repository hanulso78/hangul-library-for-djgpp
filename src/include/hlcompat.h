/*
 *      File HLCOMPAT.H
 *      Compatibility layer of the DJGPP port of the Hanla Pro library
 *
 *      The original library was written for the 16-bit segmented memory
 *      models of Turbo C 2.0 / Borland C++ 3.x.  DJGPP programs run in a
 *      32-bit flat address space, so every far/near/huge qualifier simply
 *      disappears and the far heap/far string functions map to the normal
 *      C library ones.
 */


#ifndef _HLCOMPAT_H_
#define _HLCOMPAT_H_

#ifndef __DJGPP__
    #error This port of the Hanla Pro library needs DJGPP (32-bit DOS, DPMI).
#endif

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <dpmi.h>
#include <pc.h>


/** Name clashes with the DJGPP C library **********************************/

/* <pc.h> declares its own getxkey(); the Hanla Pro one keeps its name in  */
/* source code and gets a private link name.                               */
/* <conio.h> is included here because it defines the same enum COLORS as   */
/* hancolor.h, which then leaves its own definition out.                   */

#define getxkey hl_getxkey


/** Clock ******************************************************************/

/* The library and the programs written for it count time in BIOS timer */
/* ticks (18.2 per second), which is what clock() returned in Turbo C.  */
/* The clock() of DJGPP runs at 91 ticks per second.                    */

#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif
clock_t hl_clock(void);
#ifdef __cplusplus
}
#endif

#define __CLOCK_T
#undef CLK_TCK
#define CLK_TCK 18.2
#define clock() hl_clock()


/** Idle hook **************************************************************/

/* Called whenever the library reads the keyboard or the state of the  */
/* mouse.  The mouse library uses it to poll the mouse driver, because */
/* this port has no asynchronous mouse event handler.  A program that  */
/* waits in a loop of its own without calling the library can call     */
/* hl_idle() there to keep the mouse cursor moving.                    */

#ifdef __cplusplus
extern "C" {
#endif
extern void (*hl_idlehook)(void);
#ifdef __cplusplus
}
#endif

#define hl_idle() ((void)((hl_idlehook != NULL) ? (hl_idlehook(), 0) : 0))


/** Memory model keywords **************************************************/

#ifndef far
    #define far
#endif
#ifndef near
    #define near
#endif
#ifndef huge
    #define huge
#endif
#ifndef cdecl
    #define cdecl
#endif
#ifndef pascal
    #define pascal
#endif


/** Far heap and far memory functions **************************************/

#define farmalloc(n)        malloc(n)
#define farcalloc(n, s)     calloc((n), (s))
#define farrealloc(p, n)    realloc((p), (n))
#define farfree(p)          free(p)

#define _fmemcpy            memcpy
#define _fmemmove           memmove
#define _fmemset            memset
#define _fmemcmp            memcmp
#define _fmemchr            memchr
#define _fstrcpy            strcpy
#define _fstrncpy           strncpy
#define _fstrcat            strcat
#define _fstrlen            strlen
#define _fstrcmp            strcmp
#define _fstrchr            strchr

#ifndef movmem
    #define movmem(src, dest, n)  memmove((dest), (src), (n))
#endif
#ifndef setmem
    #define setmem(dest, n, c)    memset((dest), (c), (n))
#endif


/** Turbo C library functions and macros ***********************************/

#ifndef __cplusplus
    #ifndef min
        #define min(a, b) (((a) < (b)) ? (a) : (b))
    #endif
    #ifndef max
        #define max(a, b) (((a) > (b)) ? (a) : (b))
    #endif
#endif

/* random(n) of Turbo C: a number from 0 to n - 1 (not the BSD random()) */

#define random(n)   ((int)(rand() % (n)))
#define randomize() srand((unsigned)time(NULL))

#ifdef __cplusplus
extern "C" {
#endif
char *hl_strset(char *s, int c);
#ifdef __cplusplus
}
#endif

#define strset(s, c) hl_strset((s), (c))

/* _open() of Turbo C takes the O_... flags of open(); the _open() of */
/* DJGPP takes the access mode of the DOS call and would fail on them */

#include <fcntl.h>
#include <io.h>
#include <unistd.h>

#define _open(path, flags) open((path), (flags))

/* Free memory: there is no separate far heap */

#define coreleft()    ((unsigned long)_go32_dpmi_remaining_physical_memory())
#define farcoreleft() ((unsigned long)_go32_dpmi_remaining_physical_memory())


/** Real mode memory and BIOS access ***************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Read and write conventional (below 1M) memory at seg:off */

unsigned hl_peekb(unsigned seg, unsigned off);
unsigned hl_peekw(unsigned seg, unsigned off);
void hl_pokeb(unsigned seg, unsigned off, unsigned value);
void hl_pokew(unsigned seg, unsigned off, unsigned value);

/* Call the video BIOS (INT 10h) with AX, BX, CX and DX; return AX */

unsigned hl_int10(unsigned ax, unsigned bx, unsigned cx, unsigned dx);

/* The transfer buffer is used to exchange blocks with real mode code */

unsigned long hl_tbaddr(void);    /* linear address   */
unsigned hl_tbseg(void);          /* real mode segment */
unsigned hl_tbsize(void);

#ifdef __cplusplus
}
#endif

#endif

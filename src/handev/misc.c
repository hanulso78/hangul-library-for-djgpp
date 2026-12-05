/*
 *      File MISC.C
 *      Miscellaneous low level functions
 *
 *      DJGPP port of HANDEV\MISC\FMEM*.ASM, CHKAREA.ASM, CLIPAREA.ASM and
 *      CLIPPNT.ASM.
 */


#include "hanout.h"
#include "_hanclip.h"


/** Far memory functions ***************************************************/

void far farmemset(void far *s, int c, size_t n)
{
    memset(s, c, n);
}

void far farmemcpy(void far *dest, const void far *src, size_t n)
{
    memcpy(dest, src, n);
}

/* OR n bytes of src to dest: combines the elements of a Hangul font */

void far farmemadd(void far *dest, void far *src, int n)
{
    byte *d = (byte *)dest;
    const byte *s = (const byte *)src;

    while (n-- > 0) *d++ |= *s++;
}


/** Clipping ***************************************************************/

/*
 * In the original these were register level subroutines that the device
 * drivers called through the pointers _checkarea, _cliparea and _clippnt
 * when clipping was on.  The drivers of this port clip by themselves
 * (see cliprect in devpack.c and devplan.c); the functions remain only
 * because hsetclip stores their addresses.
 */

void far __checkarea(void)
{
}

void far __cliparea(void)
{
}

void far __clippnt(void)
{
}


/** Turbo C library functions **********************************************/

char *hl_strset(char *s, int c)
{
    char *p;

    for (p = s; *p != '\0'; p++) *p = (char)c;
    return s;
}

/*
 *      File HSETBANK.C
 *      DJGPP port: set the bank of the display memory
 */


#include <sys/nearptr.h>
#include "hanout.h"
#include "hlvideo.h"
#include "_hanout.h"

/*
 * Set the bank and return a pointer to the 64K window of the display
 * memory, as the original did.
 *
 * A flat model program reaches conventional memory through "near
 * pointers", which the DPMI host may refuse (Windows NT and its
 * descendants do).  In that case, or when a linear frame buffer is in
 * use, NULL is returned; the bank, if any, is set all the same.
 */

void far *hsetbank(int bank)
{
    static int nearptr = -1;

    if (bank != 255 && bank != _bank) hl_setbank(bank);
    if (hl_video.lfbsel != 0) return NULL;
    if (nearptr < 0) nearptr = __djgpp_nearptr_enable() ? 1 : 0;
    if (!nearptr) return NULL;
    return (void *)(_dispseg * 16UL + __djgpp_conventional_base);
}

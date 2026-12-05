/*
 *      File DETECT.C
 *      Detect the hardware
 *
 *      DJGPP port of HANDEV\MISC\DET*.ASM.  A 32-bit DPMI program always
 *      runs on a 80386 or better with an AT BIOS, so most of the answers
 *      are known in advance.
 */


#include <dpmi.h>
#include "handetec.h"

/* Autodetect the graphics adapter; this port knows only the VGA */

int far _detectgraph(void)
{
    __dpmi_regs r;

    memset(&r, 0, sizeof(r));
    r.x.ax = 0x1a00;                /* Read display combination code */
    __dpmi_int(0x10, &r);
    if (r.h.al == 0x1a && (r.h.bl == 0x07 || r.h.bl == 0x08)) return VGA;
    return ERROR;
}

bool far _detecthgc(void)
{
    return false;
}

bool far _detect80286(void)
{
    return true;
}

bool far _detect80386(void)
{
    return true;
}

bool far _detect80486(void)
{
    /* The AC flag (bit 18 of EFLAGS) can be changed on a 80486 or later */
    unsigned long f1, f2;

    __asm__ __volatile__ (
        "pushfl\n\t"
        "popl %0\n\t"
        "movl %0, %1\n\t"
        "xorl $0x40000, %1\n\t"
        "pushl %1\n\t"
        "popfl\n\t"
        "pushfl\n\t"
        "popl %1\n\t"
        "pushl %0\n\t"
        "popfl"
        : "=&r" (f1), "=&r" (f2));
    return ((f1 ^ f2) & 0x40000UL) != 0;
}

bool far _detectatbios(void)
{
    return true;
}

/* Detect extended keyboard BIOS: bit 4 of the keyboard flag at 0040:0096 */

bool far _detectextkbdbios(void)
{
    return (hl_peekb(0x0040, 0x0096) & 0x10) != 0;
}

int far farmemcmp(const void far *s1, const void far *s2, size_t n)
{
    return memcmp(s1, s2, n);
}

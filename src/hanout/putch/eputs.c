/*
 *      File EPUTS.C
 *      Function eputs
 *      '90.8.2
 *      Written by Inkeon Lim
 */


#include "hanout.h"


void eputs(const byte *s)
{
    while (*s) _eputch(*s++);
}

/*
 *      File HPUTS.C
 *      Function hputs
 *      '90.8.2
 *      Written by Inkeon Lim
 */


#include "hanout.h"


void hputs(const byte *s)
{
    byte c;

    for (; *s; s++) {
        c = *s;
        if (c >= 128) {
            if (*++s) _hputch(c, *s);
            else return;
        } else _eputch(c);
    }
}

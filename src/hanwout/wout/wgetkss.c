/*
 *      File GETKSS.C
 *      Function getkssfont
 *      '92.5.13
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


kssfont_t wgetkssfont(window_t *win)
{
    return win->KSS;
}

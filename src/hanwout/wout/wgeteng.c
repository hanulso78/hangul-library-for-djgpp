/*
 *      File GETENG.C
 *      Function getengfont
 *      '91.7.10,15
 *      '92.5.10
 *      Written by Inkeon Lim
 */


#include "hanwout.h"


engfont_t wgetengfont(window_t *win)
{
    return win->ENG;
}

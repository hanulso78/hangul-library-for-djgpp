/*
 *      File INITHAN.C
 *      Initialize Hangul System
 *      '90.8.19,24, 9.9
 *      '91.4.26
 *      '92.1.7
 *      '95.6.9
 *      Written by Inkeon Lim
 */


#include "haninit.h"


void inithan(initmode_t initmode, int hanmode, hanfont_t hanfont,
             engfont_t engfont)
{
    _defhanfont = hanfont;
    _defengfont = engfont;
    initmode(hanmode);
}

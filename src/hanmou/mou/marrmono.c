/*
 *      File MARRMONO.C
 *      Arrow-type Mouse Cursor for Monochrome Mode
 *      '92.3.31
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "hanmou.h"
#include "_hanmou.h"


byte _mouarrowshapemono[(ARROWWIDTH * ARROWHEIGHT + 7) / 8] = {
    0x00, 0x04, 0x00, 0x60, 0x07,
    0x00, 0x78, 0x07, 0xc0, 0x7e,
    0x07, 0xf0, 0x7f, 0x87, 0xfc,
    0x7e, 0x07, 0x60, 0x66, 0x04,
    0x30, 0x03, 0x00, 0x18, 0x01,
    0x80, 0x0c, 0x00, 0xc0, 0x00,
};

moucursor_t _mouarrowmono = {
    ARROWWIDTH, ARROWHEIGHT,
    0, 0,
    _mouarrowshapemono,
    _mouarrowmask,
    MAXMONOCOLOR,
    NULL
};

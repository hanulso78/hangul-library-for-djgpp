/*
 *      File MARROW.C
 *      Arrow-type Mouse Cursor for Monochrome and 16 Color Modes
 *      '92.3.31
 *      Written by Inkeon Lim
 */


#include "hancolor.h"
#include "hanmou.h"
#include "_hanmou.h"


moucursor_t _mouarrow = {
    ARROWWIDTH, ARROWHEIGHT,
    0, 0,
    _mouarrowshapemono,
    _mouarrowmask,
    MAXMONOCOLOR,
    &_mouarrow16
};

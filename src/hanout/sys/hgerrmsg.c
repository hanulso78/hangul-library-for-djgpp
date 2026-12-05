/*
 *      File HGERRMSG.C
 *      Function hgrapherrormsg
 *      '91.4.27, 8.18
 *      Written by Inkeon Lim
 */


#include "hanerror.h"


#define MAXERROR 40


static int _errmap[MAXERROR] = {
     0,  1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1,  2,  3,  4,  5, -1, -1, -1, -1, -1,
    -1,  6,  7, -1, -1, -1, -1, -1, -1, -1,
    -1,  8,  9, 10, 11, 12, -1, -1, -1, -1,
};

static char *_errlist[] = {
    "No error occured",
    "Error occured",

    "Adapter not detected",
    "BGI driver not linked",
    "BGI driver not found",
    "Super VGA memory not enough",

    "Out of range",
    "Out of memory",

    "File not found",
    "File size wrong",
    "Reading error",

    "Top of stack",
    "Stack overflow",
};


char *hgrapherrormsg(int errorcode)
{
    if (errorcode > NOERROR || errorcode <= -MAXERROR
        || _errmap[errorcode] == -1)
        return "";
    return _errlist[_errmap[-errorcode]];
}

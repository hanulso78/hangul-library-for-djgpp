/*
 *      File L_SUB.C
 *      Subroutines for Line Input
 *      '90.8.10-11,28-29, 9.2-4
 *      '91.3.23,25-28, 4.5, 6.11,22
 *      '94.12.6
 *      '95.8.20, 9.7
 *      Written by Inkeon Lim
 */


#include "extkey.h"
#include "hanin.h"
#include "_hanin.h"


bool line_inshanspace(line_t *line)
{
    byte *s = line->str;
    int pos = line->curp;

    if (line->curp > line->max - 2) return false;

    if (_insertmode) line->hins(line);
    else {
        if (s[pos] == '\0' || s[pos + 1] == '\0') s[pos + 2] = '\0';
        else if (ishangul1st(s, pos + 1)) s[pos + 2] = ' ';
        s[pos] = s[pos + 1] = ' ';
    }

    return true;
}

bool line_fixeng(line_t *line, byte c)
{
    byte *s = line->str;
    int pos = line->curp;

    if (_insertmode) line->eins(line);
    else if (s[pos] == '\0') s[pos + 1] = '\0';
    else if (ishangul1st(s, pos)) s[pos + 1] = ' ';

    s[pos] = c;

    if (pos < line->max - 1) line->curp++;

    return true;
}

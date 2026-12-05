/*
 *      File RELHJA.C
 *      Release Hanja Font
 *      '92.5.13,23
 *      '95.6.3,7
 *      Written by Inkeon Lim
 */


#include <io.h>
#include <unistd.h>
#include <string.h>
#include "hanfont.h"
#include "_hanfont.h"


int _hanjahandle = ERROR;
int _hanjaheadersize;  /* = 0 */


void _hputhanja(byte hanjafont[], int hanjapos, int hanjasize)
{
    long result;

    result = lseek(_hanjahandle, _hanjaheadersize +
                   (long)hanjapos * hanjasize, SEEK_SET);
    if (result != -1L) result = _read(_hanjahandle, hanjafont, hanjasize);
    if (result <= 0L) memset(hanjafont, 0x00, hanjasize);
}

void releasehanjafont(void)
{
    if (_hanjahandle == ERROR) return;

    _close(_hanjahandle);
    _hanjahandle = ERROR;
}

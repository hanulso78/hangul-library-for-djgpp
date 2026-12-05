/*
 *      File LDHAN24.C
 *      Load 24x24 Hangul Font
 *      '95.5.16,29, 6.6-7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfnt24.h"
#include "_hanfont.h"


int loadhanfont24(int id, char *hanfont, haninfo_t *hinfo)
{
    byte *bufptr;
    int handle;
    unsigned fontsize;

    if (id < 0 || id >= _maxhanfont ||
        _HANp != NULL && _HANp[id].header != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(hanfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    fontsize = hinfo->initial * INITIALNUM
               + hinfo->medial * MEDIALNUM
               + hinfo->final * FINALNUM;
    fontsize *= FS24X24;
    if (_checkfontsize && filelength(handle) != fontsize)
        return (_errorcode = ERR_WRONGSIZE);

    if (_HANp == NULL) {
        _HANp = calloc(_maxhanfont, sizeof(*_HANp));
        if (_HANp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    bufptr = malloc(fontsize);
    if (bufptr == NULL) return (_errorcode = ERR_OUTOFMEM);

    if (_read(handle, bufptr, fontsize) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    _HANp[id].header = bufptr;
    _HANp[id].body = bufptr;
    _HANp[id].fontindex = hinfo->fontindex;
    _HANp[id].initial = hinfo->initial;
    _HANp[id].medial = hinfo->medial;
    _HANp[id].final = hinfo->final;

    return changehanfont(id);
}

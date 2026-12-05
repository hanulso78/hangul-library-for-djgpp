/*
 *      File LDHGR.C
 *      Load Hangul Graphics Font
 *      '90.7.23
 *      '91.4.22
 *      '92.5.10,23
 *      '95.6.7
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfont.h"
#include "_hanfont.h"


int loadhgrfont(int id, char *hgrfont)
{
    int handle;

    if (id < 0 || id >= _maxhgrfont || _HGRp != NULL && _HGRp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(hgrfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != HGRNUM * FS16X16)
        return (_errorcode = ERR_WRONGSIZE);

    if (_HGRp == NULL) {
        _HGRp = calloc(_maxhgrfont, sizeof(*_HGRp));
        if (_HGRp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_HGRp[id] == NULL) {
        _HGRp[id] = malloc(HGRNUM * FS16X16);
        if (_HGRp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _HGRp[id], HGRNUM * FS16X16) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changehgrfont(id);
}

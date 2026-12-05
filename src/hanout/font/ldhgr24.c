/*
 *      File LDHGR24.C
 *      Load 12x24 Hangul Graphics Font
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#include <stdlib.h>
#include <fcntl.h>
#include <io.h>
#include <unistd.h>
#include "hanerror.h"
#include "hanfnt24.h"
#include "_hanfont.h"


int loadhgrfont24(int id, char *hgrfont)
{
    int handle;

    if (id < 0 || id >= _maxhgrfont || _HGRp != NULL && _HGRp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(hgrfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != HGRNUM * FS24X24)
        return (_errorcode = ERR_WRONGSIZE);

    if (_HGRp == NULL) {
        _HGRp = calloc(_maxhgrfont, sizeof(*_HGRp));
        if (_HGRp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_HGRp[id] == NULL) {
        _HGRp[id] = malloc(HGRNUM * FS24X24);
        if (_HGRp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _HGRp[id], HGRNUM * FS24X24) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changehgrfont(id);
}

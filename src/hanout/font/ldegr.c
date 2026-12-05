/*
 *      File LDEGR.C
 *      Load English Graphics Font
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


int loadegrfont(int id, char *egrfont)
{
    int handle;

    if (id < 0 || id >= _maxegrfont || _EGRp != NULL && _EGRp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(egrfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != EGRNUM * FS8X16)
        return (_errorcode = ERR_WRONGSIZE);

    if (_EGRp == NULL) {
        _EGRp = calloc(_maxegrfont, sizeof(*_EGRp));
        if (_EGRp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_EGRp[id] == NULL) {
        _EGRp[id] = malloc(EGRNUM * FS8X16);
        if (_EGRp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _EGRp[id], EGRNUM * FS8X16) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changeegrfont(id);
}

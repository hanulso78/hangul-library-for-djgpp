/*
 *      File LDKSS.C
 *      Load KS Special Graphics Font
 *      '93.5.6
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


int loadkssfont(int id, char *kssfont)
{
    int handle;

    if (id < 0 || id >= _maxkssfont || _KSSp != NULL && _KSSp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(kssfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != KSSNUM * FS16X16)
        return (_errorcode = ERR_WRONGSIZE);

    if (_KSSp == NULL) {
        _KSSp = calloc(_maxkssfont, sizeof(*_KSSp));
        if (_KSSp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_KSSp[id] == NULL) {
        _KSSp[id] = malloc(KSSNUM * FS16X16);
        if (_KSSp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _KSSp[id], KSSNUM * FS16X16) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changekssfont(id);
}

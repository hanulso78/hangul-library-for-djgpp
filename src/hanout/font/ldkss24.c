/*
 *      File LDKSS24.C
 *      Load 12x24 KS Special Graphics Font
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


int loadkssfont24(int id, char *kssfont)
{
    int handle;

    if (id < 0 || id >= _maxkssfont || _KSSp != NULL && _KSSp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(kssfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != KSSNUM24 * FS24X24)
        return (_errorcode = ERR_WRONGSIZE);

    if (_KSSp == NULL) {
        _KSSp = calloc(_maxkssfont, sizeof(*_KSSp));
        if (_KSSp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_KSSp[id] == NULL) {
        _KSSp[id] = malloc(KSSNUM24 * FS24X24);
        if (_KSSp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _KSSp[id], KSSNUM24 * FS24X24) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changekssfont(id);
}

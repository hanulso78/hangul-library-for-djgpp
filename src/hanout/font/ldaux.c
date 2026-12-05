/*
 *      File LDAUX.C
 *      Load English Auxiliary Font
 *      '91.4.26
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


int loadauxfont(int id, char *auxfont)
{
    int handle;

    if (id < 0 || id >= _maxauxfont || _AUXp != NULL && _AUXp[id] != NULL)
        return (_errorcode = ERR_OUTOFRANGE);

    handle = _open(auxfont, O_RDONLY | O_BINARY);
    if (handle == ERROR) return (_errorcode = ERR_NOTFOUND);

    if (_checkfontsize && filelength(handle) != AUXNUM * FS8X16)
        return (_errorcode = ERR_WRONGSIZE);

    if (_AUXp == NULL) {
        _AUXp = calloc(_maxauxfont, sizeof(*_AUXp));
        if (_AUXp == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_AUXp[id] == NULL) {
        _AUXp[id] = malloc(AUXNUM * FS8X16);
        if (_AUXp[id] == NULL) return (_errorcode = ERR_OUTOFMEM);
    }

    if (_read(handle, _AUXp[id], AUXNUM * FS8X16) == ERROR)
        return (_errorcode = ERR_READERROR);

    if (_close(handle) == ERROR) return (_errorcode = ERR_READERROR);

    return changeauxfont(id);
}

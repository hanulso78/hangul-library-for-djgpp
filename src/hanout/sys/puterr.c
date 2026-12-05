/*
 *      File PUTERR.C
 *      DJGPP port: put an error message and exit
 */


#include <stdlib.h>
#include <unistd.h>
#include "hanmode.h"
#include "hanout.h"
#include "_hanout.h"

static void _puterr(void);

static const char far *_message;

void far puterr(const char far *message, int status)
{
    _message = message;
    if (_isgraphmode) _hookputerr = _puterr;
    else _puterr();
    exit(status);
}

/* Called directly in text mode, or by closehan after the screen */
/* is back in text mode                                          */

static void _puterr(void)
{
    write(2, _message, strlen(_message));
}

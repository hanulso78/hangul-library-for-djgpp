/*
 *      File HCURSOR.C
 *      Function hremovecursor and hrestartcursor
 *      '95.8.20,25, 9.2,6
 *      Written by Inkeon Lim
 */


#include "hanin.h"
#include "haninp.h"
#include "_hanin.h"


void hremovecursor(void)
{
    if (_lastinput != NULL && _lastinput->isreversed)
        csr_remove(_lastinput);
}

void hrestartcursor(void)
{
    if (_lastinput != NULL) csr_restart(_lastinput);
}

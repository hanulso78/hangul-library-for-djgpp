/*
 *      File CLOSEHAN.C
 *      Close Hangul System
 *      '92.5.15
 *      '93.11.21
 *      '95.3.5
 *      Written by Inkeon Lim
 */


#include "haninit.h"
#include "hanout.h"
#include "_hanout.h"


void (*_hookclosehan)(int when);
void (*_hookputerr)(void);


void closehan(void)
{
    if (!_isgraphmode) return;

    if (_hookclosehan != NULL) _hookclosehan(CLOSEHAN_BEFORE);

    if (_BGIclosehan != NULL) _BGIclosehan();
    else if (_allowmodesetting) hrestorecrtmode();
    else *(bool *)&_isgraphmode = false;

    if (_hookclosehan != NULL) _hookclosehan(CLOSEHAN_AFTER);
    if (_hookputerr != NULL) _hookputerr();
}

/*
 *      File ISWHAT.C
 *      Function iswhat
 *      '91.1.25
 *      '96.1.5
 *      Written by Inkeon Lim
 */


#include <ctype.h>
#include <string.h>

#include "hanget.h"


/** Check type of character(key code) **************************************/

int iswhat(int keycode, const char *user)
{
    byte status = 0x00;

    if (keycode < ' ' || keycode >= 0x100) return IS_CTRL;
    if (keycode >= 0x80) return IS_KOREAN;
    if (isalpha(keycode)) status |= IS_ALPHA;
    if (isdigit(keycode)) status |= IS_DIGIT;
    if (isspace(keycode)) status |= IS_SPACE;
    if (status == 0x00) status |= IS_SPECIAL;
    if (keycode == '+' || keycode == '-') status |= IS_SIGN;
    if (user != NULL && strchr(user, keycode) != NULL) status |= IS_USER;

    return status;
}

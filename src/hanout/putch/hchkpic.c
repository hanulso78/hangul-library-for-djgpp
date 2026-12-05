/*
 *      File HCHKPIC.C
 *      Function hchecknumpicture
 *      '92.1.25
 *      Written by Inkeon Lim
 */


#include <string.h>
#include "hanout.h"


bool _checknumpicture = true;


int hchecknumpicture(const char *string, const char *picture)
{
    bool dot = false;
    int i, piclen, comma = 0;

    piclen = strlen(picture);
    if (!_checknumpicture) return piclen;

    if (picture[0] != '#' && picture[0] != '9') return ERROR;

    for (i = 1; i < piclen; i++) {
        switch (picture[i]) {
        case '.':
            if (picture[i - 1] != '9' || picture[i + 1] != '9')
                return ERROR;
            dot = true;
            break;
        case ',':
            if (picture[i - 1] != '9' || picture[i + 1] != '9' || dot)
                return ERROR;
            comma++;
            break;
        case '#':
        case '9':
            break;
        default:
            return ERROR;
        }
    }

    if (string != NULL && strlen(string) < piclen - comma) return ERROR;
    else return piclen;
}

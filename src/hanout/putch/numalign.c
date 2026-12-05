/*
 *      File NUMALIGN.C
 *      Function _strcpyleftjustify, _numdatalign and _movedot
 *      '92.1.25-26, 2.16
 *      Written by Inkeon Lim
 */


#include <ctype.h>
#include <string.h>
#include "hanout.h"
#include "_hanout.h"


bool _filltailblankzero = true;


int _strcpyleftjustify(char *dest, const char *src, int destlen)
{
    int srcpos, destpos;

    /* Skip head blanks of the source */

    for (srcpos = 0; src[srcpos] == ' '; srcpos++) ;

    /* Copy numeric data, ignoring tail blanks of the source */

    for (destpos = 0; src[srcpos] != ' ' && src[srcpos] && destpos < destlen; )
        dest[destpos++] = src[srcpos++];

    /* If the destination is not enough to store numeric data, return ERROR */

    if (src[srcpos] != ' ' && src[srcpos] && destpos == destlen)
        return ERROR;

    /* Fill the tail of the destination with blanks */

    while (destpos < destlen) dest[destpos++] = ' ';
    dest[destlen] = '\0';

    return NOERROR;
}

int _numdatalign(char *string, const char *picture)
{
    bool dotted;
    char c;
    int pos;
    int srcdotpos, destdotpos, offset;

    /* If an empty field, return */

    for (pos = 0; string[pos] == ' '; pos++) ;
    if (string[pos] == '\0') return NOERROR;
    if (pos > 0) return ERROR;
    /* The parameter string must be left-justified */

    /* Check whether valid numeric data or not */
    /* and get the dot position of the source  */

    c = string[pos];
    srcdotpos = 0;
    if (picture[0] == '#' && (c == '+' || c == '-')) pos++;
    if (string[pos] == '.') return ERROR;
    for (dotted = false; (c = string[pos]) != ' ' && c; pos++)
        if (!dotted && c == '.') srcdotpos = pos, dotted = true;
        else if (!isdigit(c)) return ERROR;
    if (srcdotpos == 0) srcdotpos = pos;

    /* Copy the fractional part */

    destdotpos = strcspn(picture, ".");
    if (srcdotpos > destdotpos) return ERROR;
    offset = strlen(picture + destdotpos);  /* If no dot, offset = 0 */
    pos = destdotpos + offset;

    if (offset > 0) {  /* If dot exists */
        c = _filltailblankzero ? '0' : ' ';
        while (--offset > 0 && string[srcdotpos + offset] == ' ')
            string[destdotpos + offset] = c;
        for (; offset > 0; offset--)
            string[destdotpos + offset] = string[srcdotpos + offset];
        string[destdotpos] = '.';
    }

    /* Copy the integer part */

    if (_movedot(string, picture, srcdotpos, destdotpos) == ERROR)
        return ERROR;

    /* If the integer part is too long, return ERROR */

    if (picture[0] == '#' && isdigit(string[0])) return ERROR;

    return pos;
}

int _movedot(char *string, const char *picture,
             int srcdotpos, int destdotpos)
{
    char c;
    int srcpos, destpos;

    if (srcdotpos == 0 || destdotpos == 0) return NOERROR;
    if (srcdotpos > destdotpos) return ERROR;

    /* Copy the integer part of the numeric data */

    for (srcpos = srcdotpos - 1, destpos = destdotpos - 1; srcpos >= 0; ) {
        if (string[srcpos] == ',') srcpos--;
        if (picture[destpos] == ',') string[destpos--] = ',';

        if (srcpos > destpos) return ERROR;

        string[destpos--] = string[srcpos--];

        c = string[srcpos];
        if (c == ' ' || c == '+' || c == '-') {
            string[destpos--] = c;
            break;
        }
    }

    /* Clear the moved portion */

    while (destpos >= 0) string[destpos--] = ' ';

    return NOERROR;
}

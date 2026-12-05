/* File HELLO24.C: 24 Size Font Version */

#include "hanfntsg.h"
#include "hanlib.h"

DEFCHARSIZE(OVERWRITE24, PUTCH24_FSG)

void main(void)
{
    inithanlib(FIXRESMODE, HANDETECT, FSG24_HGSM, FSG24_ENSS);

    hsettextjustify(CENTER_TEXT);
    hputspxy(hgetmaxpx() / 2, (hgetmaxpy() - hgetlinespace()) / 2,
             "¸a, Ðe‹i· ­A‰¡...");

    pause();
}

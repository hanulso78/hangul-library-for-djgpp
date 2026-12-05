/* File EX_DETEC.C: Autodetect HGC/EGA/VGA */

#include <stdio.h>

#include "handetec.h"

void main(void)
{
    int driver;

    printf("Hercules: %s\n", _detecthgc() ? "Attached" : "Not attached");

    driver = _detectgraph();

    printf("EGA/VGA:  ");
    if (driver != ERROR && driver != HERCMONO) {
        printf("Attached (");

        switch (driver) {
        case EGA:
            printf("EGA");
            break;
        case EGA64:
            printf("EGA with 64Kbytes");
            break;
        case EGAMONO:
            printf("EGA Mono");
            break;
        case VGA:
            printf("VGA");
            break;
        }

        printf(")\n");
    } else printf("Not attached\n");
}

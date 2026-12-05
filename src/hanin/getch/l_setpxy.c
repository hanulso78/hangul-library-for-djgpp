/*
 *      File L_SETPXY.C
 *      Function line_setpxy0
 *      '96.3.18-21,30-31
 *      Written by Inkeon Lim
 */


#include "haninp.h"


void line_setpxy0(line_t *line, int px0, int py0)
{
    /* Set(move) the origin */

    line->px0 = px0;
    line->py0 = py0;

    /* Reset cursor blinking */

    csr_reset(&line->input);
}

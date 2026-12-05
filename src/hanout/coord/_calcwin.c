/*
 *      File _CALCWIN.C
 *      Function _calcwin
 *      '91.12.29
 *      '92.5.24
 *      '93.1.5
 *      '96.1.8,16
 *      Written by Inkeon Lim
 */


#include "_hanout.h"


void _calcwin(int xcoord, int ycoord, wincoord_t *win, window_t *CW)
{
    if (xcoord >= 0 || CW->vcoord) {
        win->left = CW->left;
        win->right = CW->right;
        win->width = CW->width;
    } else {
        win->left = _FW->left;
        win->right = _FW->right;
        win->width = _FW->width;
    }
    if (ycoord >= 0 || CW->vcoord) {
        win->top = CW->top;
        win->bottom = CW->bottom;
        win->height = CW->height;
    } else {
        win->top = _FW->top;
        win->bottom = _FW->bottom;
        win->height = _FW->height;
    }
}

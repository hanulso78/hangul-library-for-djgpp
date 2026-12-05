/* File EX_VCORD.C: An Example of Virtual Coordinates */

#include "ascii.h"
#include "extkey.h"
#include "hanclip.h"
#include "hanlib.h"
#include "hanmeq.h"
#include "hanmou.h"

void testvcoord(void)
{
    int c, i;
    int px = hgetpwidth() / 2, py = hgetpheight() / 2;
    mouevnque_t *mouevn;
    static struct {
        bool x;
        int key, delta;
    } moveinfo[] = {
        {true, LEFTARROW, -10}, {true, RIGHTARROW, +10},
        {false, UPARROW, -10}, {false, DOWNARROW, +10},
        {true, CTRL_LEFT, -1}, {true, CTRL_RIGHT, +1},
        {false, CTRL_UP, -1}, {false, CTRL_DOWN, +1},
    };

    /* Move the mouse cursor to the center */

    mou_moveto(hgetapwidth() / 2, hgetapheight() / 2);
    hsolidbarpxy(px - 22, py - 22, -44, -44, HCOLOR((px + py) % 14 + 2));

    /* Main loop */

    for (; ; ) {

        /* Get a event from the mouse and the keyboard */

        c = getkey();
        mouevn = meq_getevn();
        if (mouevn != NULL) {
            px = meq_getpx(mouevn);
            py = meq_getpy(mouevn);
        }

        /* Check the event */

        if (c == ESC) break;
        if (c == NUL && mouevn == NULL) continue;

        if (c != NUL)
            for (i = 0; i < sizeof(moveinfo) / sizeof(*moveinfo); i++)
                if (moveinfo[i].key == c) {
                    if (moveinfo[i].x) px += moveinfo[i].delta;
                    else py += moveinfo[i].delta;
                    i = -1;
                    break;
                }
        if (i != -1 && (mouevn == NULL || !meq_isldragevn(mouevn)))
            continue;

        /* Draw a small box */

        hsolidbarpxy(px - 22, py - 22, -44, -44, HCOLOR((px + py) % 14 + 2));

        /* Output the current coordinates */

        hprintfxy(1, hgetmaxy(), "ˆa¬w¹ÁÎa [%+4d,%+4d]", px, py);
    }
}

void main(void)
{
    int i;

    /* Intialize the library and the mouse */

    inithanlib(STDMODE, HANDETECT, DEFHANFONT, DEFENGFONT);
    for (i = 0; i <= MAXCOLORS; i++)
        hsetcolormap(i, (hgetmaxcolor() == MAXCOLORS) ? i : i / 2 % 2);

    meq_init(MOU_ARROW);

    /* Turn clipping on                                         */
    /* and set the clipping window to the current output window */

    hsetclip(true);
    hsetcurclipwin(_CW);

    /* Write key usage */

    hprintf("¶E½¢¤áËei‹¡:  ¬w¸a ·¡•·\n");
    hprintf("<ÑÁ¬iÎa>:      10¸ñ³¢ ¬w¸a ·¡•·\n");
    hprintf("<Ctrl-ÑÁ¬iÎa>: 1¸ñ³¢ ¬w¸a ·¡•·\n");
    hprintf("<ESC>:         ¹·ža\n");

    /* Define and clear a output window */

    hrectangle(hgetapwidth() / 5 - 1, hgetapheight() / 5 - 1,
               hgetapwidth() * 4 / 5 + 1, hgetapheight() * 4 / 5 + 1, HWHITE);
    hwindowpxy(hgetapwidth() / 5, hgetapheight() / 5,
               hgetapwidth() * 4 / 5, hgetapheight() * 4 / 5);
    hrectangle(0, 0, -hgetpwidth(), -hgetpheight(), HLIGHTRED);
    hsetbkcolor(HBLUE);
    hclrscr();

    /* Turn virtual coordinates on */

    hsetvcoord(true);

    /* Show the mouse cursor */

    mou_show();

    /* Test virtual coordinates */

    testvcoord();
}

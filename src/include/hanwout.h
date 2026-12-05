/*
 *      File HANWOUT.H
 *      A Header for Windowed Output Functions
 *      '92.4.24-25, 5.3,24
 *      '93.5.6, 7.13, 8.4
 *      '95.5.16,29
 *      Written by Inkeon Lim
 */


#ifndef _HANWOUT_H_
#define _HANWOUT_H_

#ifndef _HANPUT_H_
    #include "hanput.h"
#endif


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Output characters to the specified window */

int  wprintf(window_t *win, const byte *format, ...);
int  wprintfxy(window_t *win, int x, int y, const byte *format, ...);
int  wprintfpxy(window_t *win, int px, int py, const byte *format, ...);
void wputs(window_t *win, const byte *s);
void wputsxy(window_t *win, int x, int y, const byte *s);
void wputspxy(window_t *win, int px, int py, const byte *s);
void wputsnxy(window_t *win, int x, int y, size_t n, const byte *s);
void wputsnpxy(window_t *win, int px, int py, size_t n, const byte *s);

void weputs(window_t *win, const byte *s);
void weputsxy(window_t *win, int x, int y, const byte *s);
void weputspxy(window_t *win, int px, int py, const byte *s);

int wputch(window_t *win, int c);
int weputch(window_t *win, int c);

/* Set the current attribute */

void wsetbold(window_t *win, int flag);
void wsetoutline(window_t *win, int flag);
void wsetthreed(window_t *win, int flag);
void wsetfaint(window_t *win, int flag);
void wsetshadow(window_t *win, int flag);
void wsetunder(window_t *win, int flag);
void wsetframe(window_t *win, int flag);
void wsetblock(window_t *win, int flag);
void wsetreverse(window_t *win, int flag);

/* Set to the normal attribute */

void wnormattr(window_t *win);

/* Query the current attribute */

bool wisbold(window_t *win);
bool wisoutline(window_t *win);
bool wisthreed(window_t *win);
bool wisfaint(window_t *win);
bool wisshadow(window_t *win);
bool wisunder(window_t *win);
bool wisframe(window_t *win);
bool wisblock(window_t *win);
bool wisreverse(window_t *win);

/* Allow autoscroll when scroll needed */

void wallowautoscroll(window_t *win, bool allow);

/* Manipulate the specified window */

void wclrscr(window_t *win);
void wscroll(window_t *win);
void wbackscroll(window_t *win);

/* Set Hangul/graphics coordinates in the specified window */

void wgotoxy(window_t *win, int wx, int wy);
void wgotopxy(window_t *win, int wpx, int wpy);

/* Set text justification */

void wsettextjustify(window_t *win, int horiz);

/* Set tab size */

void wsettabsize(window_t *win, int tabsize);

/* Set output mode and putch functions */

void wsetoutputmode(window_t *win, putfont_t *mode);
void wsetputch(window_t *win, putch_t *putch);

/* Register HAN/ENG/AUX/HGR/EGR/KSS fonts respectively */

void wregisterhanfont(window_t *win, hanfont_t hanfont);
void wregisterengfont(window_t *win, engfont_t engfont);
void wregisterauxfont(window_t *win, auxfont_t auxfont);
void wregisterhgrfont(window_t *win, hgrfont_t hgrfont);
void wregisteregrfont(window_t *win, egrfont_t egrfont);
void wregisterkssfont(window_t *win, kssfont_t kssfont);

/* Get HAN/ENG/AUX/HGR/EGR fonts respectively */

hanfont_t wgethanfont(window_t *win);
engfont_t wgetengfont(window_t *win);
auxfont_t wgetauxfont(window_t *win);
hgrfont_t wgethgrfont(window_t *win);
egrfont_t wgetegrfont(window_t *win);
kssfont_t wgetkssfont(window_t *win);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Set the current foreground and background colors */

#define wsetcolor(win, color)   ((win)->forecolor = (color))
#define wsetbkcolor(win, color) ((win)->backcolor = (color))

/* Get the current foreground and background colors */

#define wgetcolor(win)   ((win)->forecolor)
#define wgetbkcolor(win) ((win)->backcolor)

#endif

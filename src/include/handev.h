/*
 *      File HANDEV.H
 *      Devices
 *      '91.2.13, 7.12, 11.16
 *      '92.2.5, 5.3,22, 12.22
 *      '95.6.6
 *      Written by Inkeon Lim
 */


#ifndef _HANDEV_H_
#define _HANDEV_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Devices ****************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Note: All px and py are absolute graphics coordinates */

void far CGA_hbackscroll(int px, int py, int width, int height, int line);
void far HGC_hbackscroll(int px, int py, int width, int height, int line);
void far EGA_hbackscroll(int px, int py, int width, int height, int line);
void far V32_hbackscroll(int px, int py, int width, int height, int line);
void far XMD_hbackscroll(int px, int py, int width, int height, int line);
void far E1K_hbackscroll(int px, int py, int width, int height, int line);
void far VGA_hbackscroll(int px, int py, int width, int height, int line);
void far HIC_hbackscroll(int px, int py, int width, int height, int line);
void far TRC_hbackscroll(int px, int py, int width, int height, int line);
void far XTR_hbackscroll(int px, int py, int width, int height, int line);

void far CGA_hclrscr(int px, int py, int width, int height, int color);
void far HGC_hclrscr(int px, int py, int width, int height, int color);
void far EGA_hclrscr(int px, int py, int width, int height, int color);
void far V32_hclrscr(int px, int py, int width, int height, int color);
void far XMD_hclrscr(int px, int py, int width, int height, int color);
void far E1K_hclrscr(int px, int py, int width, int height, int color);
void far VGA_hclrscr(int px, int py, int width, int height, int color);
void far HIC_hclrscr(int px, int py, int width, int height, int color);
void far TRC_hclrscr(int px, int py, int width, int height, int color);
void far XTR_hclrscr(int px, int py, int width, int height, int color);

void far CGA_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far HGC_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far EGA_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far V32_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far XMD_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far E1K_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far VGA_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far HIC_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far TRC_hgetimage(int px, int py, int width, int height,
                       void far *destin);
void far XTR_hgetimage(int px, int py, int width, int height,
                       void far *destin);

int far CGA_hgetpixel(int px, int py);
int far HGC_hgetpixel(int px, int py);
int far EGA_hgetpixel(int px, int py);
int far V32_hgetpixel(int px, int py);
int far XMD_hgetpixel(int px, int py);
int far E1K_hgetpixel(int px, int py);
int far VGA_hgetpixel(int px, int py);
int far HIC_hgetpixel(int px, int py);
int far TRC_hgetpixel(int px, int py);
int far XTR_hgetpixel(int px, int py);

void far CGA_hhline(int px, int py, int length, int color);
void far HGC_hhline(int px, int py, int length, int color);
void far EGA_hhline(int px, int py, int length, int color);
void far V32_hhline(int px, int py, int length, int color);
void far XMD_hhline(int px, int py, int length, int color);
void far E1K_hhline(int px, int py, int length, int color);
void far VGA_hhline(int px, int py, int length, int color);
void far HIC_hhline(int px, int py, int length, int color);
void far TRC_hhline(int px, int py, int length, int color);
void far XTR_hhline(int px, int py, int length, int color);

void far CGA_hloadregs(void);
void far HGC_hloadregs(void);
void far EGA_hloadregs(void);
void far V32_hloadregs(void);
void far XMD_hloadregs(void);
void far E1K_hloadregs(void);
void far VGA_hloadregs(void);
void far HIC_hloadregs(void);
void far TRC_hloadregs(void);
void far XTR_hloadregs(void);

void far CGA_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far HGC_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far EGA_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far V32_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far XMD_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far E1K_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far VGA_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far HIC_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far TRC_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);
void far XTR_hputfont8x16(int px, int py, void far *font,
                          int forecolor, int backcolor);

void far CGA_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HGC_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far EGA_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far V32_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XMD_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far E1K_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far VGA_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HIC_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far TRC_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XTR_hputfont16x16(int px, int py, void far *font,
                           int forecolor, int backcolor);

void far CGA_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HGC_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far EGA_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far V32_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XMD_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far E1K_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far VGA_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HIC_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far TRC_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XTR_hputfont12x24(int px, int py, void far *font,
                           int forecolor, int backcolor);

void far CGA_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HGC_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far EGA_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far V32_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XMD_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far E1K_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far VGA_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far HIC_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far TRC_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);
void far XTR_hputfont24x24(int px, int py, void far *font,
                           int forecolor, int backcolor);

void far CGA_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far HGC_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far EGA_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far V32_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far XMD_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far E1K_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far VGA_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far HIC_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far TRC_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);
void far XTR_hputfont8nx16m(int px, int py, void far *font, int forecolor,
                            int backcolor, int xmag, int ymag);

void far CGA_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far HGC_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far EGA_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far V32_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far XMD_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far E1K_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far VGA_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far HIC_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far TRC_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);
void far XTR_hputfont16nx16m(int px, int py, void far *font, int forecolor,
                             int backcolor, int xmag, int ymag);

void far CGA_hputimage(int px, int py, int width, int height,
                       void far *source);
void far HGC_hputimage(int px, int py, int width, int height,
                       void far *source);
void far EGA_hputimage(int px, int py, int width, int height,
                       void far *source);
void far V32_hputimage(int px, int py, int width, int height,
                       void far *source);
void far XMD_hputimage(int px, int py, int width, int height,
                       void far *source);
void far E1K_hputimage(int px, int py, int width, int height,
                       void far *source);
void far VGA_hputimage(int px, int py, int width, int height,
                       void far *source);
void far HIC_hputimage(int px, int py, int width, int height,
                       void far *source);
void far TRC_hputimage(int px, int py, int width, int height,
                       void far *source);
void far XTR_hputimage(int px, int py, int width, int height,
                       void far *source);

void far CGA_hputORfont8x16(int px, int py, void far *font, int color);
void far HGC_hputORfont8x16(int px, int py, void far *font, int color);
void far EGA_hputORfont8x16(int px, int py, void far *font, int color);
void far V32_hputORfont8x16(int px, int py, void far *font, int color);
void far XMD_hputORfont8x16(int px, int py, void far *font, int color);
void far E1K_hputORfont8x16(int px, int py, void far *font, int color);
void far VGA_hputORfont8x16(int px, int py, void far *font, int color);
void far HIC_hputORfont8x16(int px, int py, void far *font, int color);
void far TRC_hputORfont8x16(int px, int py, void far *font, int color);
void far XTR_hputORfont8x16(int px, int py, void far *font, int color);

void far CGA_hputORfont16x16(int px, int py, void far *font, int color);
void far HGC_hputORfont16x16(int px, int py, void far *font, int color);
void far EGA_hputORfont16x16(int px, int py, void far *font, int color);
void far V32_hputORfont16x16(int px, int py, void far *font, int color);
void far XMD_hputORfont16x16(int px, int py, void far *font, int color);
void far E1K_hputORfont16x16(int px, int py, void far *font, int color);
void far VGA_hputORfont16x16(int px, int py, void far *font, int color);
void far HIC_hputORfont16x16(int px, int py, void far *font, int color);
void far TRC_hputORfont16x16(int px, int py, void far *font, int color);
void far XTR_hputORfont16x16(int px, int py, void far *font, int color);

void far CGA_hputORfont12x24(int px, int py, void far *font, int color);
void far HGC_hputORfont12x24(int px, int py, void far *font, int color);
void far EGA_hputORfont12x24(int px, int py, void far *font, int color);
void far V32_hputORfont12x24(int px, int py, void far *font, int color);
void far XMD_hputORfont12x24(int px, int py, void far *font, int color);
void far E1K_hputORfont12x24(int px, int py, void far *font, int color);
void far VGA_hputORfont12x24(int px, int py, void far *font, int color);
void far HIC_hputORfont12x24(int px, int py, void far *font, int color);
void far TRC_hputORfont12x24(int px, int py, void far *font, int color);
void far XTR_hputORfont12x24(int px, int py, void far *font, int color);

void far CGA_hputORfont24x24(int px, int py, void far *font, int color);
void far HGC_hputORfont24x24(int px, int py, void far *font, int color);
void far EGA_hputORfont24x24(int px, int py, void far *font, int color);
void far V32_hputORfont24x24(int px, int py, void far *font, int color);
void far XMD_hputORfont24x24(int px, int py, void far *font, int color);
void far E1K_hputORfont24x24(int px, int py, void far *font, int color);
void far VGA_hputORfont24x24(int px, int py, void far *font, int color);
void far HIC_hputORfont24x24(int px, int py, void far *font, int color);
void far TRC_hputORfont24x24(int px, int py, void far *font, int color);
void far XTR_hputORfont24x24(int px, int py, void far *font, int color);

void far CGA_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far HGC_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far EGA_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far V32_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far XMD_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far E1K_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far VGA_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far HIC_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far TRC_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);
void far XTR_hputORfont8nx16m(int px, int py, void far *font, int color,
                              int _color, int xmag, int ymag);

void far CGA_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far HGC_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far EGA_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far V32_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far XMD_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far E1K_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far VGA_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far HIC_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far TRC_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);
void far XTR_hputORfont16nx16m(int px, int py, void far *font, int color,
                               int _color, int xmag, int ymag);

void far CGA_hputpixel(int px, int py, int color);
void far HGC_hputpixel(int px, int py, int color);
void far EGA_hputpixel(int px, int py, int color);
void far V32_hputpixel(int px, int py, int color);
void far XMD_hputpixel(int px, int py, int color);
void far E1K_hputpixel(int px, int py, int color);
void far VGA_hputpixel(int px, int py, int color);
void far HIC_hputpixel(int px, int py, int color);
void far TRC_hputpixel(int px, int py, int color);
void far XTR_hputpixel(int px, int py, int color);

void far CGA_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far HGC_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far EGA_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far V32_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far XMD_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far E1K_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far VGA_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far HIC_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far TRC_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);
void far XTR_hputsprite(int px, int py, int width, int height,
                        void far *shape, void far *bitmask);

void far CGA_hsaveregs(void);
void far HGC_hsaveregs(void);
void far EGA_hsaveregs(void);
void far V32_hsaveregs(void);
void far XMD_hsaveregs(void);
void far E1K_hsaveregs(void);
void far VGA_hsaveregs(void);
void far HIC_hsaveregs(void);
void far TRC_hsaveregs(void);
void far XTR_hsaveregs(void);

void far CGA_hscroll(int px, int py, int width, int height, int line);
void far HGC_hscroll(int px, int py, int width, int height, int line);
void far EGA_hscroll(int px, int py, int width, int height, int line);
void far V32_hscroll(int px, int py, int width, int height, int line);
void far XMD_hscroll(int px, int py, int width, int height, int line);
void far E1K_hscroll(int px, int py, int width, int height, int line);
void far VGA_hscroll(int px, int py, int width, int height, int line);
void far HIC_hscroll(int px, int py, int width, int height, int line);
void far TRC_hscroll(int px, int py, int width, int height, int line);
void far XTR_hscroll(int px, int py, int width, int height, int line);

void far CGA_hvline(int px, int py, int length, int color);
void far HGC_hvline(int px, int py, int length, int color);
void far EGA_hvline(int px, int py, int length, int color);
void far V32_hvline(int px, int py, int length, int color);
void far XMD_hvline(int px, int py, int length, int color);
void far E1K_hvline(int px, int py, int length, int color);
void far VGA_hvline(int px, int py, int length, int color);
void far HIC_hvline(int px, int py, int length, int color);
void far TRC_hvline(int px, int py, int length, int color);
void far XTR_hvline(int px, int py, int length, int color);

#ifdef __cplusplus
}
#endif

#endif

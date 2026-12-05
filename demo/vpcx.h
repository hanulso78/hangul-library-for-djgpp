/*
 *      File HANPCX.H
 *      A Header for the 16/256 Color PCX Library
 *      '94.1.25-30
 *      '96.3.17-18
 *      Written by Inkeon Lim
 */


#ifndef _HANPCX_H_
#define _HANPCX_H_

#ifndef FILE
    #include <stdio.h>
#endif

#ifndef _HANCOLOR_H_
    #include "hancolor.h"
#endif


/** Type definitions *******************************************************/

typedef struct {
    byte manufacturer;
    byte version;
    byte encoding;
    byte bits_per_pixel;
    int xmin, ymin;
    int xmax, ymax;
    int hres;
    int vres;
    byte colormap[48];
    byte reserved;
    byte nplanes;
    int bytes_per_line;  /* May be even despite the actual value is odd */
    int palette_info;
    byte filler[58];
} pcxheader_t;

typedef struct {
    byte far *band;   /* Band buffer to store image                    */
    byte far *line;   /* Line buffer to decode a line                  */
    byte far *extra;  /* Extra buffer to decode a 16 color packed line */
} pcxbuf_t;

typedef struct {
    bool ispcx;                 /* Is PCX file?                             */
    bool isplanar, ispacked;    /* Is planar or packed pixel?               */
    bool ispalette;             /* Is palette available?                    */
    int bpp;                    /* Bits per pixel                           */
    int ncolors;                /* Number of colors                         */
    int xsize, ysize;           /* Size of picture                          */
    int bytewidth;              /* Byte width of picture                    */
    int bpl;                    /* Bytes per scan line per plane for buffer */
    int totalbytes;             /* Total bytes per scan line for buffer     */
    rgbpalette_t palette[256];  /* RGB palette                              */
    pcxbuf_t *buf;              /* Buffers                                  */
    FILE *fp;
} pcxinfo_t;

typedef enum {
    ERR_PCX_ERROR         = -1000,
    ERR_PCX_NOTFOUND      = -1001,
    ERR_PCX_READERROR     = -1002,
    ERR_PCX_INVALIDFILE   = -1003,
    ERR_PCX_OUTOFMEM      = -1004,
    ERR_PCX_INVALIDCOLOR  = -1005,
    ERR_PCX_INVALIDFORMAT = -1006,
    ERR_PCX_UNEXPECTEDEOF = -1007,
    ERR_PCX_DECODINGERROR = -1008,
} pcxerror_t;


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Read 16 color PCX files */

int  pcx16_openfile(pcxinfo_t *pcxinfo, char *filename);
int  pcx16_readfile(const pcxinfo_t *pcxinfo, int px, int py);
void pcx16_setcolormap(const pcxinfo_t *pcxinfo);

/* Read 256 color PCX files */

int  pcx256_openfile(pcxinfo_t *pcxinfo, char *filename);
int  pcx256_readfile(const pcxinfo_t *pcxinfo, int px, int py);
void pcx256_setcolormap(const pcxinfo_t *pcxinfo);

/* Check/close PCX files */

int pcx_checkfile(pcxinfo_t *pcxinfo, char *filename);
int pcx__openfile(pcxinfo_t *pcxinfo, char *filename);
int pcx_closefile(pcxinfo_t *pcxinfo);

/* Color manipulation */

int pcx_getwhite(const pcxinfo_t *pcxinfo);
int pcx_getblack(const pcxinfo_t *pcxinfo);

/* PCX error handling */

char *pcx_geterrormsg(int errcode);

#ifdef __cplusplus
}
#endif


/** External variable ******************************************************/

extern int _pcxbandwidth;

#endif

/*
 *      File HANFDEF.H
 *      A Header for Definitions for Fonts
 *      '90.7.25-8.3
 *      '91.4.22,26, 7.10, 11.16
 *      '92.2.5, 4.23, 5.13,22-23
 *      '93.5.6
 *      '95.4.29, 5.16,18,29, 6.3-4,9
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#ifndef _HANFDEF_H_
#define _HANFDEF_H_

#ifndef _CHKVER_H_
    #include "chkver.h"
#endif

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constants ********************************************************/

/* Parameters to loadhanfont... */

#define HINFO10X4X4 (&_hinfo10x4x4)
#define HINFO8X4X4  (&_hinfo8x4x4)
#define HINFO7X2X3  (&_hinfo7x2x3)
#define HINFO7X2X2  (&_hinfo7x2x2)
#define HINFO5X2X2  (&_hinfo5x2x2)
#define HINFO4X1X2  (&_hinfo4x1x2)
#define HINFO2X1X3  (&_hinfo2x1x3)
#define HINFO2X1X2  (&_hinfo2x1x2)
#define HINFO1X1X3  (&_hinfo1x1x3)
#define HINFO1X2X1  (&_hinfo1x2x1)

/* The number of characters */

#define ENGNUM   128
#define AUXNUM    94
#define HGRNUM   128
#define EGRNUM   128
#define KSSNUM   ((unsigned)1128)
#define KSSNUM24 ((unsigned)846)

/* Byte size of a font */

#define FS8X16  16  /*  8x16 bitmap font */
#define FS16X16 32  /* 16x16 bitmap font */
#define FS12X24 48  /* 12x24 bitmap font */
#define FS24X24 72  /* 24x24 bitmap font */

#define INITIALNUM 19
#define MEDIALNUM  21
#define FINALNUM   27


/** Type definition ********************************************************/

typedef struct {
    byte initial, medial, final;
    fontindex_t fontindex;
} haninfo_t;

typedef const byte fontindextbl_t[3][2][MAXFONTINDEX + 1];


/** External variables *****************************************************/

/* The default Hangul and English fonts, set by inithan function */

extern hanfont_t _defhanfont;
extern engfont_t _defengfont;

/* Hangul font index tables */

extern fontindextbl_t _fontindex10x4x4;  /* Total 18 set */
extern fontindextbl_t _fontindex8x4x4;   /* Total 16 set */
extern fontindextbl_t _fontindex7x2x3;   /* Total 12 set */
extern fontindextbl_t _fontindex7x2x2;   /* Total 11 set */
extern fontindextbl_t _fontindex5x2x2;   /* Total  9 set */
extern fontindextbl_t _fontindex4x1x2;   /* Total  7 set */
extern fontindextbl_t _fontindex2x1x3;   /* Total  6 set */
extern fontindextbl_t _fontindex2x1x2;   /* Total  5 set */
extern fontindextbl_t _fontindex1x1x3;   /* Total  5 set */
extern fontindextbl_t _fontindex1x2x1;   /* Total  4 set */

/* Informations on Hangul fonts */

extern haninfo_t _hinfo10x4x4;
extern haninfo_t _hinfo8x4x4;
extern haninfo_t _hinfo7x2x3;
extern haninfo_t _hinfo7x2x2;
extern haninfo_t _hinfo5x2x2;
extern haninfo_t _hinfo4x1x2;
extern haninfo_t _hinfo2x1x3;
extern haninfo_t _hinfo2x1x2;
extern haninfo_t _hinfo1x1x3;
extern haninfo_t _hinfo1x2x1;

/* If false, the size of font files are not checked                   */
/* Otherwise true, size of font files are always checked when loading */
/* The default is true                                                */

extern bool _checkfontsize;

#endif

/*
 *      File _HANFONT.H
 *      A Kernel for Hangul Font Library
 *      '90.7.25-8.3
 *      '91.4.22,26, 7.10, 11.16
 *      '92.2.5, 5.10,23
 *      '95.5.29-31, 6.7
 *      Written by Inkeon Lim
 */


#ifndef _HANFONT_KERN_
#define _HANFONT_KERN_

#ifndef _HANTYPES_H_
    #include "hantypes.h"
#endif


/** Macro constants ********************************************************/

#define NF 255  /* No font */

#define DEFAULT_MAXHANFONT 8
#define DEFAULT_MAXENGFONT 8
#define DEFAULT_MAXAUXFONT 4
#define DEFAULT_MAXHGRFONT 4
#define DEFAULT_MAXEGRFONT 4
#define DEFAULT_MAXKSSFONT 4

#define DEFAULT_MAXSTOREHANFONT 8
#define DEFAULT_MAXSTOREENGFONT 8
#define DEFAULT_MAXSTOREAUXFONT 4
#define DEFAULT_MAXSTOREHGRFONT 4
#define DEFAULT_MAXSTOREEGRFONT 4
#define DEFAULT_MAXSTOREKSSFONT 4

/* Constants for Segment Format */

#define MAXHANCHARS 32

#define SEGHEADERSIZE 0x80

#define CODE_UNKNOWN    0x00
#define CODE_CONTIGUOUS 0x10
#define CODE_SPARSE     0x11
#define CODE_HANCOMB    0x12
#define CODE_HANOLD     0x13


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void _hputhanja(byte hanjafont[], int hanjapos, int hanjasize);

#ifdef __cplusplus
}
#endif


/** Type definition ********************************************************/

typedef struct {
    long ByteSize;
    short Code;
    word StartCode;
    word EndCode;
    short nChars;
    short emSize;
    short Xposition;
    short Yposition;
    short Xsize;
    short Ysize;
} __attribute__((packed)) segheader_t;

typedef struct {
    short ByteSize;
    short TableID;
    byte NChars[4];
    short NFonts[3][MAXHANCHARS];
    byte NGroup[4];
    byte GroupTbl[3][MAXHANCHARS];
    byte CompTbl[1];  /* Size of CompTbl is dummy */
} __attribute__((packed)) comptbl_t;


/** External variables *****************************************************/

extern hanfontinfo_t *_HANp;

extern void **_ENGp;
extern void **_AUXp;
extern void **_HGRp;
extern void **_EGRp;
extern void **_KSSp;
extern void **_USRp;

extern int _hanjahandle;
extern int _hanjaheadersize;

#endif

/*
 *      File HANTYPES.H
 *      Types Used in Hangul Lib
 *      '92.5.10,13,22-24
 *      '93.1.5, 7.20
 *      '95.4.29, 6.5-7
 *      '96.1.8
 *      Written by Inkeon Lim
 */


#ifndef _HANTYPES_H_
#define _HANTYPES_H_

#ifndef _TYPEDEFS_H_
    #include "typedefs.h"
#endif


/** Macro constant *********************************************************/

#define MAXFONTINDEX 21


/** Type definitions *******************************************************/

/* The kind of codes */

typedef enum {
    CODEKIND_NOCODE, CODEKIND_HANGUL, CODEKIND_HANJA,
    CODEKIND_SPECIAL, CODEKIND_TGSPECIAL,
} codekind_t;

/* Hangul index */

typedef struct {
    byte initial;
    byte medial;
    byte final;
} han_t;

/* Code index */

typedef struct {
    codekind_t kind;
    byte code1, code2;  /* Raw code            */
    han_t han;          /* CODEKIND_HANGUL     */
    int index;          /* Other CODEKIND_...s */
} codeidx_t;

/* Font types */

typedef void far *linkedin_font_t;

typedef const byte (far *fontindex_t)[2][MAXFONTINDEX + 1];

typedef struct {
    linkedin_font_t header;
    linkedin_font_t body;
    fontindex_t fontindex;
    byte initial, medial, final;
} hanfontinfo_t;

typedef hanfontinfo_t *hanfont_t;
typedef linkedin_font_t engfont_t;
typedef linkedin_font_t auxfont_t;
typedef linkedin_font_t hgrfont_t;
typedef linkedin_font_t egrfont_t;
typedef linkedin_font_t kssfont_t;
typedef linkedin_font_t usrfont_t;
typedef linkedin_font_t hjafont_t;

/* Attribute types */

typedef struct {
    void (*bold)(void far *fontbuf);
    void (*outline)(void far *fontbuf);
    void (*threed)(void far *fontbuf);
    void (*faint)(void far *fontbuf);
    void (*shadow)(void far *fontbuf);
    void (*under)(void far *fontbuf);
    void (*frame)(void far *fontbuf);
    void (*block)(void far *fontbuf);
    void (*reverse)(void far *fontbuf);
} attrfuncp_t;

/* Output window structure */

typedef struct {

    /* Coordinates */

    int left, top, right, bottom;
    int width, height;
    int charspace, linespace;

    /* Cursor */

    int apx, apy;

    /* Colors */

    int forecolor, backcolor;

    /* Virtual Coordinates */

    shortbool vcoord;
    shortbool reserved1;

    /* Attributes */

    shortbool isnormattr;
    shortbool lastattr;
    attrfuncp_t hanattr;
    attrfuncp_t engattr;

    /* Enlarge */

    int xmag, ymag;

    /* Fonts */

    hanfont_t HAN;  /* Hangul font            */
    engfont_t ENG;  /* English font           */
    auxfont_t AUX;  /* English auxiliary font */
    hgrfont_t HGR;  /* Hangul graphics font   */
    egrfont_t EGR;  /* English graphics font  */
    kssfont_t KSS;  /* KS special font        */
    usrfont_t USR;  /* User font              */
    hjafont_t HJA;  /* Hanja font             */
    void *reserved2;

    /* Pointers to functions which make font images */

    int (*hputchapxy)(codeidx_t *codeidx, int apx, int apy);
    int (*eputchapxy)(byte c, int apx, int apy);

    /* Pointers to low level output functions */

    void (far **hputfont)(int px, int py, void far *font, int forecolor,
                          int backcolor, int xmag, int ymag);
    void (far **eputfont)(int px, int py, void far *font, int forecolor,
                          int backcolor, int xmag, int ymag);

    /* Pointer to autoscroll function */

    void (*autoscroll)(void);

    /* Other options */

    int tabsize;
    int textjustify;

    /* Internal use */

    byte hputchbuf;

} window_t;

typedef struct {
    int left, top, right, bottom;
    int width, height;
} wincoord_t;

#endif

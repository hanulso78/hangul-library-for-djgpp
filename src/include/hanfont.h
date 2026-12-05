/*
 *      File HANFONT.H
 *      A Header for Hangul Font Library
 *      '90.7.25-8.3
 *      '91.4.22,26, 7.10, 11.16
 *      '92.2.5, 4.23, 5.13,22-23
 *      '93.5.6
 *      '95.4.29, 5.16,18,29, 6.3-7
 *      Written by Inkeon Lim
 */


#ifndef _HANFONT_H_
#define _HANFONT_H_

#ifndef _HANFDEF_H_
    #include "hanfdef.h"
#endif


/** Macro constants ********************************************************/

/* Parameters to registerhanfont */

#define FNT16_HAN10MD1  (&_han10md1)
#define FNT16_HAN8MD1   (&_han8md1)
#define FNT16_HAN8MD2   (&_han8md2)
#define FNT16_HAN8GD1   (&_han8gd1)
#define FNT16_HAN8GS1   (&_han8gs1)
#define FNT16_HAN8GD2   (&_han8gd2)
#define FNT16_HAN8GS2   (&_han8gs1)
#define FNT16_HAN8GD3   (&_han8gd3)
#define FNT16_HAN412GS1 (&_han412gs1)
#define FNT16_HAN213GD1 (&_han213gd1)
#define FNT16_HAN212MD1 (&_han212md1)
#define FNT16_HAN212GD1 (&_han212gd1)
#define FNT16_HAN113GD1 (&_han113gd1)
#define FNT16_HAN121GD1 (&_han121gd1)

/* Parameters to registerengfont */

#define FNT16_ENGMD1 _ENGMD1_font
#define FNT16_ENGMD2 _ENGMD2_font
#define FNT16_ENGMD3 _ENGMD3_font
#define FNT16_ENGMD4 _ENGMD4_font
#define FNT16_ENGGD5 _ENGGD5_font
#define FNT16_ENGMD6 _ENGMD6_font
#define FNT16_ENGGS6 _ENGGS6_font

/* Parameters to registerauxfont */

#define FNT16_ENGAUX1 _ENGAUX1_font  /*  w+ +A   */
#define FNT16_ENGAUX2 _ENGAUX2_font  /*     +A   */
#define FNT16_ENGAUX3 _ENGAUX3_font  /* + + +a   */
#define FNT16_ENGAUX4 _ENGAUX4_font  /* +a  + +a */
#define FNT16_ENGAUX5 _ENGAUX5_font  /* + +   +A */
#define FNT16_ENGAUX6 _ENGAUX6_font  /* +   +A   */

/* Parameters to registerhgrfont */

#define FNT16_HGR1 _HGR1_font
#define FNT16_ISPC _ISPC_font

/* Parameters to registeregrfont */

#define FNT16_EGR1 _EGR1_font
#define FNT16_EGR2 _EGR2_font
#define FNT16_EGR3 _EGR3_font
#define FNT16_EGR4 _EGR4_font
#define FNT16_EGR5 _EGR5_font
#define FNT16_EGR6 _EGR6_font

/* Parameter to registerkssfont */

#define FNT16_KSS1 _KSS1_font
#define FNT16_IKS  _IKS_font

/* Old names for compatibility */

#define HAN10MD1  FNT16_HAN10MD1
#define HAN8MD1   FNT16_HAN8MD1
#define HAN8MD2   FNT16_HAN8MD2
#define HAN8GD1   FNT16_HAN8GD1
#define HAN8GS1   FNT16_HAN8GS1
#define HAN8GD2   FNT16_HAN8GD2
#define HAN8GS2   FNT16_HAN8GS2
#define HAN8GD3   FNT16_HAN8GD3
#define HAN412GS1 FNT16_HAN412GS1
#define HAN213GD1 FNT16_HAN213GD1
#define HAN212MD1 FNT16_HAN212MD1
#define HAN212GD1 FNT16_HAN212GD1
#define HAN113GD1 FNT16_HAN113GD1
#define HAN121GD1 FNT16_HAN121GD1

#define ENGMD1 FNT16_ENGMD1
#define ENGMD2 FNT16_ENGMD2
#define ENGMD3 FNT16_ENGMD3
#define ENGMD4 FNT16_ENGMD4
#define ENGGD5 FNT16_ENGGD5
#define ENGMD6 FNT16_ENGMD6
#define ENGGS6 FNT16_ENGGS6

#define ENGAUX1 FNT16_ENGAUX1
#define ENGAUX2 FNT16_ENGAUX2
#define ENGAUX3 FNT16_ENGAUX3
#define ENGAUX4 FNT16_ENGAUX4
#define ENGAUX5 FNT16_ENGAUX5
#define ENGAUX6 FNT16_ENGAUX6

#define HGR1 FNT16_HGR1
#define ISPC FNT16_ISPC

#define EGR1 FNT16_EGR1
#define EGR2 FNT16_EGR2
#define EGR3 FNT16_EGR3
#define EGR4 FNT16_EGR4
#define EGR5 FNT16_EGR5
#define EGR6 FNT16_EGR6

#define KSS1 FNT16_KSS1
#define IKS  FNT16_IKS


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Register/get/store/restore fonts */

void registerhanfont(hanfont_t hanfont);
void registerengfont(engfont_t engfont);
void registerauxfont(auxfont_t auxfont);
void registerhgrfont(hgrfont_t hgrfont);
void registeregrfont(egrfont_t egrfont);
void registerkssfont(kssfont_t kssfont);

hanfont_t gethanfont(void);
engfont_t getengfont(void);
auxfont_t getauxfont(void);
hgrfont_t gethgrfont(void);
egrfont_t getegrfont(void);
kssfont_t getkssfont(void);

int storehanfont(void);
int storeengfont(void);
int storeauxfont(void);
int storehgrfont(void);
int storeegrfont(void);
int storekssfont(void);

int restorehanfont(void);
int restoreengfont(void);
int restoreauxfont(void);
int restorehgrfont(void);
int restoreegrfont(void);
int restorekssfont(void);

/* Load/change/release font files */

int loadhanfont(int id, char *hanfont, haninfo_t *hinfo);
int loadengfont(int id, char *engfont);
int loadauxfont(int id, char *auxfont);
int loadhgrfont(int id, char *hgrfont);
int loadegrfont(int id, char *egrfont);
int loadkssfont(int id, char *kssfont);
int loadhanjafont(char *hanjafont);

int changehanfont(int id);
int changeengfont(int id);
int changeauxfont(int id);
int changehgrfont(int id);
int changeegrfont(int id);
int changekssfont(int id);

void releasehanfont(int id);
void releaseengfont(int id);
void releaseauxfont(int id);
void releasehgrfont(int id);
void releaseegrfont(int id);
void releasekssfont(int id);
void releasehanjafont(void);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* Information structures on linked-in Hangul fonts */

extern hanfontinfo_t _han10md1;
extern hanfontinfo_t _han8md1;
extern hanfontinfo_t _han8md2;
extern hanfontinfo_t _han8gd1;
extern hanfontinfo_t _han8gs1;
extern hanfontinfo_t _han8gd2;
extern hanfontinfo_t _han8gs2;
extern hanfontinfo_t _han8gd3;
extern hanfontinfo_t _han412gs1;
extern hanfontinfo_t _han213gd1;
extern hanfontinfo_t _han212md1;
extern hanfontinfo_t _han212gd1;
extern hanfontinfo_t _han113gd1;
extern hanfontinfo_t _han121gd1;

/* Linked-in Hangul fonts */

extern byte far _HAN10MD1_font[382][FS16X16];   /* 12224 byte */
extern byte far _HAN8MD1_font[344][FS16X16];    /* 11008 byte */
extern byte far _HAN8MD2_font[344][FS16X16];
extern byte far _HAN8GD1_font[344][FS16X16];
extern byte far _HAN8GS1_font[344][FS16X16];
extern byte far _HAN8GD2_font[344][FS16X16];
extern byte far _HAN8GS2_font[344][FS16X16];
extern byte far _HAN8GD3_font[344][FS16X16];
extern byte far _HAN412GS1_font[151][FS16X16];  /* 4832 byte */
extern byte far _HAN213GD1_font[140][FS16X16];  /* 4480 byte */
extern byte far _HAN212MD1_font[113][FS16X16];  /* 3616 byte */
extern byte far _HAN212GD1_font[113][FS16X16];
extern byte far _HAN113GD1_font[121][FS16X16];  /* 3872 byte */
extern byte far _HAN121GD1_font[88][FS16X16];   /* 2816 byte */

/* Linked-in English fonts */

extern byte far _ENGMD1_font[ENGNUM][FS8X16];  /* 2048 byte */
extern byte far _ENGMD2_font[ENGNUM][FS8X16];
extern byte far _ENGMD3_font[ENGNUM][FS8X16];
extern byte far _ENGMD4_font[ENGNUM][FS8X16];
extern byte far _ENGGD5_font[ENGNUM][FS8X16];
extern byte far _ENGMD6_font[ENGNUM][FS8X16];
extern byte far _ENGGS6_font[ENGNUM][FS8X16];

/* Linked-in English auxiliary fonts */

extern byte far _ENGAUX1_font[AUXNUM][FS8X16];  /* 1504 byte */
extern byte far _ENGAUX2_font[AUXNUM][FS8X16];
extern byte far _ENGAUX3_font[AUXNUM][FS8X16];
extern byte far _ENGAUX4_font[AUXNUM][FS8X16];
extern byte far _ENGAUX5_font[AUXNUM][FS8X16];
extern byte far _ENGAUX6_font[AUXNUM][FS8X16];

/* Linked-in Hangul graphics character fonts */

extern byte far _HGR1_font[HGRNUM][FS16X16];  /* 4096 byte */
extern byte far _ISPC_font[HGRNUM][FS16X16];

/* Linked-in English graphics character fonts */

extern byte far _EGR1_font[EGRNUM][FS8X16];  /* 2048 byte */
extern byte far _EGR2_font[EGRNUM][FS8X16];
extern byte far _EGR3_font[EGRNUM][FS8X16];
extern byte far _EGR4_font[EGRNUM][FS8X16];
extern byte far _EGR5_font[EGRNUM][FS8X16];
extern byte far _EGR6_font[EGRNUM][FS8X16];

/* Linked-in KS special character fonts (KS C 5601-1987) */

extern byte far _KSS1_font[KSSNUM][FS16X16];  /* 36096 byte */
extern byte far _IKS_font[KSSNUM][FS16X16];

/* The maximum numbers of fonts to be loaded                          */
/* This variable must be set before first calling of load... function */

extern int _maxhanfont;
extern int _maxengfont;
extern int _maxauxfont;
extern int _maxhgrfont;
extern int _maxegrfont;
extern int _maxkssfont;

/* _maxstore...font defines the stack size,                   */
/* ie. the maximum nest level for calling store...font        */
/* This variable must be set                                  */
/* before first calling of store...font function respectively */
/* The defaults are 8, 8, 4, 4, 4 and 4, respectively         */
/* _...stackptr is current stack pointer, ie. the nest level  */

extern int _maxstorehanfont;
extern int _maxstoreengfont;
extern int _maxstoreauxfont;
extern int _maxstorehgrfont;
extern int _maxstoreegrfont;
extern int _maxstorekssfont;
extern int _hanstackptr;
extern int _engstackptr;
extern int _auxstackptr;
extern int _hgrstackptr;
extern int _egrstackptr;
extern int _kssstackptr;

#endif

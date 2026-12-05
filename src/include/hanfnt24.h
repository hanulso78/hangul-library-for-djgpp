/*
 *      File HANFNT24.H
 *      A Header for 24x24 Hangul Font Library
 *      '95.5.16,18,29-30, 6.3-7
 *      '96.3.17
 *      Written by Inkeon Lim
 */


#ifndef _HANFNT24_H_
#define _HANFNT24_H_

#ifndef _HANFDEF_H_
    #include "hanfdef.h"
#endif


/** Macro constants ********************************************************/

/* Default Hangul and English 24 fonts */

#define FNT24_DEFHAN FNT24_HAN7MD1
#define FNT24_DEFENG NULL

/* Parameters to registerhanfont */

#define FNT24_HAN7MD1 (&_han7md1_font24)  /* °wπ°¡A */
#define FNT24_HAN7GD1 (&_han7gd1_font24)  /* â°ó¢¡A */
#define FNT24_HAN5GD1 (&_han5gd1_font24)  /* ¨ë¢â¡A */

/* Parameters to registerauxfont */

#define FNT24_ENGAUX1 _ENGAUX1_font24  /* °wπ°¡A   */
#define FNT24_ENGAUX2 _ENGAUX2_font24  /* â°ó¢¡A   */
#define FNT24_ENGAUX3 _ENGAUX3_font24  /* ∂ı¿Ò∏a   */
#define FNT24_ENGAUX4 _ENGAUX4_font24  /* ¥aúÅ¿Ò∏a */
#define FNT24_ENGAUX5 _ENGAUX5_font24  /* ∑°»âü¢¡A */
#define FNT24_ENGAUX6 _ENGAUX6_font24  /* œ©ã°¡A   */

/* Parameter to registerhgrfont */

#define FNT24_ISPC _ISPC_font24

/* Parameter to registerkssfont */

#define FNT24_IKS _IKS_font24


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

int loadhanfont24(int id, char *hanfont, haninfo_t *hinfo);
int loadengfont24(int id, char *engfont);
int loadauxfont24(int id, char *auxfont);
int loadhgrfont24(int id, char *hgrfont);
int loadegrfont24(int id, char *egrfont);
int loadkssfont24(int id, char *kssfont);
int loadhanjafont24(char *hanjafont);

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

/* Information structures on linked-in 24x24 Hangul fonts */

extern hanfontinfo_t _han7md1_font24;
extern hanfontinfo_t _han7gd1_font24;
extern hanfontinfo_t _han5gd1_font24;

/* Linked-in 24x24 Hangul and English fonts */

extern byte far _HAN7MD1_font24[][FS24X24];
extern byte far _HAN7GD1_font24[][FS24X24];
extern byte far _HAN5GD1_font24[][FS24X24];

extern byte far _ENGAUX1_font24[AUXNUM][FS12X24];
extern byte far _ENGAUX2_font24[AUXNUM][FS12X24];
extern byte far _ENGAUX3_font24[AUXNUM][FS12X24];
extern byte far _ENGAUX4_font24[AUXNUM][FS12X24];
extern byte far _ENGAUX5_font24[AUXNUM][FS12X24];
extern byte far _ENGAUX6_font24[AUXNUM][FS12X24];

/* Linked-in Hangul graphics character font */

extern byte far _ISPC_font24[HGRNUM][FS24X24];  /* 9216 bytes */

/* Linked-in KS special character fonts (KS C 5601-1987) */

extern byte far _IKS_font24[KSSNUM24][FS24X24];  /* 60912 bytes */

/* The maximum numbers of fonts to be loaded */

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

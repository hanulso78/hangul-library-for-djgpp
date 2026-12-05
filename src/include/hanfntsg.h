/*
 *      File HANFNTSG.H
 *      A Header for Font Segment Library
 *      '95.5.29, 6.3-7,10
 *      Written by Inkeon Lim
 */


#ifndef _HANFNTSG_H_
#define _HANFNTSG_H_

#ifndef _HANFDEF_H_
    #include "hanfdef.h"
#endif


/** Macro constants ********************************************************/

/* Default Hangul and English font segments */

#define FSG16_DEFHAN FSG16_HGMJ
#define FSG16_DEFENG FSG16_ENMJ

#define FSG24_DEFHAN FSG24_HGMJ
#define FSG24_DEFENG FSG24_ENMJ

/* Parameters to registerhanfontseg */

#define FSG16_HGMJ (&_hgmj16_fontseg)  /* 16x16 */
#define FSG16_HGGT (&_hggt16_fontseg)
#define FSG16_HGSM (&_hgsm16_fontseg)
#define FSG16_HGPG (&_hgpg16_fontseg)
#define FSG24_HGMJ (&_hgmj24_fontseg)  /* 24x24 */
#define FSG24_HGGT (&_hggt24_fontseg)
#define FSG24_HGSM (&_hgsm24_fontseg)
#define FSG24_HGPG (&_hgpg24_fontseg)

/* Parameters to registerengfontseg */

#define FSG16_ENMJ _ENMJ16_fontseg  /* 8x16 */
#define FSG16_ENGT _ENGT16_fontseg
#define FSG16_ENSS _ENSS16_fontseg
#define FSG16_ENPG _ENPG16_fontseg
#define FSG24_ENMJ _ENMJ24_fontseg  /* 12x24 */
#define FSG24_ENGT _ENGT24_fontseg
#define FSG24_ENSS _ENSS24_fontseg
#define FSG24_ENPG _ENPG24_fontseg


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Register/get/store/restore fonts */

void registerhanfont(hanfont_t hanfont);
void registerengfont(engfont_t engfont);

hanfont_t gethanfont(void);
engfont_t getengfont(void);

int storehanfont(void);
int storeengfont(void);

int restorehanfont(void);
int restoreengfont(void);

/* Load/change/release font segment files */

int loadhanfontseg(int id, char *hanfont);
int loadengfontseg(int id, char *engfont);
int loadhanjafontseg(char *hanjafont);

int changehanfont(int id);
int changeengfont(int id);

void releasehanfont(int id);
void releaseengfont(int id);
void releasehanjafont(void);

#ifdef __cplusplus
}
#endif


/** External variables *****************************************************/

/* Information structures on linked-in Hangul fonts */

extern hanfontinfo_t _hgmj16_fontseg;  /* 16x16 */
extern hanfontinfo_t _hggt16_fontseg;
extern hanfontinfo_t _hgsm16_fontseg;
extern hanfontinfo_t _hgpg16_fontseg;
extern hanfontinfo_t _hgmj24_fontseg;  /* 24x24 */
extern hanfontinfo_t _hggt24_fontseg;
extern hanfontinfo_t _hgsm24_fontseg;
extern hanfontinfo_t _hgpg24_fontseg;

/* Linked-in Hangul and English font segments */

extern byte far _HGMJ16_fontseg[];  /* 16x16 */
extern byte far _HGGT16_fontseg[];
extern byte far _HGSM16_fontseg[];
extern byte far _HGPG16_fontseg[];
extern byte far _HGMJ24_fontseg[];  /* 24x24 */
extern byte far _HGGT24_fontseg[];
extern byte far _HGSM24_fontseg[];
extern byte far _HGPG24_fontseg[];

extern byte far _ENMJ16_fontseg[];  /* 8x16 */
extern byte far _ENGT16_fontseg[];
extern byte far _ENSS16_fontseg[];
extern byte far _ENPG16_fontseg[];
extern byte far _ENMJ24_fontseg[];  /* 12x24 */
extern byte far _ENGT24_fontseg[];
extern byte far _ENSS24_fontseg[];
extern byte far _ENPG24_fontseg[];

/* The maximum numbers of fonts to be loaded */

extern int _maxhanfont;
extern int _maxengfont;

/* _maxstore...font defines the stack size,                   */
/* ie. the maximum nest level for calling store...font        */
/* This variable must be set                                  */
/* before first calling of store...font function respectively */

extern int _maxstorehanfont;
extern int _maxstoreauxfont;
extern int _hanstackptr;
extern int _auxstackptr;

#endif

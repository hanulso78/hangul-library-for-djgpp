/*
 *      File HANIN.H
 *      A Header for Hangul Input Library
 *      '90.8.10
 *      '91.1.25, 3.25-28, 4.7-8, 6.19-22, 8.15-18, 9.15, 10.17
 *      '92.1.6,12,18,26, 2.5, 4.25
 *      '93.3.25, 7.13, 8.7
 *      '94.10.10, 12.7,13,26
 *      '95.4.28, 6.8, 8.20,25, 9.2-3,5,9-10,16,18,22, 10.7,9
 *      '95.1.5, 2.7-8
 *      Written by Inkeon Lim
 */


#ifndef _HANIN_H_
#define _HANIN_H_

#ifndef _CHKVER_H_
    #include "chkver.h"
#endif

#ifndef _HANGET_H_
    #include "hanget.h"
#endif


/** Macro constants ********************************************************/

/* Cursor modes */

#define CM_BUFFERED    0
#define CM_DIRECTUNDER 1
#define CM_DIRECTXOR   2  /* Not supported */

/* Macros for hsetbufcursor */

#define CSR16_BOLD    hsetbold
#define CSR16_OUTLINE hsetoutline
#define CSR16_THREED  hsetthreed
#define CSR16_FAINT   hsetfaint
#define CSR16_SHADOW  hsetshadow
#define CSR16_UNDER   hsetunder
#define CSR16_FRAME   hsetframe
#define CSR16_BLOCK   hsetblock
#define CSR16_REVERSE hsetreverse

#define CSR24_BOLD    hsetbold24
#define CSR24_OUTLINE hsetoutline24
#define CSR24_THREED  hsetthreed24
#define CSR24_FAINT   hsetfaint24
#define CSR24_SHADOW  hsetshadow24
#define CSR24_UNDER   hsetunder24
#define CSR24_FRAME   hsetframe24
#define CSR24_BLOCK   hsetblock24
#define CSR24_REVERSE hsetreverse24

#define DEFAULTCURSOR   REVERSECURSOR
#define DEFAULTCURSOR24 REVERSECURSOR24

#define DEFAULTCOLOR (-1)

#define BOLDCURSOR    hsetbold
#define OUTLINECURSOR hsetoutline
#define THREEDCURSOR  hsetthreed
#define FAINTCURSOR   hsetfaint
#define SHADOWCURSOR  hsetshadow
#define UNDERCURSOR   hsetunder
#define FRAMECURSOR   hsetframe
#define BLOCKCURSOR   hsetblock
#define REVERSECURSOR hsetreverse

#define MAXLONG 0x7fffffffL
#define MINLONG ((long)0x80000000L)

#define MAXHANKEY 5

#define HANKEY_NEW 0
#define HANKEY_ADD 1


/** Type definitions *******************************************************/

#ifndef ONOFF_T
    #define ONOFF_T
    typedef enum {OFF, ON} onoff_t;
#endif

typedef void (*cursor_t)(bool flag);

struct hanjaeditkey_t {
    xkey_t leftchar;   /* <Shift-Left>  */
    xkey_t rightchar;  /* <Shift-Right> */
    xkey_t backtohan;  /* <Shift-Up>    */
    xkey_t callbox;    /* <Shift-Down>  */
    int boxenter;      /* <Enter>       */
};

struct key_t {       /* Refer to _key              */
    int enter;       /* The default is ENTER       */
    int cancel;      /* The default is CANCEL      */
    int leftchar;    /* The default is LEFTARROW   */
    int rightchar;   /* The default is RIGHTARROW  */
    int leftword;    /* The default is CTRL_LEFT   */
    int rightword;   /* The default is CTRL_RIGHT  */
    int linebegin;   /* The default is HOMEKEY     */
    int lineend;     /* The default is ENDKEY      */
    int delleft;     /* The default is BS          */
    int delchar;     /* The default is DEL         */
    int delword;     /* The default is CTRL_T      */
    int delafter;    /* The default is not defined */
    int delline;     /* The default is CTRL_Y      */
    int leftfield;   /* The default is not defined */
    int rightfield;  /* The default is TAB         */
};

struct tpadkey_t {
    int quit;      /* The default is ALT_X      */
    int upline;    /* The default is UPARROW    */
    int downline;  /* The default is DOWNARROW  */
    int padhome;   /* The default is CTRL_HOME  */
    int padend;    /* The default is CTRL_END   */
};

/* enum charkind_t: see hanget.h */

enum hkbhitmode_t {
    HKBHIT_DEFAULT, HKBHIT_BIOSKEY, HKBHIT_UNGETXCH,
    HKBHIT_GETXCH, HKBHIT_HGETCH, HKBHIT_ALL
};


/** Function declarations **************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/* Hangul-English & Hanja toggle key */

bool checkhankey(const xkey_t *xkey);
bool checkhanjakey(const xkey_t *xkey);
int hsethankey(const xkey_t *xkey, int whence);
int hsethanjakey(const xkey_t *xkey, int whence);

/* Get/free Hanja list */

byte *hgethanjalist(byte *hangul);
void hfreehanjalist(byte *hanjalist);

/* High level character input */

bool hkbhit(int mode);
int hgetkey(void);
int hgetch(void);
int hgetxch(void);
void hclearkeybuf(void);

int hwaitkey(void);

/* Line input */

byte *hgets(byte *string);
byte *hgetls(byte *string);
int  hgetln(byte *string, size_t n);
int  hgetline(byte *string, size_t n);
int  hgetlongline(byte *string, size_t maxlen, size_t fieldlen);
int  hscanf(const byte *format, ...);

/* Number input */

long hgetlval(byte *string, size_t n, const byte *prefix);
double hgetdval(byte *string, size_t n, const byte *prefix);

/* Line input for database */

int hgetdata(byte *string, const byte *picture);
int hsetusertemplate(int id, char picture, char hangulmode);
int hgetusertemplate(int id, char *picture, char *hangulmode);

int hgetnumdata(char *string, const char *picture);
int hchecknumpicture(const char *string, const char *picture);

/* Screen input (tinypad) */

int htinypad(tpadinfo_t *tpadinfo);
int hgettinypadsize(int x1, int y1, int x2, int y2);
int hsettinypad(tpadinfo_t *tpadinfo, byte *buffer, bool init, bool refresh,
                int x1, int y1, int x2, int y2);
byte *hgettpadln(tpadinfo_t *tpadinfo, int padln);

/* String manipulation */

char *strnins(char *dest, int pos, const char *src, size_t n);
char *strins(char *dest, int pos, const char *src);
char *strndel(char *s, int pos, size_t n);
char *strcuttail(char *s);
char *strskip(const char *str, const char *substr);

int hstrnumtopic(char *dest, const char *src, const char *picture);
long hstrtol(char *s, char **endptr, int radix, const char *prefix);
double hstrtod(char *s, char **endptr, const char *prefix);

bool strhins(byte *s, int pos, size_t n);
bool streins(byte *s, int pos, size_t n);
bool strhdel(byte *s, int pos);

/* Hangul code checking */

bool ishangul1st(byte *s, int pos);
bool ishangul2nd(byte *s, int pos);

/* Cursor control */

int hsetcursormode(int cursormode);
int hgetcursormode(void);

void hsetbufcursor(cursor_t normalcursor, cursor_t blankcursor, int color);
void hsetcursorbuf(const byte *cursorbuf);

void hsetundercursor(int start, int end, int color);

void hremovecursor(void);   /* Call ONLY in the function */
void hrestartcursor(void);  /* pointed by _hookhwaitkey  */

/* Miscellaneous */

int alpha2han(int c);
int alpha2xhan(const xkey_t *xkey);

void hsetbold(bool flag);
void hsetoutline(bool flag);
void hsetthreed(bool flag);
void hsetfaint(bool flag);
void hsetshadow(bool flag);
void hsetunder(bool flag);
void hsetframe(bool flag);
void hsetblock(bool flag);
void hsetreverse(bool flag);

void hsetbold24(bool flag);
void hsetoutline24(bool flag);
void hsetthreed24(bool flag);
void hsetfaint24(bool flag);
void hsetshadow24(bool flag);
void hsetunder24(bool flag);
void hsetframe24(bool flag);
void hsetblock24(bool flag);
void hsetreverse24(bool flag);

int hputch(int c);

#ifdef __cplusplus
}
#endif


/** Macro functions ********************************************************/

/* Handle low level key input */

#define pause() ((void)getxch())

/* Get a character with echo */

#define hgetche() hputch(hgetch())

/* Get a character after clearing internal buffers */

#define hgetch1() ((hputch(-1), hclearkeybuf(), hgetch()))
#define hgetche1() hputch((hputch(-1), hclearkeybuf(), hgetch()))

/* Wait until key pressed */

#define hpause() ((void)hwaitkey())

/* Set the Hangul keyboard */

#define hsethan2board(split) (                     \
    _alpha2hantbl = _alpha2hantbl2,                \
    _initial2final = true,                         \
    _issplitmode = (split),                        \
    _splitinitialdouble = (split) ? true  : false, \
    _splitmedialcomplex = (split) ? true  : false, \
    _splitfinaldouble   = (split) ? false : false, \
    _splitfinalcomplex  = (split) ? true  : true   \
)

#define hsethan389board(split) (                  \
    _alpha2hantbl = _alpha2hantbl389,             \
    _initial2final = false,                       \
    _issplitmode = (split),                       \
    _splitinitialdouble = (split) ? true : true,  \
    _splitmedialcomplex = (split) ? true : false, \
    _splitfinaldouble   = (split) ? true : false, \
    _splitfinalcomplex  = (split) ? true : false  \
)

#define hsethan390board(split) (                  \
    _alpha2hantbl = _alpha2hantbl390,             \
    _initial2final = false,                       \
    _issplitmode = (split),                       \
    _splitinitialdouble = (split) ? true : true,  \
    _splitmedialcomplex = (split) ? true : false, \
    _splitfinaldouble   = (split) ? true : false, \
    _splitfinalcomplex  = (split) ? true : false  \
)

#define ishan2board()   (_alpha2hantbl == _alpha2hantbl2)
#define ishan389board() (_alpha2hantbl == _alpha2hantbl389)
#define ishan390board() (_alpha2hantbl == _alpha2hantbl390)
#define issplitmode()   _issplitmode

#define iscombining(charkind) \
        ((charkind) == HANCOMBI1ST || (charkind) == HANCOMBI)


/** External variables *****************************************************/

/* Input modes for all Hangul input functions */

extern bool _hangulmode;  /* The default is true  */
extern bool _hanjamode;   /* The default is false */
extern bool _insertmode;  /* The default is true  */

/* Enable Hangul/Hanja key */

extern bool _enablehankey;    /* The default is true */
extern bool _enablehanjakey;  /* The default is true */

/* Fix input modes(_hangulmode, _hanjamode) */

extern bool _fixinputmode;  /* The default is false */

/* Options of hget... functions whice have editing keys */

extern bool _allowinitialcall;    /* The default is true  */
extern bool _allowfirstdelline;   /* The default is true  */
extern bool _allowcanceldelline;  /* The default is true  */
extern bool _restoreline;         /* The default is true  */
extern bool _endcursor;           /* The default is false */

/* An option of hgetln, hgetline and hgetlongline */

/* Options of hgetlongline                                 */
/* The defaults of _leftmark and _rightmark are            */
/* '\x11' and '\x10' respectively.                         */
/* The defaults of _markcolor and _markbkcolor are all -1. */
/* ie. the current color and the current background color. */

extern byte _leftmark, _rightmark;
extern int _markcolor, _markbkcolor;

/* Options of hgetdata */

extern bool _confirm;       /* The default is true */
extern byte _passwordmask;  /* The default is '*'  */

/* An option of hgetdata and hgetnumdata */

extern bool _cuttail;  /* The default is true */

/* An option of hgetnumdata function */

extern bool _numdataleftjustify;  /* The default is false */

/* An option of hgetnumdata, hputnumdata and hstrnumtopic functions */

extern bool _filltailblankzero;  /* The default is true */

/* An option of hgetnumdata, hputnumdata and hcheckpicture functions */

extern bool _checknumpicture;  /* The default is true */

/* Options of hgetlval and hgetdval functions */

extern bool _ignoreafterlval;  /* The default is false */
extern char _lvalpicture;      /* The default is 'X'   */
extern bool _ignoreafterdval;  /* The default is false */
extern char _dvalpicture;      /* The default is 'X'   */

/* Set by the hgetlval and hgetdval functions */

extern byte *_endptr;

/* The base radix for hgetlval function        */
/* The valid range of _inputradix is 2 to 36   */
/* If _inputradix is 0,                        */
/* the base radix is automatically determined  */
/* by the prefix of the input number           */
/* Refer to strtol function                    */
/* The default is 10                           */

extern int _inputradix;

/* The last key input */

extern int _lastkey;
extern int _laststatus;

/* The final key input during htinypad (like _lastkey)           */
/* Normally ENTER or ESC, if the vector _hookhtinypad not hooked */

extern int _finalkey;

/* The kind of the character hgetch/hgetxch returned             */
/* ASCII, HANGUL1ST, HANGUL2ND, HANCOMBI1ST, HANCOMBI or HANNULL */

extern enum charkind_t _charkind;

/* The last input position of hget... functions whice have editing keys */

extern int _lastp;

/* The cursor delay time */

extern int _cursordelaytime;  /* The default is 6, about 0.33 sec */

/* If false, the cursor will be not shown */

extern bool _showcursor;  /* The default is true */

/* The cursor color */

extern int _cursorcolor;  /* The default is DEFAULTCOLOR */

/* Define codes of all editing keys used by Hangul input functions */

extern struct hanjaeditkey_t _hanjaeditkey;
extern struct key_t _key;
extern struct tpadkey_t _tpadkey;

/* Hook vectors called by hget... functions */

extern void (*_hookhangulmodetoggle)(bool hangulmode);
extern void (*_hookhanjamodetoggle)(bool hanjamode);
extern void (*_hookinsertmodetoggle)(bool insertmode);
extern void (*_hookmistyping)(void);

extern void (*_hookhanjabox)(int *keycodep, byte *hanjalist, int *curcharp);

extern void (*_hookhwaitkey)(void);
extern void (*_hookhgets)(int *keycodep);
extern void (*_hookhgetls)(int *keycodep);
extern void (*_hookhgetln)(int *keycodep);
extern void (*_hookhtinypad)(int *keycodep, tpadinfo_t *tpadinfo);

#ifndef __cplusplus
    extern bool (*_hookhgetline)(/*int *keycodep, byte *string, int *curpp,
                                 int *lastpp, size_t n*/);
    extern bool (*_hookhgetdata)(/*int *keycodep, byte *string, int *curpp,
                                 int *lastpp, size_t n*/);
    extern bool (*_hooktemplate)(int *keycodep, int status, char picture);
    extern bool (*_hookhgetnumdata)(/*int *keycodep, char *string, int *curpp,
                                    int *lastpp, size_t n*/);
#else
    extern bool (*_hookhgetline)(int *keycodep, byte *string, int *curpp,
                                 int *lastpp, size_t n);
    extern bool (*_hookhgetdata)(int *keycodep, byte *string, int *curpp,
                                 int *lastpp, size_t n);
    extern bool (*_hooktemplate)(int *keycodep, int status, char picture);
    extern bool (*_hookhgetnumdata)(int *keycodep, char *string, int *curpp,
                                    int *lastpp, size_t n);
#endif

/* Allow/prohibit mistypings */
/* The default is true       */

extern bool _allowmistyping;

/* Options to control the Hangul automata, set by sethan...board functions */

extern bool _issplitmode;         /* The default is true */
extern bool _splitinitialdouble;  /* The default is true */
extern bool _splitmedialcomplex;  /* The default is true */
extern bool _splitfinaldouble;    /* The default is true */
extern bool _splitfinalcomplex;   /* The default is true */
/* Enable/disable split-write mode by phoneme               */
/* If 2-set type keyboard, _splitfinalcomplex must be true  */
/* If 3-set type keyboard, _splitinitialdouble must be true */

extern bool _initial2final;
/* Control initial-to-final transition     */
/* If 2-set type keyboard, it must be true */
/* The default is true                     */

/* Pointers to tables to convert alphabets to Hangul indexes        */
/* The default is _alpha2hantbl2 for the 2-set type Hangul keyboard */

extern const byte *_alpha2hantbl;

extern const byte _alpha2hantbl2[0x60];
extern const byte _alpha2hantbl389[0x60];  /* IBM-3-89 */
extern const byte _alpha2hantbl390[0x60];  /* IBM-3-90 */

/* Tables of Hangul-English & Hanja toggle keys */

extern xkey_t _hankey[MAXHANKEY];
extern xkey_t _hanjakey[MAXHANKEY];

#endif

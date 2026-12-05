/*
 *      File HINVAR.C
 *      External Variables Used by Hangul Input Library
 *      '90.8.29, 9.2
 *      '91.4.5, 6.20, 8.4, 10.2
 *      '92.4.28
 *      '93.5.15
 *      '94.12.6
 *      '95.8.20,25-26, 9.3,7,9,18,22,26, 10.8
 *      '96.1.5-6, 2.6-7, 3.19
 *      Written by Inkeon Lim
 */


#include "ascii.h"
#include "extkey.h"
#include "hanin.h"
#include "_hanin.h"


/** External variables *****************************************************/

/* Input modes */

bool _hangulmode = true;
bool _hanjamode;  /* = false */
bool _insertmode = true;

bool _fixinputmode;  /* = false */

bool _enablehankey = true;
bool _enablehanjakey = true;

/* The last character kind */

enum charkind_t _charkind;  /* = ASCII */

/* The last input position */

int _lastp;

/* Options */

bool _allowinitialcall = true;
bool _allowfirstdelline = true;
bool _allowcanceldelline = true;
bool _restoreline = true;
bool _endcursor;  /* = false */

int _inputradix = 10;
byte *_endptr;

/* Hook vectors */

void (*_hookhangulmodetoggle)(bool hangulmode);  /* = NULL */
void (*_hookhanjamodetoggle)(bool hanjamode);    /* = NULL */
void (*_hookinsertmodetoggle)(bool insertmode);  /* = NULL */

void (*_hookhanjabox)(int *keycodep, byte *hanjalist, int *curcharp);

void (*_hookhwaitkey)(void);  /* = NULL */

/* Cursor control */

bool _showcursor = true;
int _cursordelaytime = 6;  /* About 0.33 sec (exactly 6 / CLK_TCK sec) */
int _cursorcolor = DEFAULTCOLOR;

void (*csr_show)(input_t *input, int c) = csr_buf_show;
void (*csr_remove)(input_t *input) = csr_buf_remove;

input_t *_lastinput;  /* = NULL */
const byte *_cursorbuf;  /* = NULL, for hsetcursorbuf */

/* Define Hangul-English and Hanja toggle keys */

xkey_t _hankey[MAXHANKEY] = {
    {' ',    0, LEFT_SHIFT},
    {HANKEY, 0, NO_SHIFT  },
    {0x0000, 0, NO_SHIFT  },
    {0x0000, 0, NO_SHIFT  },
    {0x0000, 0, NO_SHIFT  },
};

xkey_t _hanjakey[MAXHANKEY] = {
    {' ',      0, RIGHT_SHIFT},
    {HANJAKEY, 0, NO_SHIFT   },
    {0x0000,   0, NO_SHIFT   },
    {0x0000,   0, NO_SHIFT   },
    {0x0000,   0, NO_SHIFT   },
};

/* Define codes of some editing keys */

struct hanjaeditkey_t _hanjaeditkey = {
    {LEFTARROW,  0, SHIFT},
    {RIGHTARROW, 0, SHIFT},
    {UPARROW,    0, SHIFT},
    {DOWNARROW,  0, SHIFT},
    ENTER,
};

struct key_t _key = {
    ENTER,      /* enter      */
    CANCEL,     /* cancel     */
    LEFTARROW,  /* leftchar   */
    RIGHTARROW, /* rightchar  */
    CTRL_LEFT,  /* leftword   */
    CTRL_RIGHT, /* rightword  */
    HOMEKEY,    /* linebegin  */
    ENDKEY,     /* lineend    */
    BS,         /* delleft    */
    DELKEY,     /* delchar    */
    CTRL_T,     /* delword    */
    ALT_DELKEY, /* delafter   */
    CTRL_Y,     /* delline    */
    SHIFT_TAB,  /* leftfield  */
    TAB,        /* rightfield */
};

xkey_t _dummyxkey = {DUMMYKEY, 0x0000, 0x0000};

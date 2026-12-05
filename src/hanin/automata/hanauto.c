/*
 *      File HANAUTO.C
 *      General Hangul Automata
 *      Using PPF(Past-Present-Future) method and key history
 *      '90.8.29, 9.2-4
 *      '91.1.14,27, 3.23-28, 4.6-8,13-18
 *      '95.8.20
 *      Written by Inkeon Lim
 */


#include "extkey.h"
#include "hanin.h"
#include "_hanin.h"


/** Macro constants ********************************************************/

/* Double consonant */

#define MAXDOUBLECONSONANT 5

#define H1D      0xe0  /* Indexes to _sng2dbl */
#define H1D_GG   0xe0  /*  ŒA  */
#define H1D_DD   0xe1  /*  ˜A  */
#define H1D_BB   0xe2  /*  ¨A  */
#define H1D_SS   0xe3  /*  °A  */
#define H1D_JJ   0xe4  /*  ¼A  */

/* Complex consonants */

#define MAXCOMPLEXCONSONANT 11

#define H1C      0xf0  /* Indexes to _fin2fin */
#define H1C_GS   0xf0  /*  „D  */
#define H1C_NJ   0xf1  /*  „F  */
#define H1C_NH   0xf2  /*  „G  */
#define H1C_RG   0xf3  /*  „J  */
#define H1C_RM   0xf4  /*  „K  */
#define H1C_RB   0xf5  /*  „L  */
#define H1C_RS   0xf6  /*  „M  */
#define H1C_RT   0xf7  /*  „N  */
#define H1C_RP   0xf8  /*  „O  */
#define H1C_RH   0xf9  /*  „P  */
#define H1C_BS   0xfa  /*  „T  */

/* Complex vowel */

#define MAXCOMPLEXVOWEL 7

/* Additional complex vowel */

#define MAXCOMPLEXVOWEL2 6

/* Indexes to select a table */

#define INITIAL_SINGLE 0
#define INITIAL_DOUBLE 1
#define FINAL_SINGLE   2
#define FINAL_DOUBLE   3

#define MEDIAL_1ST     0
#define MEDIAL_2ND     1
#define MEDIAL_COMPLEX 2

#define FINAL_1ST     0
#define FINAL_2ND     1
#define FINAL_3RD     2
#define FINAL_COMPLEX 3


/** Static functions *******************************************************/

static bool han__combineinitial(byte keyindex, han_t *han0);
static bool han__combinemedial(byte keyindex, han_t *han0);
static bool han__combinefinal(byte keyindex, han_t *han0, int idx1,
                              int idx2);
static void han__transfinal2initial(han_t *han0, han_t *han1);
static int  han__searchcomplex(int keyindex1, const byte table1[],
                               int keyindex2, const byte table2[], int max);
static void han__pushkey(const han_t *han);
static void han__popkey(han_t *han);


/** Static variables *******************************************************/

/* Key history */

static han_t _keystack[2 + 3 + 2];
static byte _keyptr = 0;
static han_t _han0, _han1;

/* Phoneme transition tables */

static const byte _sng2dbl[4][MAXDOUBLECONSONANT] = {
    {H1_G,  H1_D,  H1_B,  H1_S,  H1_J },
    {H1_GG, H1_DD, H1_BB, H1_SS, H1_JJ},
    {H3_G,  H3_D,  H3_B,  H3_S,  H3_J },
    {H3_GG, H3_FC, H3_FC, H3_SS, H3_FC},
};

static const byte _ini2fin[19 + 1] = {
    H3_FC, H3_G, H3_GG, H3_N, H3_D,  H3_FC, H3_R,
    H3_M,  H3_B, H3_FC, H3_S, H3_SS, H3_NG, H3_J,
    H3_FC, H3_C, H3_K,  H3_T, H3_P,  H3_H,
};

static const byte _med2med[3][MAXCOMPLEXVOWEL] = {
    {H2_O,  H2_O,   H2_O,  H2_U,   H2_U,  H2_U,  H2_EU },
    {H2_A,  H2_AE,  H2_I,  H2_EO,  H2_E,  H2_I,  H2_I  },
    {H2_WA, H2_WAE, H2_OI, H2_WEO, H2_WE, H2_WI, H2_EUI},
};

static const byte _med2med2[3][MAXCOMPLEXVOWEL2] = {
    {H2_A,  H2_YA,  H2_EO, H2_YEO, H2_WA,  H2_WEO},
    {H2_I,  H2_I,   H2_I,  H2_I,   H2_I,   H2_I  },
    {H2_AE, H2_YAE, H2_E,  H2_YE,  H2_WAE, H2_WE },
};

static const byte _fin2fin[4][MAXCOMPLEXCONSONANT] = {
{H3_G,  H3_N,  H3_N,  H3_R,  H3_R,  H3_R,  H3_R,  H3_R,  H3_R,  H3_R,  H3_B },
{H1_S,  H1_J,  H1_H,  H1_G,  H1_M,  H1_B,  H1_S,  H1_T,  H1_P,  H1_H,  H1_S },
{H3_S,  H3_J,  H3_H,  H3_G,  H3_M,  H3_B,  H3_S,  H3_T,  H3_P,  H3_H,  H3_S },
{H3_GS, H3_NJ, H3_NH, H3_RG, H3_RM, H3_RB, H3_RS, H3_RT, H3_RP, H3_RH, H3_BS},
};

static const byte _fin2ini[27 + 1] = {
    H1_FC,  H1_G,   H1D_GG, H1C_GS, H1_N,   H1C_NJ, H1C_NH,
    H1_D,   H1_R,   H1C_RG, H1C_RM, H1C_RB, H1C_RS, H1C_RT,
    H1C_RP, H1C_RH, H1_M,   H1_B,   H1C_BS, H1_S,   H1D_SS,
    H1_O,   H1_J,   H1_C,   H1_K,   H1_T,   H1_P,   H1_H,
};


/** External variables *****************************************************/

/* Split-write modes */

bool _issplitmode        = true;
bool _splitinitialdouble = true;
bool _splitmedialcomplex = true;
bool _splitfinaldouble   = false;
bool _splitfinalcomplex  = true;
bool _splitbackspace     = true;

/* Control final-to-initial transition */

bool _initial2final = true;


/** General Hangul automata ************************************************/

void han_procconsonant(byte keyindex, han_t *han0, han_t *han1)
{
    if (han_isfixed(han0)) _keyptr = 0;
    han_init(han1);

    switch (han0->initial) {
    case H1_FC:
        han0->initial = keyindex;
        break;
    default:
        switch (han0->final) {
        case H3_FC:
            switch (han0->medial) {
            case H2_FC:
                if (!han__combineinitial(keyindex, han0))
                    han1->initial = keyindex;
                break;
            default:
                if (_initial2final) han0->final = _ini2fin[keyindex - H1_FC];
                if (han0->final == H3_FC) han1->initial = keyindex;
                break;
            }
            break;
        default:
            if (!_initial2final ||
                !han__combinefinal(keyindex, han0, FINAL_2ND, INITIAL_SINGLE))
                han1->initial = keyindex;
            break;
        }
        break;
    }

    _han0 = *han0;
    _han1 = *han1;
}

void han_procvowel(byte keyindex, han_t *han0, han_t *han1)
{
    if (han_isfixed(han0)) _keyptr = 0;
    han_init(han1);

    switch (han0->medial) {
    case H2_FC:
        han0->medial = keyindex;
        break;
    default:
        switch (han0->final) {
        case H3_FC:
            if (!han__combinemedial(keyindex, han0))
                han1->medial = keyindex;
            break;
        default:
            if (_initial2final) han__transfinal2initial(han0, han1);
            han1->medial = keyindex;
            break;
        }
        break;
    }

    _han0 = *han0;
    _han1 = *han1;
}

void han_procfinal(byte keyindex, han_t *han0, han_t *han1)
{
    if (han_isfixed(han0)) _keyptr = 0;
    han_init(han1);

    switch (han0->final) {
    case H3_FC:
        han0->final = keyindex;
        break;
    default:
        if (!han__combinefinal(keyindex, han0, FINAL_3RD, FINAL_SINGLE))
            han1->final = keyindex;
        break;
    }

    _han0 = *han0;
    _han1 = *han1;
}

void han_procbackspace(han_t *han)
{
    han__popkey(han);
    if (_keyptr > 0) *han = _keystack[_keyptr - 1];
    else han_init(han);
}

void han_accept(const han_t *han0, const han_t *han1)
{
    han_t temphan;

    if (!han_isfixed(han1)) {
       _keyptr = 0;
       if (han1->medial == H2_FC) han__pushkey(han1);
       else {
           temphan = *han1;
           temphan.medial = H2_FC;
           han__pushkey(&temphan);
           han__pushkey(han1);
       }
    } else han__pushkey(han0);
}

/** Subroutines ************************************************************/

static bool han__combineinitial(byte keyindex, han_t *han0)
{
    int idx;

    if (_splitinitialdouble) {
        idx = han__searchcomplex(han0->initial, _sng2dbl[INITIAL_SINGLE],
                             keyindex, _sng2dbl[INITIAL_SINGLE],
                             MAXDOUBLECONSONANT);
        if (idx != MAXDOUBLECONSONANT) {
            han0->initial = _sng2dbl[INITIAL_DOUBLE][idx];
            return true;
        }
    }

    return false;
}

static bool han__combinemedial(byte keyindex, han_t *han0)
{
    int idx;

    if (_splitmedialcomplex) {
        idx = han__searchcomplex(han0->medial, _med2med2[MEDIAL_1ST],
                             keyindex, _med2med2[MEDIAL_2ND],
                             MAXCOMPLEXVOWEL2);
        if (idx != MAXCOMPLEXVOWEL2) {
            han0->medial = _med2med2[MEDIAL_COMPLEX][idx];
            return true;
        }
    }
    idx = han__searchcomplex(han0->medial, _med2med[MEDIAL_1ST],
                         keyindex, _med2med[MEDIAL_2ND],
                         MAXCOMPLEXVOWEL);
    if (idx != MAXCOMPLEXVOWEL) {
        han0->medial = _med2med[MEDIAL_COMPLEX][idx];
        return true;
    }

    return false;
}

static bool han__combinefinal(byte keyindex, han_t *han0, int idx1,
                              int idx2)
{
    int idx;

    if (_splitfinaldouble) {
        idx = han__searchcomplex(han0->final, _sng2dbl[FINAL_SINGLE],
                             keyindex, _sng2dbl[idx2],
                             MAXDOUBLECONSONANT);
        if (idx != MAXDOUBLECONSONANT &&
            _sng2dbl[FINAL_DOUBLE][idx] != H3_FC) {
            han0->final = _sng2dbl[FINAL_DOUBLE][idx];
            return true;
        }
    }
    if (_splitfinalcomplex) {
        idx = han__searchcomplex(han0->final, _fin2fin[FINAL_1ST],
                             keyindex, _fin2fin[idx1],
                             MAXCOMPLEXCONSONANT);
        if (idx != MAXCOMPLEXCONSONANT) {
            han0->final = _fin2fin[FINAL_COMPLEX][idx];
            return true;
        }
    }

    return false;
}

static void han__transfinal2initial(han_t *han0, han_t *han1)
{
    byte nextinitial;

    nextinitial = _fin2ini[han0->final - H3_FC];
    if (nextinitial >= H1C) {
        if (_splitfinalcomplex) {
            han0->final = _fin2fin[FINAL_1ST][nextinitial - H1C];
            han1->initial = _fin2fin[FINAL_2ND][nextinitial - H1C];
        }
    } else if (nextinitial >= H1D) {  /* Only H1D_GG or H1D_SS */
        if (_splitfinaldouble) {
            han0->final = _sng2dbl[FINAL_SINGLE][nextinitial - H1D];
            han1->initial = _sng2dbl[INITIAL_SINGLE][nextinitial - H1D];
        } else {
            han0->final = H3_FC;
            han1->initial = _sng2dbl[INITIAL_DOUBLE][nextinitial - H1D];
        }
    } else {
        han0->final = H3_FC;
        han1->initial = nextinitial;
    }
}

static int han__searchcomplex(int keyindex1, const byte table1[],
                              int keyindex2, const byte table2[], int max)
{
    int i;

    for (i = 0; i < max; i++)
        if (table1[i] == keyindex1 && table2[i] == keyindex2) break;
    return i;
}

static void han__pushkey(const han_t *han)
{
    _keystack[_keyptr] = *han;
    if (_keyptr < sizeof(_keystack) / sizeof(*_keystack)) _keyptr++;
}

static void han__popkey(han_t *han)
{
    if (_keyptr > 0) *han = _keystack[--_keyptr];
    else han_init(han);
}

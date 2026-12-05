/*
 *      File C_UTF8.C
 *      Conversion between the Johab code and Unicode (UTF-8)
 *
 *      Added in the DJGPP port.  Hangul syllables and letters are
 *      converted by calculation, symbols and Hanja through the tables of
 *      c_utftbl.c.
 *
 *      A Johab Hangul code is 1 ccccc vvvvv ttttt (initial, medial and
 *      final sound; 1, 2 and 1 are the fill codes).
 */


#include "hanutf8.h"


/** Static variables *******************************************************/

/* Johab code -> index (-1: fill code or not used) */

static const signed char cho2idx[32] = {
    -1, -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
};
static const signed char jung2idx[32] = {
    -1, -1, -1,  0,  1,  2,  3,  4, -1, -1,  5,  6,  7,  8,  9, 10,
    -1, -1, 11, 12, 13, 14, 15, 16, -1, -1, 17, 18, 19, 20, -1, -1
};
static const signed char jong2idx[32] = {   /* 0: fill */
    -1,  0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14,
    15, 16, -1, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, -1, -1
};

/* Index -> Johab code */

static const byte idx2cho[19] = {
     2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20
};
static const byte idx2jung[21] = {
     3,  4,  5,  6,  7, 10, 11, 12, 13, 14, 15, 18, 19, 20, 21, 22, 23, 26,
    27, 28, 29
};
static const byte idx2jong[28] = {
     1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 19,
    20, 21, 22, 23, 24, 25, 26, 27, 28, 29
};

/* Hangul compatibility letters (U+3131 + n) of the initial and final */
/* sounds, and back (-1: none)                                         */

static const signed char cho2compat[19] = {
     0,  1,  3,  6,  7,  8, 16, 17, 18, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29
};
static const signed char jong2compat[28] = {
    -1,  0,  1,  2,  3,  4,  5,  6,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17,
    19, 20, 21, 22, 23, 25, 26, 27, 28, 29
};

#define HANGULBASE 0xAC00L
#define NHANGUL    11172
#define COMPATBASE 0x3131L
#define VOWELBASE  0x314FL
#define FILLCODE   0x8441


/** One character **********************************************************/

long code_hantoucs(byte c1, byte c2)
{
    unsigned code = (c1 << 8) | c2;
    int cho, jung, jong;

    if (c1 < 0x80) return c1;

    if (c1 >= 0xD8) {
        int t;

        if (c1 > 0xF9) return -1;
        if (c2 >= 0x31 && c2 <= 0x7E) t = c2 - 0x31;
        else if (c2 >= 0x91 && c2 <= 0xFE) t = c2 - 0x91 + 78;
        else return -1;
        t = _utf8_symtbl[c1 - 0xD8][t];
        return t ? t : -1;
    }

    if (code == FILLCODE) return 0x3000;   /* As the codecs of Python */

    cho = cho2idx[(code >> 10) & 31];
    jung = jung2idx[(code >> 5) & 31];
    jong = jong2idx[code & 31];
    if (((code >> 10) & 31) != 1 && cho < 0) return -1;
    if (((code >> 5) & 31) != 2 && jung < 0) return -1;
    if (jong < 0) return -1;

    if (cho >= 0 && jung >= 0)                      /* A syllable */
        return HANGULBASE + (cho * 21 + jung) * 28 + jong;
    if (cho >= 0 && jung < 0 && jong == 0)          /* A letter   */
        return COMPATBASE + cho2compat[cho];
    if (cho < 0 && jung >= 0 && jong == 0)
        return VOWELBASE + jung;
    if (cho < 0 && jung < 0 && jong > 0)
        return COMPATBASE + jong2compat[jong];
    return -1;
}

int code_ucstohan(long ucs, byte *dest)
{
    unsigned code;

    if (ucs < 0) return 0;
    if (ucs < 0x80) {
        dest[0] = (byte)ucs;
        return 1;
    }

    if (ucs >= HANGULBASE && ucs < HANGULBASE + NHANGUL) {
        int n = (int)(ucs - HANGULBASE);

        code = 0x8000 | (idx2cho[n / (21 * 28)] << 10) |
               (idx2jung[n / 28 % 21] << 5) | idx2jong[n % 28];
    } else if (ucs >= COMPATBASE && ucs <= 0x3163) {
        int n = (int)(ucs - COMPATBASE), i;

        code = 0;
        if (ucs >= VOWELBASE)
            code = 0x8000 | (1 << 10) | (idx2jung[ucs - VOWELBASE] << 5) | 1;
        else {
            for (i = 0; i < 19; i++)
                if (cho2compat[i] == n) {
                    code = 0x8000 | (idx2cho[i] << 10) | (2 << 5) | 1;
                    break;
                }
            if (code == 0)
                for (i = 1; i < 28; i++)
                    if (jong2compat[i] == n) {
                        code = 0x8000 | (1 << 10) | (2 << 5) | idx2jong[i];
                        break;
                    }
        }
        if (code == 0) return 0;
    } else if (ucs == 0x3164) {     /* Hangul filler */
        code = FILLCODE;
    } else {
        int lo = 0, hi = _utf8_nrevtbl - 1;

        code = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;

            if (_utf8_revtbl[mid][0] == ucs) {
                code = _utf8_revtbl[mid][1];
                break;
            }
            if (_utf8_revtbl[mid][0] < ucs) lo = mid + 1;
            else hi = mid - 1;
        }
        if (code == 0) return 0;
    }
    dest[0] = code >> 8;
    dest[1] = code & 0xFF;
    return 2;
}


/** Strings ****************************************************************/

/* Put n bytes if they fit (the final '\0' is kept in mind) */

static int put(byte *dest, size_t *len, size_t destsize, const byte *s,
               int n)
{
    int i;

    if (dest != NULL) {
        if (*len + n + 1 > destsize) return 0;
        for (i = 0; i < n; i++) dest[*len + i] = s[i];
    }
    *len += n;
    return 1;
}

static void end(byte *dest, size_t len, size_t destsize)
{
    if (dest != NULL && destsize > 0)
        dest[len < destsize ? len : destsize - 1] = '\0';
}

size_t code_hantoutf8(byte *dest, const byte *src, size_t destsize)
{
    size_t len = 0;
    byte buf[4];
    long u;
    int n;

    while (*src) {
        if (*src < 0x80) {
            u = *src++;
        } else if (src[1] == '\0') {
            u = -1, src++;
        } else {
            u = code_hantoucs(src[0], src[1]);
            src += 2;
        }
        if (u < 0) u = UTF8_BADCHAR;
        if (u < 0x80) buf[0] = (byte)u, n = 1;
        else if (u < 0x800) {
            buf[0] = 0xC0 | (byte)(u >> 6);
            buf[1] = 0x80 | (byte)(u & 0x3F);
            n = 2;
        } else {
            buf[0] = 0xE0 | (byte)(u >> 12);
            buf[1] = 0x80 | (byte)((u >> 6) & 0x3F);
            buf[2] = 0x80 | (byte)(u & 0x3F);
            n = 3;
        }
        if (!put(dest, &len, destsize, buf, n)) break;
    }
    end(dest, len, destsize);
    return len;
}

/* Decode one UTF-8 character; -1 if it is not valid */

static long getucs(const byte **sp)
{
    const byte *s = *sp;
    long u;
    int n, i;

    if (s[0] < 0x80) {
        *sp = s + 1;
        return s[0];
    }
    if ((s[0] & 0xE0) == 0xC0) u = s[0] & 0x1F, n = 1;
    else if ((s[0] & 0xF0) == 0xE0) u = s[0] & 0x0F, n = 2;
    else if ((s[0] & 0xF8) == 0xF0) u = s[0] & 0x07, n = 3;
    else {
        *sp = s + 1;
        return -1;
    }
    for (i = 1; i <= n; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            *sp = s + i;
            return -1;
        }
        u = (u << 6) | (s[i] & 0x3F);
    }
    *sp = s + n + 1;
    return u;
}

size_t code_utf8tohan(byte *dest, const byte *src, size_t destsize)
{
    size_t len = 0;
    byte buf[2];
    long u;
    int n;

    if (src[0] == 0xEF && src[1] == 0xBB && src[2] == 0xBF)
        src += 3;  /* Byte order mark */

    while (*src) {
        u = getucs(&src);

        /* Hangul letters in decomposed form: initial [medial [final]] */

        if (u >= 0x1100 && u <= 0x11FF) {
            const byte *p = src;
            int cho = 1, jung = 2, jong = 1;
            long v;

            if (u <= 0x1112) {
                cho = idx2cho[u - 0x1100];
                v = getucs(&p);
                if (v >= 0x1161 && v <= 0x1175) u = v, src = p;
            }
            if (u >= 0x1161 && u <= 0x1175) {
                jung = idx2jung[u - 0x1161];
                p = src;
                v = getucs(&p);
                if (v >= 0x11A8 && v <= 0x11C2) u = v, src = p;
            }
            if (u >= 0x11A8 && u <= 0x11C2) jong = idx2jong[u - 0x11A8 + 1];
            if (cho == 1 && jung == 2 && jong == 1) u = -1;
            else {
                unsigned code = 0x8000 | (cho << 10) | (jung << 5) | jong;

                buf[0] = code >> 8, buf[1] = code & 0xFF;
                if (!put(dest, &len, destsize, buf, 2)) break;
                continue;
            }
        }

        n = code_ucstohan(u, buf);
        if (n == 0) buf[0] = UTF8_BADCHAR, n = 1;
        if (!put(dest, &len, destsize, buf, n)) break;
    }
    end(dest, len, destsize);
    return len;
}

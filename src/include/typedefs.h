/*
 *      File TYPEDEFS.H
 *      Type Definitions
 *      '92.2.5
 *      '95.5.2
 *      '96.1.8
 *      Written by Inkeon Lim
 *
 *      DJGPP port: 32-bit flat model, see hlcompat.h
 */


#ifndef _TYPEDEFS_H_
#define _TYPEDEFS_H_

#ifndef _HLCOMPAT_H_
    #include "hlcompat.h"
#endif


/** Macro constants ********************************************************/

#ifndef NOERROR
    #define NOERROR 0     /* No error occured      */
    #define ERROR   (-1)  /* Generic error occured */
#endif

#ifdef __cplusplus
    #define __CPPARGS ...
#else
    #define __CPPARGS
#endif


/** Type definitions *******************************************************/

typedef signed char shortbool;

#ifndef __cplusplus
    #undef bool
    #undef false
    #undef true
    typedef enum {false, true} bool;
#endif

#ifdef __cplusplus
    typedef char hchar;
#else
    typedef unsigned char hchar;
#endif

typedef unsigned char uchar;

#ifdef __cplusplus
    typedef char byte;
#else
    typedef unsigned char byte;
#endif

/* "word" was the 16-bit unsigned int of the real mode compilers. */
/* It stays 16 bits wide so that code tables, font file headers   */
/* and wrap-around arithmetic keep their original meaning.        */

typedef unsigned short word;
typedef unsigned long longword;

#endif

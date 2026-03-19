#ifndef __CFGPINS
#define __CFGPINS


#include "types.h"
/* #define PINSEL0 (*((vu32 *)0xe002c000))
#define PINSEL1 (*((vu32 *)0xe002c004))
#define PINSEL2 (*((vu32 *)0xe002c014))		   */
#define FUN1 0
#define FUN2 1
#define FUN3 2
#define FUN4 3
//#define CPGPIN(PINSEL,BIT,FUN) (PINSEL=(((PINSEL)&(~(3<<BIT)))|(FUN<<BIT)))
#define CFGPIN(WORD,PIN,FUN) \
				WORD=(PIN<16)?\
				((WORD&(~(3<<(PIN*2))))|(FUN<<(PIN*2))):\
				((WORD&(~(3<<((PIN-16)*2))))|(FUN<<((PIN-16)*2)))


#endif


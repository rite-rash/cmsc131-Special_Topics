#ifndef GAME_H
#define GAME_H

#include "shared/cdecl.h"

/* Every NASM routine C calls is declared here with PRE/POST_CDECL.
   Temporary: remove with src/asm/build_test.asm. */
int PRE_CDECL build_test(void) POST_CDECL;

#endif
#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "shared/cdecl.h"

/* Implemented in NASM: src/asm/leaderboard_rank.asm */
int PRE_CDECL leaderboard_rank(int *scores, int count, int max, int score) POST_CDECL;

#endif
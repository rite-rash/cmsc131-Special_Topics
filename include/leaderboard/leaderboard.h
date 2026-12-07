#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <stdbool.h>
#include "shared/cdecl.h"

#define LEADERBOARD_MAX 10
#define LB_NAME_MAX 15
#define LEADERBOARD_FILE "leaderboard.txt"

typedef struct {
    int  scores[LEADERBOARD_MAX];                     /* scores stored back-to-back so NASM can step through them */
    char names[LEADERBOARD_MAX][LB_NAME_MAX + 1];
    int  count;                                       /* valid entries, highest first */
} Leaderboard;

/* implemented in NASM: src/asm/leaderboard_rank.asm */
int PRE_CDECL leaderboard_rank(int *scores, int count, int max, int score) POST_CDECL;

void leaderboard_load(Leaderboard *lb, const char *path);   /* missing file = empty board */
bool leaderboard_save(const Leaderboard *lb, const char *path);
/* returns the 0-based rank, or -1 if the score didn't make the board. */
int  leaderboard_insert(Leaderboard *lb, const char *name, int score);

#endif
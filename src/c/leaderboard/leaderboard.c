#include "leaderboard/leaderboard.h"
#include <stdio.h>
#include <string.h>

int leaderboard_insert(Leaderboard *lb, const char *name, int score) {
    /* NASM decides where the score belongs; C only shifts and copies. */
    int pos = leaderboard_rank(lb->scores, lb->count, LEADERBOARD_MAX, score);
    if (pos < 0) return -1;

    /* shift lower entries down one slot; if the board is full, the last entry falls off the end. */
    int last = (lb->count < LEADERBOARD_MAX) ? lb->count : LEADERBOARD_MAX - 1;
    for (int i = last; i > pos; i--) {
        lb->scores[i] = lb->scores[i - 1];
        strcpy(lb->names[i], lb->names[i - 1]);
    }

    lb->scores[pos] = score;
    strncpy(lb->names[pos], name, LB_NAME_MAX);
    lb->names[pos][LB_NAME_MAX] = '\0';        /* strncpy may not terminate */
    if (lb->count < LEADERBOARD_MAX) lb->count++;
    return pos;
}

void leaderboard_load(Leaderboard *lb, const char *path) {
    lb->count = 0;
    FILE *f = fopen(path, "r");
    if (!f) return;                             /* first run: no file yet */

    /* File format: one "score name" pair per line. 
        Names have no spaces (start screen only allows letters, digits and _). 
        Re-inserting each line keeps the board sorted even if the file was edited by hand. */
    int score;
    char name[LB_NAME_MAX + 1];
    while (fscanf(f, "%d %15s", &score, name) == 2)
        leaderboard_insert(lb, name, score);
    fclose(f);
}

bool leaderboard_save(const Leaderboard *lb, const char *path) {
    FILE *f = fopen(path, "w");
    if (!f) return false;
    for (int i = 0; i < lb->count; i++)
        fprintf(f, "%d %s\n", lb->scores[i], lb->names[i]);
    fclose(f);
    return true;
}
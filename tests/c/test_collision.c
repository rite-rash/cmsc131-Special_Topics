#include <assert.h>
#include <stdio.h>
#include "shared/game_state.h"

#define SNAKE_LEN 6

// head (10,5), body (9,5) (8,5) (7,5) (6,5) (5,5)
static void make_snake(GameState *s) {
    game_init(s);                                    // fresh grid, is_game_over = 0
    s->snake_length = SNAKE_LEN;
    for (int i = 0; i < SNAKE_LEN; i++) {
        s->snake_x[i] = 10 - i;
        s->snake_y[i] = 5;
    }
}

static int is_body_cell(const GameState *s, int x, int y) {
    for (int i = 1; i < SNAKE_LEN; i++)
        if (s->snake_x[i] == x && s->snake_y[i] == y) return 1;
    return 0;
}

int main(void) {
    GameState s;
    int walls = 0, bodies = 0, safe = 0;

    // checks collision with every wall cell
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int border = (x == 0 || y == 0 || x == GRID_WIDTH - 1 || y == GRID_HEIGHT - 1);
            if (!border) continue;
            make_snake(&s);
            s.snake_x[0] = x;
            s.snake_y[0] = y;
            check_collision(&s);
            assert(s.is_game_over == 1);
            walls++;
        }
    }

    // checks collision with every body cell (
    for (int i = 1; i < SNAKE_LEN; i++) {
        make_snake(&s);
        s.snake_x[0] = s.snake_x[i];
        s.snake_y[0] = s.snake_y[i];
        check_collision(&s);
        assert(s.is_game_over == 1);
        bodies++;
    }

    // checks that every non-wall, non-body cell is safe 
    for (int y = 1; y < GRID_HEIGHT - 1; y++) {
        for (int x = 1; x < GRID_WIDTH - 1; x++) {
            make_snake(&s);
            if (is_body_cell(&s, x, y)) continue;    // collision with body cell, already tested above
            s.snake_x[0] = x;
            s.snake_y[0] = y;
            check_collision(&s);
            assert(s.is_game_over == 0);
            safe++;
        }
    }

    printf("collision tests passed: %d wall cells, %d body cells, %d safe cells\n",
        walls, bodies, safe);
    return 0;
}
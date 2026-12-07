#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "shared/game_state.h"

int main(void) {
    GameState s;
    memset(&s, 0xFF, sizeof s);          // filled with junk so we can see if it initialized properly
    game_init(&s);

    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int border = (x == 0 || y == 0 || x == GRID_WIDTH - 1 || y == GRID_HEIGHT - 1);
            assert(s.grid[y][x] == (border ? CELL_WALL : CELL_EMPTY));
        }
    }
    assert(s.is_win == 0);
    assert(s.is_game_over == 0);

    printf("grid tests passed\n");
    return 0;
}
// struct matches the layout of the game_state_offsets.asm
 
#ifndef SNAKE_GAME_STATE_H
#define SNAKE_GAME_STATE_H

#include <stdint.h>

#define GRID_HEIGHT      20
#define GRID_WIDTH       20
#define MAX_SNAKE_LENGTH (GRID_WIDTH * GRID_HEIGHT)

#define CELL_EMPTY       0
#define CELL_WALL        1
#define CELL_FRUIT       2
#define CELL_SNAKE       3

#define GO_UP            0
#define GO_DOWN          1
#define GO_LEFT          2
#define GO_RIGHT         3

// nasm byte offsets to c variables 

// NOTE: with each feature in the game, there may be more offsets added to game_state_offsets.asm, 
// so this will be updated accordingly.
typedef struct {
    int32_t score;                          // Offset 0
    int32_t max_length;                     // Offset 4
    int32_t snake_length;                   // Offset 8
    int32_t current_dir;                    // Offset 12
    int32_t next_dir;                       // Offset 16
    int32_t fruit_x;                        // Offset 20
    int32_t fruit_y;                        // Offset 24
    int32_t snake_x[MAX_SNAKE_LENGTH];      // Offset 28
    int32_t snake_y[MAX_SNAKE_LENGTH];      // Offset 1628
    uint8_t grid[GRID_HEIGHT][GRID_WIDTH];  // Offset 3228
    uint8_t is_win;                         // Offset 3628
    uint8_t is_game_over;                   // Offset 3629
    uint8_t  _pad[2];                       // Offset 3630 (2 bytes padding to align the next var to a 4-byte boundary)
    uint32_t seed;                          // Offset 3632
} GameState;

// C funcs that match nasm funcs and args
// NOTE: placeholder arguments for now, will be updated as more nasm functions are pushed

extern int  build_test(void);                               // temp
extern void game_init(GameState *state);                    // temp
extern void set_direction(GameState *state, int32_t dir);   // temp
extern void move_snake(GameState *state);                   // temp
extern void check_collision(GameState *state);              // temp
extern void eat_fruit(GameState *state);                    // MATCHED
extern void check_win(GameState *state);                    // MATCHED
extern void spawn_fruit(GameState *state);                  // MATCHED

#endif

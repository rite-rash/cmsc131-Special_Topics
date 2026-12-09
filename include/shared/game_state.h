// --- guard that prevents file from being compiled more than once
#ifndef GAME_STATE_H                  //check flag, define if false
#define GAME_STATE_H                  //flag 



// --- dependencies needed
#include <stdint.h>         // for int32_t


// --- constants and enums
//grid and snake's max len
#define GRID_HEIGHT                     20
#define GRID_WIDTH                      20
#define MAX_SNAKE_LENGTH            (GRID_WIDTH - 2) * (GRID_HEIGHT - 2)

// cell types
#define CELL_EMPTY                      0
#define CELL_WALL                       1
#define CELL_FRUIT                      2
#define CELL_SNAKE                      3   

//directions
#define GO_UP                           0
#define GO_DOWN                         1
#define GO_LEFT                         2
#define GO_RIGHT                        3


// --- data struc and func prototypes

typedef struct{
    //4 bytes
    int32_t score;                          //offset: 0
    int32_t max_length;                      //offset: 4
    int32_t snake_length;                     //offset: 8
    int32_t current_direction;              //offset: 12
    int32_t next_direction;                  //offset: 16
    int32_t fruit_x;                        //offset: 20
    int32_t fruit_y;                        //offset: 24
    int32_t snake_x[MAX_SNAKE_LENGTH];        //offset 28 then occupies 1600bytes (400x4)
    int32_t snake_y[MAX_SNAKE_LENGTH];        //offset: 1628 then next occupies 1600 again

    //1 byte
    uint8_t grid[GRID_HEIGHT][GRID_WIDTH];  //offset: 3228 then occupies 400bytes (20x20) * 1
    uint8_t is_win;                         //offset: 3628
    uint8_t is_game_over;                   //offset: 3629
    uint32_t seed;                          //offset: 3632

} GameState;


extern void game_init(GameState *state);
extern void move_snake(GameState *state);
extern void check_collision(GameState *state);
extern void spawn_fruit(GameState *state);



#endif
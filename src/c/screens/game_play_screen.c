#include "screens/screens.h"
#include "shared/game_state.h"
#include "input/input.h"
#include "rendering/renderer.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h> // temporary while spawn_fruit.asm hasnt been implemented

/* snake moves once every 0.15s (approx 6.6 tiles/sec) */
#define MOVE_INTERVAL 0.15f

static GameState state;
static float move_timer;

void game_play_screen_enter(AppContext *ctx) {
    (void)ctx;
    memset(&state, 0, sizeof(state));
    move_timer = 0.0f;

    /* temp random fruit w/o using NASM*/
    srand((unsigned int)time(NULL));

    /* use finished NASM*/
    game_init(&state);
    spawn_fruit(&state);

    /* Fallback starting snake in case game_init.asm only sets border walls so far */
    if (state.snake_length <= 0) {
        state.snake_length = 3;
        state.max_length = (GRID_WIDTH - 2) * (GRID_HEIGHT - 2);
        state.current_direction = GO_RIGHT;
        state.next_direction = GO_RIGHT;

        state.snake_x[0] = 10; state.snake_y[0] = 10; /* head */
        state.snake_x[1] = 9;  state.snake_y[1] = 10; /* body */
        state.snake_x[2] = 8;  state.snake_y[2] = 10; /* tail */
    }
}

ScreenId game_play_screen_frame(AppContext *ctx, const GameSprites *sprites) {
    // poll directional input EVERY render frame
    input_poll_gameplay(&state);

    /* TEMP DEBUG: test screen flow, score/win handoff, and head directions
       before movement.asm & collision.asm are linked */

            if (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD)) {
                state.score += 10;                  /* test score increment */
            }
            if (IsKeyPressed(KEY_K)) {
                state.is_game_over = 1;             /* trigger Game Over, End Screen */
            }
            if (IsKeyPressed(KEY_V)) {
                state.is_win = 1;                   /* trigger You Win, End Screen */
            }
            state.current_direction = state.next_direction; /* preview head rotation live */

            // fixed timestep accumulator for grid movement
            move_timer += GetFrameTime();
            while (move_timer >= MOVE_INTERVAL) {
                move_timer -= MOVE_INTERVAL;

        /* TODO: uncomment block  abovve once movement.asm and & collision.asm are linked
        move_snake(&state);
        check_collision(&state);
        */
    }

    // check flags after game play is done
    if (state.is_game_over || state.is_win) {
        ctx->final_score = state.score;
        ctx->won = (state.is_win != 0);
        return SCREEN_END;
    }

    /* render current board state */
    BeginDrawing();
    renderer_draw_gameplay(&state, sprites);
    EndDrawing();

    return SCREEN_PLAY;
}

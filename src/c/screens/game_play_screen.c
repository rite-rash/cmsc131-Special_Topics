#include "screens/screens.h"
#include "shared/game_state.h"
#include "input/input.h"
#include "rendering/renderer.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* snake moves once every 0.15s (approx 6.6 tiles/sec) */
#define MOVE_INTERVAL 0.15f

static GameState state;
static float move_timer;

void game_play_screen_enter(AppContext *ctx) {
    (void)ctx;
    move_timer = 0.0f;

    game_init(&state);
    spawn_fruit(&state);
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

        /* TODO: remove block  abovve once movement.asm and & collision.asm are linked then
        // uncomment the following two lines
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

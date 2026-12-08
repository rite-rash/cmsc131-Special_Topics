#include "screens/screens.h"
#include "shared/game_state.h"
#include "input/input.h"
#include "rendering/renderer.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* snake moves once every 0.15s (approx 6.6 tiles/sec) */
#define MOVE_INTERVAL 0.20f
#define GAME_OVER_DELAY 0.80f 

static GameState state;
static float move_timer;
static float game_over_timer;

void game_play_screen_enter(AppContext *ctx) {
    (void)ctx;
    move_timer = 0.0f;
    game_over_timer = 0.0f;

    game_init(&state);
}


ScreenId game_play_screen_frame(AppContext *ctx, const GameSprites *sprites) {
    // briefly freeze screen if game over
    if (state.is_game_over) {
        game_over_timer += GetFrameTime();
        if (game_over_timer >= GAME_OVER_DELAY) {
            ctx->final_score = state.score;
            ctx->won = false;
            return SCREEN_END;
        }

        BeginDrawing();
        renderer_draw_gameplay(&state, sprites);
        EndDrawing();
        return SCREEN_PLAY;
    }
    
    // poll directional input EVERY render frame
    input_poll_gameplay(&state);

    float dt = GetFrameTime();
    if (dt > MOVE_INTERVAL) {
        dt = MOVE_INTERVAL;
    }
    move_timer += dt;

    /* TEMP TEST: press G to simulate eating fruit */
    if (IsKeyPressed(KEY_G) && state.snake_length < MAX_SNAKE_LENGTH) {
        int last = state.snake_length - 1;
        state.snake_x[state.snake_length] = state.snake_x[last];
        state.snake_y[state.snake_length] = state.snake_y[last];
        state.snake_length++;
        state.score += 10;
    }

    
    if (move_timer >= MOVE_INTERVAL) {
        move_timer -= MOVE_INTERVAL;
        move_snake(&state);
        check_collision(&state);
    }

    if (move_timer >= MOVE_INTERVAL) {
        move_timer -= MOVE_INTERVAL;
        move_snake(&state);
        check_collision(&state);
    }

    // check flags after game play is done
    if (state.is_win) {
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

#include "screens/screens.h"
#include "shared/game_state.h"
#include "input/input.h"
#include "rendering/renderer.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* snake moves once every 0.20s (5 tiles/sec) */
#define MOVE_INTERVAL 0.20f
#define GAME_OVER_DELAY 2.6f 

static GameState state;
static float move_timer;
static float game_over_timer;
static bool gameover_sfx_played;


// audio, loaded once on the first visit to this screen
static Sound sfx_eat, sfx_bonk, sfx_gameover, sfx_win;
static bool sfx_loaded = false;


void game_play_screen_enter(AppContext *ctx) {
    (void)ctx;
    move_timer = 0.0f;
    game_over_timer = 0.0f;
    gameover_sfx_played = false;

    if (!sfx_loaded) {
        sfx_eat      = LoadSound("assets/audio/sfx_eat.wav");
        sfx_bonk     = LoadSound("assets/audio/sfx_bonk.wav");
        sfx_gameover = LoadSound("assets/audio/sfx_gameover.wav");
        sfx_win      = LoadSound("assets/audio/sfx_win.wav");
        sfx_loaded = true;
    }

    game_init(&state);
}

void game_play_screen_unload(void) {
    if (!sfx_loaded) return;
    UnloadSound(sfx_eat);
    UnloadSound(sfx_bonk);
    UnloadSound(sfx_gameover);
    UnloadSound(sfx_win);
    sfx_loaded = false;
}


ScreenId game_play_screen_frame(AppContext *ctx, const GameSprites *sprites) {
    // briefly freeze screen if game over
    if (state.is_game_over) {
        game_over_timer += GetFrameTime();

        // let the bonk finish, then play the game over sound once
        if (!gameover_sfx_played && game_over_timer >= 0.6f) {
            PlaySound(sfx_gameover);
            gameover_sfx_played = true;
        }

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
    
    if (move_timer >= MOVE_INTERVAL) {
        move_timer -= MOVE_INTERVAL;

        int score_before = state.score;     // eat sound; the NASM code raises the score when fruit is eaten

        move_snake(&state);
        check_collision(&state);

        // sound effects; game over, or eat when the score went up
        if (state.is_game_over) {
            PlaySound(sfx_bonk);
        } else if (state.score > score_before && !state.is_win) {
            PlaySound(sfx_eat);
        }
    }

    // check flags after game play is done
    if (state.is_win) {
        PlaySound(sfx_win);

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

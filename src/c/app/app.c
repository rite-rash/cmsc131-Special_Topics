#include "app/app.h"
#include "rendering/renderer.h"
#include "shared/game_state.h"
#include "raylib.h"
#include <string.h>

#include "screens/screens.h"

bool app_init(AppContext *ctx) {
    memset(ctx, 0, sizeof *ctx);
    ctx->current = SCREEN_START;

    InitWindow(WINDOW_W, WINDOW_H, "SSSSecret");
    InitAudioDevice();
    if (!IsWindowReady()) return false;
    SetTargetFPS(60);
    return true;
}

void app_run(AppContext *ctx) {
    GameSprites sprites = renderer_load_sprites();
    ScreenId prev = SCREEN_QUIT;

    // audio
    Music bgm_menu = LoadMusicStream("assets/audio/bgm_menu.mp3");
    Music bgm_play = LoadMusicStream("assets/audio/bgm_play.mp3");
    SetMusicVolume(bgm_menu, 0.3f);
    SetMusicVolume(bgm_play, 0.3f);

    while (!WindowShouldClose() && ctx->current != SCREEN_QUIT) {
        UpdateMusicStream(bgm_menu);
        UpdateMusicStream(bgm_play);

        if (ctx->current != prev) {
            // switch bgm when the screen changes
            if (ctx->current == SCREEN_PLAY) {
                StopMusicStream(bgm_menu);
                PlayMusicStream(bgm_play);
            } else {
                // entering start/end from play (or first frame)
                StopMusicStream(bgm_play);
                if (!IsMusicStreamPlaying(bgm_menu)) PlayMusicStream(bgm_menu);
            }

            prev = ctx->current;
            if (ctx->current == SCREEN_START) {
            start_screen_enter(ctx);
            } else if (ctx->current == SCREEN_PLAY) {
                game_play_screen_enter(ctx);
            } else if (ctx->current == SCREEN_END) {
                end_screen_enter(ctx);
            }
        }

        if (ctx->current == SCREEN_START) {
            ctx->current = start_screen_frame(ctx);
        } else if (ctx->current == SCREEN_PLAY) {
            ctx->current = game_play_screen_frame(ctx, &sprites);
        } else if (ctx->current == SCREEN_END) {
            ctx->current = end_screen_frame(ctx);
        }
    }

    renderer_unload_sprites(&sprites);
    game_play_screen_unload();
    UnloadMusicStream(bgm_menu);
    UnloadMusicStream(bgm_play);
}

void app_shutdown(void) {
    CloseAudioDevice();
    CloseWindow();
}
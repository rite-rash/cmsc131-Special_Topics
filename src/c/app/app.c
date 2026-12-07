#include "app/app.h"
#include "game/game.h"
#include "rendering/renderer.h"
#include "shared/game_state.h"
#include "raylib.h"
#include <string.h>

#include "screens/screens.h"

bool app_init(AppContext *ctx) {
    memset(ctx, 0, sizeof *ctx);
    ctx->current = SCREEN_START;

    InitWindow(WINDOW_W, WINDOW_H, "SSSSecret");
    if (!IsWindowReady()) return false;
    SetTargetFPS(60);
    return true;
}

void app_run(AppContext *ctx) {
    // int build_result = build_test();
    GameSprites sprites = renderer_load_sprites();
    ScreenId prev = SCREEN_QUIT;
    
        while (!WindowShouldClose() && ctx->current != SCREEN_QUIT) {
            if (ctx->current != prev) {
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
    }

void app_shutdown(void) {
    CloseWindow();
}
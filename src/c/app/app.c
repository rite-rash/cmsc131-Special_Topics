#include "app/app.h"
#include "game/game.h"
#include "raylib.h"
#include <string.h>

bool app_init(AppContext *ctx) {
    memset(ctx, 0, sizeof *ctx);
    ctx->current = SCREEN_START;

    InitWindow(WINDOW_W, WINDOW_H, "SSSSecret");
    if (!IsWindowReady()) return false;
    SetTargetFPS(60);
    return true;
}

void app_run(AppContext *ctx) {
    int build_result = build_test();
    
    while (!WindowShouldClose() && ctx->current != SCREEN_QUIT) {
        /* TODO: dispatch on ctx->current to the start / play / end screens.
           Each screen: update, draw, return the next ScreenId. */
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("SSSSecret", WINDOW_W/2 - MeasureText("SSSSecret", 60)/2,
                 WINDOW_H/2 - 30, 60, DARKBROWN);
        DrawText(TextFormat("NASM build test: %d", build_result), 20, 20, 20, DARKGRAY);
        EndDrawing();
    }
}

void app_shutdown(void) {
    CloseWindow();
}
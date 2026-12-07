#include "app/app.h"
#include "game/game.h"
#include "rendering/renderer.h"
#include "shared/game_state.h"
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

        /* TEMP grid visualization (not enabled): to see the grid, replace 
        block below with the following code:
                BeginDrawing();
                renderer_draw_gameplay(&state, &sprites);   // draws grid
                DrawText(TextFormat("NASM build test: %d", build_result), 20, 20, 20, DARKGRAY);
                EndDrawing();

        And add this before the while loop:
            GameState state;
            memset(&state, 0, sizeof state);
            game_init(&state);
            GameSprites sprites = {0};

        Includes are already added in at the top:
            #include "rendering/renderer.h"
            #include "shared/game_state.h"

        TODO: remove this block when the real screens are implemented */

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
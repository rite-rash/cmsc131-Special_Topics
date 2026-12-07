#include "app/app.h"
#include "leaderboard/leaderboard.h"
#include "raylib.h"

static Leaderboard lb;
static int my_rank;                             /* -1 if the score didn't qualify */

void end_screen_enter(AppContext *ctx) {
    leaderboard_load(&lb, LEADERBOARD_FILE);
    my_rank = leaderboard_insert(&lb, ctx->player_name, ctx->final_score);

    if (my_rank >= 0) leaderboard_save(&lb, LEADERBOARD_FILE);   /* only save changes */
}

ScreenId end_screen_frame(AppContext *ctx) {
    ScreenId next = SCREEN_END;
    if (IsKeyPressed(KEY_ENTER)) next = SCREEN_PLAY;    /* play again, same name */
    if (IsKeyPressed(KEY_N))     next = SCREEN_START;   /* change name */
    if (IsKeyPressed(KEY_Q))     next = SCREEN_QUIT;

    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText(ctx->won ? "YOU WIN!" : "GAME OVER", 40, 30, 48, ctx->won ? DARKGREEN : MAROON);

    DrawText(TextFormat("%s - Score: %d", ctx->player_name, ctx->final_score), 40, 90, 24, DARKGRAY);
    if (my_rank >= 0)
        DrawText(TextFormat("New leaderboard rank: #%d", my_rank + 1), 40, 125, 20, DARKBLUE);

    DrawText("LEADERBOARD", 40, 175, 24, BLACK);
    for (int i = 0; i < lb.count; i++) {
        Color col = (i == my_rank) ? DARKBLUE : DARKGRAY;   /* highlight this run */
        int y = 210 + i * 28;
        DrawText(TextFormat("%d.", i + 1), 40, y, 20, col);
        DrawText(lb.names[i], 90, y, 20, col);
        DrawText(TextFormat("%d", lb.scores[i]), 300, y, 20, col);
    }
    if (lb.count == 0) DrawText("No scores yet.", 40, 210, 20, GRAY);

    DrawText("ENTER: play again   N: change name   Q: quit", 40, WINDOW_H - 40, 20, DARKGRAY);

    EndDrawing();
    return next;
}
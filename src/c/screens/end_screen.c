#include "app/app.h"
#include "leaderboard/leaderboard.h"
#include "raylib.h"

static Leaderboard lb;
static int my_rank;                             /* -1 if the score didn't qualify */

// color palette
static const Color GB_DARKER = {15,56,15,255};
static const Color GB_DARK = {48,98,48,255};
static const Color GB_LIGHT = {139,172,15,255};
static const Color GB_LIGHTER = {155,188,15,255};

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
    ClearBackground(GB_LIGHTER);

    DrawText(ctx->won ? "YOU WIN!" : "GAME OVER", 40, 30, 48, GB_DARKER);

    DrawText(TextFormat("%s - Score: %d", ctx->player_name, ctx->final_score), 40, 90, 24, GB_DARK);
    if (my_rank >= 0)
        DrawText(TextFormat("New leaderboard rank: #%d", my_rank + 1), 40, 125, 20, GB_DARK);

    DrawText("LEADERBOARD", 40, 175, 24, GB_DARKER);
    bool blink = (((int)(GetTime() * 3)) % 2) == 0; /* blink 3 times per second */
    for (int i = 0; i < lb.count; i++) { /* highlight this run */
        Color col = GB_DARK;
        int y = 210 + i * 28;
        
        if (i == my_rank) {
            Color bg = blink ? GB_DARKER : GB_LIGHT;
            col = blink ? GB_LIGHTER : GB_DARKER;
            DrawRectangle(48, y-3, WINDOW_W-96, 24, bg);
        }

        DrawText(TextFormat("%d.", i + 1), 56, y, 20, col);
        DrawText(lb.names[i], 106, y, 20, col);
        DrawText(TextFormat("%d", lb.scores[i]), 320, y, 20, col);
    }
    if (lb.count == 0) DrawText("No scores yet.", 40, 210, 20, GB_DARK);

    DrawText("ENTER: play again   N: change name   Q: quit", 40, WINDOW_H - 40, 20, GB_DARK);

    EndDrawing();
    return next;
}
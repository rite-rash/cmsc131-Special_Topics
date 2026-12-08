#include "app/app.h"
#include "raylib.h"
#include <string.h>

// color palette
static const Color GB_DARKER = {15,56,15,255};
static const Color GB_DARK = {48,98,48,255};
static const Color GB_LIGHT = {155,188,15,255};
static const Color GB_LIGHTER= {139,172,15,255};

static int len;                                 /* characters typed so far */

void start_screen_enter(AppContext *ctx) {
    len = (int)strlen(ctx->player_name);        /* keep the last name on replay */
}

ScreenId start_screen_frame(AppContext *ctx) {
    /* Raylib queues each key the player types; read them all out once per frame. */
    int c;
    while ((c = GetCharPressed()) > 0) {
        /* letters, digits and _ only, so the save file can be "score name". */
        bool ok = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
                  (c >= 'A' && c <= 'Z') || c == '_';
        if (ok && len < PLAYER_NAME_MAX) {
            ctx->player_name[len++] = (char)c;
            ctx->player_name[len] = '\0';
        }
    }

    if ((IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) && len > 0)
        ctx->player_name[--len] = '\0';

    ScreenId next = SCREEN_START;
    
    if (IsKeyPressed(KEY_ENTER) && len > 0) next = SCREEN_PLAY;   /* name required */

    BeginDrawing();
    ClearBackground(GB_LIGHTER);
    
    DrawText("SSSSecret", WINDOW_W/2 - MeasureText("SSSSecret", 60)/2, 120, 60, GB_DARKER);
    DrawText("Enter your name:", WINDOW_W/2 - 120, 260, 24, GB_DARK);
    DrawRectangle(WINDOW_W/2 - 150, 300, 300, 40, GB_LIGHT); // fill name box
    DrawRectangleLines(WINDOW_W/2 - 150, 300, 300, 40, GB_DARKER);
    DrawText(ctx->player_name, WINDOW_W/2 - 140, 308, 24, GB_DARKER);

    if (((int)(GetTime() * 2)) % 2 == 0)        /* blinking cursor */
        DrawText("_", WINDOW_W/2 - 140 + MeasureText(ctx->player_name, 24), 308, 24, GB_DARKER);
    DrawText("Press ENTER to start", WINDOW_W/2 - MeasureText("Press ENTER to start", 20)/2,
             370, 20, len > 0 ? GB_DARKER : GB_DARK);

    EndDrawing();
    return next;
}
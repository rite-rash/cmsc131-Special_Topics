#ifndef SCREENS_H
#define SCREENS_H

#include "app/app.h"
#include "rendering/renderer.h"

// declares all three screen enter and frame pairs

void start_screen_enter(AppContext *ctx);
ScreenId start_screen_frame(AppContext *ctx);

void game_play_screen_enter(AppContext *ctx);
ScreenId game_play_screen_frame(AppContext *ctx, const GameSprites *sprites);

void game_play_screen_unload(void);

void end_screen_enter(AppContext *ctx);
ScreenId end_screen_frame(AppContext *ctx);

#endif

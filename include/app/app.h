#ifndef APP_H
#define APP_H

#include <stdbool.h>

#define WINDOW_W 800
#define WINDOW_H 600
#define PLAYER_NAME_MAX 15

/* Which screen is active. */
typedef enum { SCREEN_START, SCREEN_PLAY, SCREEN_END, SCREEN_QUIT } ScreenId;

/* Data screens share, so they don't need globals. */
typedef struct {
    ScreenId current;
    char player_name[PLAYER_NAME_MAX + 1];
    int  final_score;
    bool won;
} AppContext;

bool app_init(AppContext *ctx);     /* open window; false on failure */
void app_run(AppContext *ctx);      /* main loop until quit */
void app_shutdown(void);            /* close window */

void     start_screen_enter(AppContext *ctx);   /* runs once, keeps the last name on replay */
ScreenId start_screen_frame(AppContext *ctx);   /* runs every frame (update + draw), returns next screen */

void     end_screen_enter(AppContext *ctx);     /* runs once, loads and updates the leaderboard */
ScreenId end_screen_frame(AppContext *ctx); 

#endif
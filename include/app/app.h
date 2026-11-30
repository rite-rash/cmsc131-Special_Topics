#ifndef APP_H
#define APP_H

#include <stdbool.h>

#define WINDOW_W 800
#define WINDOW_H 600
#define PLAYER_NAME_MAX 15

typedef enum { SCREEN_START, SCREEN_PLAY, SCREEN_END, SCREEN_QUIT } ScreenId;

typedef struct {
    ScreenId current;
    char player_name[PLAYER_NAME_MAX + 1];
    int  final_score;
    bool won;
} AppContext;

bool app_init(AppContext *ctx);
void app_run(AppContext *ctx);
void app_shutdown(void);

#endif
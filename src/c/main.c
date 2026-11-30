#include "app/app.h"

int main(void) {
    AppContext ctx;
    if (!app_init(&ctx)) return 1;
    app_run(&ctx);
    app_shutdown();
    return 0;
}
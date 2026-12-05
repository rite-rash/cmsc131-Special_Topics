#include "raylib.h"
#include "input/input.h"


// assuming input keys are wasd and arrow keys
void input_poll_gameplay(GameState *state) {
    // snake cannot go to opposite direction
    if ((IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP)) && state->current_direction != GO_DOWN) {
        state->next_direction = GO_UP;

    } else if ((IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN)) && state->current_direction != GO_UP) {
        state->next_direction = GO_DOWN;

    } else if ((IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT)) && state->current_direction != GO_RIGHT) {
        state->next_direction = GO_LEFT;

    } else if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) && state->current_direction != GO_LEFT) {
        state->next_direction = GO_RIGHT;

    }
}
//
bool input_is_confirm_pressed(void) {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

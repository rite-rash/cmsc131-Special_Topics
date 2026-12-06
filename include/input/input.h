#ifndef INPUT_H
#define INPUT_H

#include "stdbool.h"
#include "shared/game_state.h"

// headers for input functions
void input_poll_gameplay(GameState *state);
bool input_is_confirm_pressed(void);

#endif

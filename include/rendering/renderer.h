#ifndef RENDERER_H
#define RENDERER_H

#include "raylib.h"
#include "shared/game_state.h"


// all loaded sprites for the game
typedef struct {
    Texture2D head;
    Texture2D head_shock;
    Texture2D corner;
    Texture2D body;
    Texture2D tail;
    Texture2D fruit;
} GameSprites;

// func declarations
GameSprites renderer_load_sprites();

// sprites and state are pointers bc tthey are coded as structs
void renderer_draw_gameplay(const GameState *state, const GameSprites *sprites);
void renderer_unload_sprites(GameSprites *sprites);

#endif

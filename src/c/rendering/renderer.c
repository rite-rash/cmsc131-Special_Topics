#include "raylib.h"
#include "app/app.h"
#include "rendering/renderer.h"

#define TILE_SIZE 26
#define BOARD_X ((WINDOW_W - (GRID_WIDTH * TILE_SIZE))/ 2)  // 140px left margin
#define BOARD_Y 60

// color Scheme
static const Color GB_DARKER = {15,56,15,255};
// static const Color GB_DARK = {48,98,48,255};
static const Color GB_LIGHT = {155,188,15,255};
static const Color GB_LIGHTER= {139,172,15,255};

// -------- HELPERS --------

// draw sprites scaled to TILE_SIZE
void draw_sprite(Texture2D sprite, int grid_x, int grid_y, float rotation, bool flip_x) {
    // 0.01f inset to prevent clipping bc of nearest-neighbor sharp
    Rectangle src = {   flip_x? (float)sprite.width - 0.01f : 0.01f,
                        0.01f,
                        flip_x? -((float)sprite.width- 0.02f) : (float)sprite.width - 0.02f,
                        (float)sprite.height - 0.02f
                    };

    // center dest on tile for clean rotation
    Rectangle dest = {(float)(BOARD_X + grid_x * TILE_SIZE) + TILE_SIZE * 0.5f,
                        (float)(BOARD_Y + grid_y * TILE_SIZE + TILE_SIZE * 0.5f),
                        (float)TILE_SIZE, 
                        (float)TILE_SIZE};

    DrawTexturePro(sprite, src, dest, (Vector2){TILE_SIZE * 0.5f, TILE_SIZE * 0.5f}, rotation, WHITE);
}


GameSprites renderer_load_sprites() {
    GameSprites snake = {0}; // initialize all fields to zero

    // load the images
    snake.head = LoadTexture("assets/sprites/head_right.png");
    snake.head_shock = LoadTexture("assets/sprites/head_shock.png");
    snake.body = LoadTexture("assets/sprites/body.png");
    snake.corner = LoadTexture("assets/sprites/corner.png");
    snake.tail = LoadTexture("assets/sprites/tail.png");
    snake.fruit = LoadTexture("assets/sprites/fruit.png");

    // nearest neighbor filtering for pixel art
    SetTextureFilter(snake.head, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.head_shock, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.body, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.corner, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.tail, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.fruit, TEXTURE_FILTER_POINT);

    return snake;
}

// helper for direction and angle for sprites
void rotate_sprite(int dir, float *rotation, bool *flip_x){
    *rotation = 0.0f;
    *flip_x = false;
    switch (dir){
        case GO_LEFT:
            *flip_x = true;
            break;
        case GO_UP:
            *rotation = -90.0f;
            break;
        case GO_DOWN:
            *rotation = 90.0f;
            break;
        case GO_RIGHT:      //sprite already defaults here
            break;
        default:
            break;
    }
}

void renderer_draw_gameplay(const GameState *state, const GameSprites *sprites) {
   // initialize screen with lightest green
    ClearBackground(GB_LIGHTER);
    // draw the grid
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int px = BOARD_X + x * TILE_SIZE;
            int py = BOARD_Y + y * TILE_SIZE;

            // filled rectangle for walls, outlined rectangle for empty cells
            if (state->grid[y][x] == CELL_WALL) {
                DrawRectangle(px, py, TILE_SIZE, TILE_SIZE, GB_DARKER);
            } else {
                DrawRectangleLines(px, py, TILE_SIZE, TILE_SIZE, GB_LIGHT);
            }
        }
    }

    // draw fruit based on fruit x and y
    draw_sprite(sprites->fruit, state->fruit_x, state->fruit_y, 0.0f, false);

    // pick the correct head sprite based on the current direction

    // draw the dachshund segments
    // loop backwards to draw the tail first, then body, then head on top (prioritize head)
    for (int i = state->snake_length - 1; i >= 0; i--) {
        int x = state->snake_x[i];
        int y = state->snake_y[i];

        // defaults to head sprite and right direction
        int dir = state->current_direction;
        // swap head sprite to shock expression on game over
        Texture2D tex = (state->is_game_over) ? sprites->head_shock : sprites->head;
        // convert into rotation angle and x flip then render
        float seg_rot = 0.0f;
        bool seg_flip = false;

        // trailing segments
        if (i> 0) {
            // check orientation from segment that is ahead
            int dx_prev = state->snake_x[i-1]-x;
            int dy_prev = state->snake_y[i-1]-y;

            if (dx_prev < 0) {
                dir = GO_LEFT;
            }
            else if (dx_prev  > 0){
                dir = GO_RIGHT;
            }
            else if (dy_prev < 0) {
                dir = GO_UP;
            }
            else if (dy_prev > 0) {
                dir = GO_DOWN;
            }

            rotate_sprite(dir, &seg_rot, &seg_flip);

            // last index: tail sprite
            if (i == state->snake_length - 1) {
                tex = sprites->tail;
            } else { 
                // other indices (except 1st): body sprite or corner

                // calc sum neighbor vectors (ahead+behind) to detect 90-degree bends and corner quadrant
                int sx = dx_prev + (state->snake_x[i + 1] - x);
                int sy = dy_prev + (state->snake_y[i + 1] - y);

                if (sx != 0 && sy != 0) {
                    tex = sprites->corner;
                    seg_flip = false;
                    if (sx > 0 && sy > 0){
                        seg_rot = 0.0f;
                    } else if (sx < 0 && sy > 0) {
                        seg_rot = 90.0f;
                    } else if (sx < 0 && sy < 0) {
                        seg_rot = 180.0f;
                    } else {
                        seg_rot = -90.0f;
                    }
                } else {
                    tex = sprites->body;
                }
            }
        } else {
            // head rotation
            rotate_sprite(dir, &seg_rot, &seg_flip);
        }

        //check if game over so it wont draw it beyond wall
        if (i == 0 && state->is_game_over) {
            if (x < 1) {
                x = 1;
            }
            else if (x > GRID_WIDTH - 2) {
                x = GRID_WIDTH - 2;
            }
            if (y < 1) {
                y = 1;
            }
            else if (y > GRID_HEIGHT - 2) {
                y = GRID_HEIGHT - 2;
            }
        }
        draw_sprite(tex, x, y, seg_rot, seg_flip);
    }

    // score text
    DrawText(TextFormat("Score: %d", state->score), BOARD_X, 20, 24, GB_DARKER);
}

void renderer_unload_sprites(GameSprites *sprites) {
    UnloadTexture(sprites->head);
    UnloadTexture(sprites->head_shock);
    UnloadTexture(sprites->body);
    UnloadTexture(sprites->tail);
    UnloadTexture(sprites->fruit);
    UnloadTexture(sprites->corner);
}
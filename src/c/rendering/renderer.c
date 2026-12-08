#include "raylib.h"
#include "app/app.h"
#include "rendering/renderer.h"

#define TILE_SIZE 26
#define BOARD_X ((WINDOW_W - (GRID_WIDTH * TILE_SIZE))/ 2)  // 140px left margin
#define BOARD_Y 60

// color Scheme
static const Color GB_DARKER = {15,56,15,255};
// static const Color GB_DARK = {48,98,48,255};
static const Color GB_LIGHT = {139,172,15,255};
static const Color GB_LIGHTER= {155,188,15,255};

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
    snake.head_right = LoadTexture("assets/sprites/head_right.png");
    snake.body = LoadTexture("assets/sprites/body.png");
    snake.tail = LoadTexture("assets/sprites/tail.png");
    snake.fruit = LoadTexture("assets/sprites/fruit.png");

    // nearest neighbor filtering for pixel art
    SetTextureFilter(snake.head_right, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.body, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.tail, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.fruit, TEXTURE_FILTER_POINT);

    snake.head_up = snake.head_right;
    snake.head_down = snake.head_right;
    snake.head_left = snake.head_right ;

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
    Texture2D curr_head = sprites->head_right;
    switch (state->current_direction) {
        case GO_UP:
            curr_head = sprites->head_up;
            break;
        case GO_DOWN:
            curr_head = sprites->head_down;
            break;
        case GO_LEFT:
            curr_head = sprites->head_left;
            break;
        case GO_RIGHT:
            curr_head = sprites->head_right;
            break;
        default:
            curr_head = sprites->head_right; // default to right if unknown direction, for some reason
            break;
    }

    // draw the dachshund segments
    // loop backwards to draw the tail first, then body, then head on top (prioritize head)
    for (int i = state->snake_length - 1; i >= 0; i--) {
        int x = state->snake_x[i];
        int y = state->snake_y[i];

        // defaults to head sprite and right direction
        int dir = state->current_direction;
        Texture2D tex = sprites->head_right;

        // trailing segments
        if (i> 0) {
            // check orientation from segment that is ahead
            int dx = state->snake_x[i-1]-x;
            int dy = state->snake_y[i-1]-y;

            if (dx < 0) {
                dir = GO_LEFT;
            }
            else if (dx > 0){
                dir = GO_RIGHT;
            }
            else if (dy < 0) {
                dir = GO_UP;
            }
            else if (dy > 0) {
                dir = GO_DOWN;
            } /* down */

            // last index: tail sprite, other indices (except 1st): body sprite
            tex = (i == state->snake_length - 1) ? sprites->tail : sprites->body;
        }

        // convert into rotation angle and x flip then render
        float seg_rot = 0.0f;
        bool seg_flip = false;

        rotate_sprite(dir, &seg_rot, &seg_flip);
        draw_sprite(tex, x, y, seg_rot, seg_flip);
    }

    // score text
    DrawText(TextFormat("Score: %d", state->score), BOARD_X, 20, 24, GB_DARKER);
}

void renderer_unload_sprites(GameSprites *sprites) {
    UnloadTexture(sprites->head_right);
    // UnloadTexture(sprites->head_left);
    // UnloadTexture(sprites->head_down);
    // UnloadTexture(sprites->head_up);
    UnloadTexture(sprites->body);
    UnloadTexture(sprites->tail);
    UnloadTexture(sprites->fruit);
}
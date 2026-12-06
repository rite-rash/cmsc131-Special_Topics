#include <raylib.h>
#include <app/app.h>
#include <rendering/renderer.h>

#define TILE_SIZE 26
#define BOARD_X ((WINDOW_W - (GRID_WIDTH * TILE_SIZE))/ 2)  // 140px left margin
#define BOARD_Y 60

// color Scheme
static const Color GB_DARKER = {15,56,15,255};
static const Color GB_DARK = {48,98,48,255};
static const Color GB_LIGHT = {139,172,15,255};
static const Color GB_LIGHTER= {155,188,15,255};

// -------- HELPERS --------

// draw sprites scaled to TILE_SIZE
void draw_sprite(Texture2D sprite, int grid_x, int grid_y) {
    // source rectangle to draw from the texture
    Rectangle src = {0, 0, (float)sprite.width, (float)sprite.height};

    // destination rectangle to draw to the screen,
    // based on the grid position and TILE_SIZE
    Rectangle dest = {
    (float)(BOARD_X + grid_x * TILE_SIZE),
    (float)(BOARD_Y + grid_y * TILE_SIZE),
    (float)TILE_SIZE,
    (float)TILE_SIZE
};

    
    Vector2 origin = {0, 0};
    DrawTexturePro(sprite, src, dest, origin, 0.0f, WHITE);
}

GameSprites renderer_load_sprites() {
    GameSprites snake = {0}; // initialize all fields to zero

    // load the images
    snake.head_right = LoadTexture("assets/sprites/snake_head_right.png");
    snake.body = LoadTexture("assets/sprites/snake_body.png");
    snake.tail = LoadTexture("assets/sprites/snake_tail.png");

    // nearest neighbor filtering for pixel art
    SetTextureFilter(snake.head_right, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.body, TEXTURE_FILTER_POINT);
    SetTextureFilter(snake.tail, TEXTURE_FILTER_POINT);

    // temporarily load the head_up texture as a placeholder for the other directions
    snake.head_up = snake.head_right;   // placeholder
    snake.head_down = snake.head_right; // placeholder
    snake.head_left = snake.head_right ; // placeholder

    return snake;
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

    // temporary fruit square
    // TO BE REPLACED WITH ACTUAL FRUIT SPRITE LATER
    DrawRectangle(state->fruit_x * TILE_SIZE + 4,
                  state->fruit_y * TILE_SIZE + 4,
                    TILE_SIZE - 8,
                    TILE_SIZE - 8,
                    GB_DARK);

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

        if (i == 0) {
            // draw the head
            draw_sprite(curr_head, x, y);
        } else if (i == state->snake_length - 1) {
            // draw the tail
            draw_sprite(sprites->tail, x, y);
        } else {
            // draw the body
            draw_sprite(sprites->body, x, y);
        }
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
}
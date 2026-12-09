%include "game_state_offsets.inc"                               ; game state variable offsets

section .text

%ifdef ELF_TYPE
    extern spawn_fruit
    %define SPAWN spawn_fruit
    global game_init
game_init:
%else
    extern _spawn_fruit
    %define SPAWN _spawn_fruit
    global _game_init
_game_init:
%endif
    enter   0, 0
    pusha

    mov     edx, [ebp + 8]                                      ; edx = GameState* (first argument)

    ; --- initialize the grid ---
    lea     edi, [edx + GS_GRID]                                ; edi = &GameState.grid[0][0]
    xor     eax, eax                                            ; zero out eax for filling the grid
    mov     ecx, GRID_WIDTH * GRID_HEIGHT                       ; total number of cells
    cld                                                         ; move cell forward
    rep     stosb                                               ; make every cell empty

    ; --- initialize top and bottom walls ---
    lea     esi, [edx + GS_GRID]                                ; esi = &GameState.grid[0][0]
    mov     ecx, GRID_WIDTH                                     ; number of cells in a row

; traverses the grid one column at a time and places a wall piece at the top and nottom of each column
.horizontal_wall:
    mov     byte [esi + ecx - 1], CELL_WALL                                 ; top wall
    mov     byte [esi + (GRID_HEIGHT-1)*GRID_WIDTH + ecx - 1], CELL_WALL    ; bottom wall
    loop    .horizontal_wall                                                ; decrement ecx and move to next column
    mov     ecx, GRID_HEIGHT                                                ; reset to height value

; traverses the grid one row at a time and places a wall piece at the left and right of each row
.vertical_wall: 
    mov     eax, ecx                                            ; eax = starting row number
    dec     eax                                                
    imul    eax, GRID_WIDTH                                     ; row * 20 = starting index of the row
    mov     byte [esi + eax], CELL_WALL                         ; left wall
    mov     byte [esi + eax + GRID_WIDTH - 1], CELL_WALL        ; right wall
    loop    .vertical_wall                                      ; decrement ecx and move to next row

    ; --- flags --- 
    mov     byte [edx + GS_IS_WIN], 0                           ; player has not won yet
    mov     byte [edx + GS_IS_GAME_OVER], 0                     ; game not over ye

    ; --- score ---
    mov     dword [edx + GS_SCORE], 0                           ; starting score = 0

    ; --- max length ---
    mov     dword [edx + GS_MAX_LENGTH], (GRID_WIDTH - 2) * (GRID_HEIGHT - 2)       ; max snake length = 324 to account for walls



    ; ----- starting length = 3 -----
    mov     dword [edx + GS_SNAKE_LENGTH], 3                  

    ; ----- snake head initial position (10,10) -----
    mov     dword [edx + GS_SNAKE_X + 0 * 4], 10                ;snake_x[0] = 10
    mov     dword [edx + GS_SNAKE_Y + 0 * 4], 10                ;snake_y[0] = 10

    ; ----- snake body position (9,10) -----
    mov     dword [edx + GS_SNAKE_X + 1 * 4], 9                 ;snake_x[1] = 9
    mov     dword [edx + GS_SNAKE_Y + 1 * 4], 10                ;snake_y[1] = 10


    ; ----- snake tail position (8,10) -----

    mov     dword [edx + GS_SNAKE_X + 2 * 4], 8                 ;snake_x[2] = 8
    mov     dword [edx + GS_SNAKE_Y + 2 * 4], 10                ;snake_y[2] = 10


    ; ----- mark starting snake cells on grid  -----
    mov     byte [edx + GS_GRID + 10 * GRID_WIDTH + 10], CELL_SNAKE
    mov     byte [edx + GS_GRID + 10 * GRID_WIDTH + 9],  CELL_SNAKE
    mov     byte [edx + GS_GRID + 10 * GRID_WIDTH + 8],  CELL_SNAKE



    ; ----- initial movement and direction -----
    mov     dword [edx + GS_CURRENT_DIR], GO_RIGHT
    mov     dword [edx + GS_NEXT_DIR], GO_RIGHT



    ; ----- spawn first fruit -----
    push    edx                                                 
    call    SPAWN                                               ; spawn fruit on an empty cell

    add     esp, 4                                              



    popa
    leave
    ret
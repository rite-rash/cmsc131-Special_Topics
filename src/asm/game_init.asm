%include "platform.inc"                                         ; linker for platform specific code
%include "game_state_offsets.inc"                               ; game state variable offsets

section .text

%ifdef ELF_TYPE
    global game_init
game_init:
%else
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
    mov     byte [edx + GS_IS_GAME_OVER], 0                     ; game not over yet

    ; TODO: implement starting states here
    ; score = 0, snake_length, starting snake position, direction, first fruit (call spawn_fruit)

    popa
    leave
    ret
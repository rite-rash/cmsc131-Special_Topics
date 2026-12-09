%include "game_state_offsets.inc"

%define OPPOSITE_VERTICAL           (GO_UP + GO_DOWN)
%define OPPOSITE_HORIZONTAL         (GO_LEFT + GO_RIGHT)

section .text

%ifdef ELF_TYPE
    extern eat_fruit
    global move_snake
move_snake:
%else
    extern _eat_fruit
    global _move_snake

_move_snake:
%endif

    enter   0, 0
    pusha

    mov esi, [ebp + 8]                              ; esi = GameState

    mov eax, [esi + GS_CURRENT_DIR]                 ; eax = current direction
    mov ebx, [esi + GS_NEXT_DIR]                    ; ebx = next direction

    ; ------ block opposite direction for next step to avoid 180 deg turn ------
    mov ecx, eax
    add ecx, ebx    

    cmp ecx, OPPOSITE_VERTICAL
    je  .move_by_current_direction
    cmp ecx, OPPOSITE_HORIZONTAL
    je  .move_by_current_direction

    ; valid turn -> update current direction
    mov [esi + GS_CURRENT_DIR], ebx

.move_by_current_direction:
    ; compute next head pos 
    mov eax, [esi + GS_SNAKE_X]                     ; eax: snake_x[0]
    mov ebx, [esi + GS_SNAKE_Y]                     ; ebx: snake_y[0]
    mov ecx, [esi + GS_CURRENT_DIR]                 ; reload updated current direction

    ; check curr direction
    cmp ecx, GO_UP
    je  .move_up
    cmp ecx, GO_DOWN
    je  .move_down
    cmp ecx, GO_LEFT
    je  .move_left
    cmp ecx, GO_RIGHT
    je  .move_right

; ----- move -----
.move_right:
    inc eax
    jmp .check_fruit

.move_left:
    dec eax
    jmp .check_fruit

.move_up:
    dec ebx
    jmp .check_fruit

.move_down:
    inc ebx

; ----- fruit check -----                           
.check_fruit:
    ; eax = head x, ebx = head y
    cmp eax, [esi + GS_FRUIT_X]                     ; same column as the fruit?
    jne .mark_head                                  ; no, normal move
    cmp ebx, [esi + GS_FRUIT_Y]                     ; same row as the fruit?
    jne .mark_head                                  ; no, normal move

    push esi                                        ; head is on the fruit, pass GameState* to eat_fruit

%ifdef ELF_TYPE
    call eat_fruit
%else
    call _eat_fruit
%endif
    add esp, 4
    jmp .mark_head

; ----- empty the cell the dog just passed by -----
.passed_cell:
    mov edi, [esi + GS_SNAKE_LENGTH]                ; edi = length (tail is index length - 1)
    mov edx, [esi + GS_SNAKE_Y + edi*4 - 4]         ; tail y
    imul edx, GRID_WIDTH                            ; skip tail y rows
    add edx, [esi + GS_SNAKE_X + edi*4 - 4]         ; + tail x = tail's cell in array
    mov byte [esi + GS_GRID + edx], CELL_EMPTY      ; tail leaves this cell

; ----- grid update -----
; replace position of eaten fruit w dog head
.mark_head:
    mov ecx, ebx                                    ; ecx = new head y
    imul ecx, GRID_WIDTH                            ; skip y rows
    add ecx, eax                                    ; pinpoints the head's cell in array
    cmp byte [esi + GS_GRID + ecx], CELL_WALL       ; head ran into a wall?
    je  .shift_body                                 ; yes, collide
    mov byte [esi + GS_GRID + ecx], CELL_SNAKE      ; mark old fruit cell as dog cell

; ----- shift body segments -----
; setup -> loop till reaches head which is ecx = 0
.shift_body:
    mov ecx, [esi + GS_SNAKE_LENGTH]                ; get total length
    dec ecx                                         ; get last index

.shift_loop:
    cmp ecx, 0
    jle .set_head

    mov edx, [esi + GS_SNAKE_X + ecx*4 - 4]         ; edx = snake_x[i - 1]
    mov [esi + GS_SNAKE_X + ecx*4], edx             ; snake_x[i] = snake_x[i - 1]

    mov edx, [esi + GS_SNAKE_Y + ecx*4 - 4]         ; edx = snake_y[i - 1]
    mov [esi + GS_SNAKE_Y + ecx*4], edx             ; snake_y[i] = snake_y[i - 1]

    dec ecx
    jmp .shift_loop

; ----- update head position -----
.set_head:
    mov [esi + GS_SNAKE_X], eax
    mov [esi + GS_SNAKE_Y], ebx

    popa
    leave
    ret                                  
%include "platform.inc"                                 ; linker for platform specific code
%include "game_state_offsets.inc"                       ; game state variable offsets

section .text

%ifdef ELF_TYPE
    global collision_check
collision_check:
%else
    global _collision_check
_collision_check:
%endif
    enter   0, 0
    pusha

    mov     edx, [ebp + 8]                              ; edx = GameState* (first argument)

    mov     eax, [edx + GS_SNAKE_X]                     ; eax = head x coordinate
    mov     ebx, [edx + GS_SNAKE_Y]                     ; ebx = head y coordinate

; checks if dog head is on wall cell
    mov     ecx, ebx                                    ; ecx = head y coordinate
    imul    ecx, GRID_WIDTH                             ; row * 20 = starting index of the row
    add     ecx, eax                                    ; + column = cell index
    cmp     byte [edx + GS_GRID + ecx], CELL_WALL       ; if equal, return 1 (collision)
    je      .collision                               


; checks if dog head is on body cell, compares each cell one by one
    mov     esi, 1                                      ; esi = head, starting point for checking        

.check_body:
    cmp     esi, [edx + GS_SNAKE_LENGTH]                ; if equal, return 0 (no collision)
    jge    .done_check                                  ; done checking all body cells
    cmp     eax, [edx + GS_SNAKE_X + esi*4]             ; compare head x with body x
    jne     .next_body_cell                             ; if not equal, check next body cell
    cmp     ebx, [edx + GS_SNAKE_Y + esi*4]             ; compare head y with body y
    je      .collision                                  ; if equal, return 1 (collision)

; move to next body cell and repeat check
.next_body_cell:
    inc     esi                                         ; move to next body cell
    jmp     .check_body                                 ; repeat check

; if collision detected, set game over flag
.collision:
    mov     byte [edx + GS_IS_GAME_OVER], 1             ; set game over flag

.done_check:
    popa
    leave
    ret

    ; TODO: add test cases for collision
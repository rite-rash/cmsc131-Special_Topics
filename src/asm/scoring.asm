%include "game_state_offsets.inc"

section .text

%ifdef ELF_TYPE
    extern spawn_fruit
    extern check_win
    global eat_fruit
    %define SPAWN spawn_fruit           
    %define CHECK check_win
eat_fruit:
%else
    extern _spawn_fruit
    extern _check_win
    global _eat_fruit
    %define SPAWN _spawn_fruit          
    %define CHECK _check_win
_eat_fruit:
%endif
    enter   0, 0
    pusha

    mov esi, [ebp + 8]                  ; esi = GameState*

    inc dword [esi + GS_SCORE]          ; +1 score per fruit eaten

    mov eax, [esi + GS_SNAKE_LENGTH]    ; current length
    cmp eax, [esi + GS_MAX_LENGTH]      ; already at the max?
    jge .after_grow                     ; yes, don't grow past it
    inc dword [esi + GS_SNAKE_LENGTH]   ; lengthening

.after_grow:
    push esi                            ; argument for check_win
    call CHECK                          ; sets GS_IS_WIN if the grid is full
    add esp, 4                          ; cdecl: caller removes the argument

    cmp byte [esi + GS_IS_WIN], 0       ; did we win?
    jne .done                           ; yes, don't spawn (it would loop forever)

    push esi                            ; argument for spawn_fruit
    call SPAWN                          ; place the next fruit
    add esp, 4

.done:
    popa                                ; restores esi etc., even after the calls
    leave
    ret
%include "game_state_offsets.inc"

section .text

%ifdef ELF_TYPE
    global check_win
check_win:
%else
    global _check_win
_check_win:
%endif
    enter   0, 0
    pusha

    mov esi, [ebp + 8]                  ; esi = GameState*
    mov eax, [esi + GS_SNAKE_LENGTH]    ; current length
    cmp eax, [esi + GS_MAX_LENGTH]      ; compare with the max length
    jl .not_full                        ; not at the max yet
    mov byte [esi + GS_IS_WIN], 1       ; win flag becomes 1 

.not_full:
    popa
    leave
    ret
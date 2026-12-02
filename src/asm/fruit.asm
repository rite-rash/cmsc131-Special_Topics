%include "game_state_offsets.inc"

section .text

%ifdef ELF_TYPE
    global spawn_fruit
spawn_fruit:
%else
    global _spawn_fruit
_spawn_fruit:
%endif
    enter   0, 0                    
    pusha                           

    mov esi, [ebp + 8]              ; esi = GameState* (first argument)

.retry:
    ; Randomization: Linear Congruential Generator (LCG)
    ;   seed_next = (seed * 1103515245 + 12345) mod 2^32
    ; The mod 2^32 is automatic, since a 32-bit register overflows and wraps around.
    ; We then use the high bits (shr 16) and take  value mod GRID size to get a
    ; column/row, because the low bits of an LCG are not very random.

    ; --- random column ---
    mov eax, [esi + GS_SEED]        ; load seed
    imul eax, 1103515245            ; eax = seed * constant
    add eax, 12345                  ; + constant
    mov [esi + GS_SEED], eax        ; save new seed
    shr eax, 16                     ; keep the high bits
    xor edx, edx                    ; zero edx before div
    mov ecx, GRID_WIDTH             ; divisor = width
    div ecx                         ; remainder in edx = 0..width-1
    mov ebx, edx                    ; ebx = column

    ; --- random row ---
    mov eax, [esi + GS_SEED]        ; load the updated seed
    imul eax, 1103515245            ; eax = seed * constant
    add eax, 12345                  ; + constant
    mov [esi + GS_SEED], eax        ; save new seed
    shr eax, 16                     ; keep the better high bits
    xor edx, edx                    ; zero edx before div
    mov ecx, GRID_HEIGHT            ; divisor = height
    div ecx                         ; remainder in edx = 0..height-1
    mov edi, edx                    ; edi = row

    ; --- is the cell free? ---
    mov eax, edi                    ; eax = row
    imul eax, GRID_WIDTH            ; row * width
    add eax, ebx                    ; + column = cell index
    cmp byte [esi + GS_GRID + eax], CELL_EMPTY  ; grid is 1 byte per cell
    jne .retry                      ; occupied (wall, snake, fruit), pick again

    ; --- save the result ---
    mov byte [esi + GS_GRID + eax], CELL_FRUIT  ; mark the cell as fruit
    mov [esi + GS_FRUIT_X], ebx     ; store fruit x
    mov [esi + GS_FRUIT_Y], edi     ; store fruit y

    popa                            ; restore registers
    leave                           ; tear down the frame
    ret
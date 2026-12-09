; leaderboard_rank.asm - score comparison and ranking.
; C owns names, the file and shifting entries; this only scans the scores.

section .text

; int leaderboard_rank(int *scores, int count, int max, int score)
;   scores: scores sorted highest-first, `count` valid entries
;   Returns the 0-based rank where `score` belongs (ties go below equal scores), 
;   or -1 if score <= 0 or it doesn't make a full board.

; cdecl: args at [ebp+8], [ebp+12], [ebp+16], [ebp+20]; esi must be preserved.

%ifdef ELF_TYPE
    global leaderboard_rank
leaderboard_rank:
%else
    global _leaderboard_rank
_leaderboard_rank:
%endif
    enter 0, 0
    push esi                ; callee-saved

    mov  esi, [ebp+8]       ; esi = scores
    mov  ecx, [ebp+12]      ; ecx = count
    mov  edx, [ebp+20]      ; edx = score

    cmp  edx, 0
    jle  .none              ; zero or negative scores never qualify

    xor  eax, eax           ; eax = i = 0

.scan:
    cmp  eax, ecx
    jge  .tail              ; walked past every entry
    cmp  edx, [esi+eax*4]   ; scores[i] is a 4-byte int
    jg   .done              ; first entry we beat -> rank = i
    inc  eax
    jmp  .scan

.tail:                      ; i == count: append only if the board isn't full
    cmp  eax, [ebp+16]
    jl   .done

.none:
    mov  eax, -1
    
.done:
    pop  esi
    leave
    ret
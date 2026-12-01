; build_test.asm - proves the C -> NASM link works on both platforms.
%include "platform.inc"

section .text
global _build_test

; int build_test(void)  -> returns 42 in eax (cdecl return value)
_build_test:
    mov eax, 42
    ret
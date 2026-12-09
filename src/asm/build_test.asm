; build_test.asm - proves the C -> NASM link works on both platforms.

%ifdef ELF_TYPE
    global build_test
build_test:
%else
    global _build_test
_build_test:
%endif
    ; int build_test(void)  -> returns 42 in eax (cdecl return value)
    mov eax, 42
    ret
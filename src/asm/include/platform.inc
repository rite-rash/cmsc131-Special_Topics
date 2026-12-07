; platform.inc - symbol naming for Windows (win32) and Linux (elf32).
;
; win32 prefixes C symbols with an underscore; elf32 does not.
; Rule: in every .asm file, WRITE THE UNDERSCORE SPELLING (_name) for both
; `global` and the label. On Linux the Makefile passes -d ELF_TYPE, and the
; %define lines below strip the underscore, so each function is written once.
;
; Every NASM routine called from C needs one %define line in this block.

%ifdef ELF_TYPE
    %define _build_test  build_test
    %define _leaderboard_rank leaderboard_rank
%endif
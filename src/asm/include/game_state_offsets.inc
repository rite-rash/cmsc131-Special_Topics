; -- guard
%ifndef GAME_STATE_OFFSETS_INC
%define GAME_STATE_OFFSETS_INC


; OFFSETS
%define GRID_HEIGHT         20
%define GRID_WIDTH          20
%define MAX_SNAKE_LENGTH    ((GRID_WIDTH-2) * (GRID_HEIGHT-2))


%define CELL_EMPTY          0
%define CELL_WALL           1
%define CELL_FRUIT          2
%define CELL_SNAKE          3

%define GO_UP               0
%define GO_DOWN             1
%define GO_LEFT             2
%define GO_RIGHT            3


;4 byte
%define GS_SCORE            0
%define GS_MAX_LENGTH       4
%define GS_SNAKE_LENGTH     8
%define GS_CURRENT_DIR      12
%define GS_NEXT_DIR         16
%define GS_FRUIT_X          20
%define GS_FRUIT_Y          24
%define GS_SNAKE_X          28
%define GS_SNAKE_Y          1628

;1byte
%define GS_GRID             3228
%define GS_IS_WIN           3628
%define GS_IS_GAME_OVER     3629
%define GS_SEED             3632

%endif ; GAME_STATE_OFFSETS_INC
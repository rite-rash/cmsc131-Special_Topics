# Project Folder Structure Guide

This document's purpose is to explain each directory and file type used in this project.


## Main Directories
**include/**
Contains shared C header files (.h). These files declare functions, structures, constants, and data types that can be accessed by different C modules.

- `include/shared/` - headers shared by C and NASM: `game_state.h` (the `GameState` struct) and `cdecl.h` (cdecl calling-convention macros).
- `include/game/game.h` - game bridge header; declares the NASM routines C calls.

**raylib32/**
Vendored 32-bit Raylib (headers, per-platform `libraylib.a`, license, version); the Makefile uses it by default.

**src/c/**
Contains c source code (.c), including the application entry point, input handling, rendering, screens, and leaderboard.

**src/asm/**
Contains NASM assembly source files (.asm) responsible for the core game logic which includes movement, collision detection, fruit spawning, scoring, and game status

**src/asm/include/**
Contains reusable NASM include files (.inc)

- platform.inc - strips the leading underscore from NASM symbol names on Linux, so each routine is written once as `_name`.
- game_state_offsets.inc - define memory offsets corresponding to shared C GameState structure

**assets/**
Contains resources such as sprites, fonts, and audio (to be decided)

**docs/**
Contains project documentation, architecture explanations, and other technical references

**tests/**
Contains test files for verifying C modules and NASM routines.

**build/**
stores compilation outputs such as object files

**bin/**
Stores compiled game executables

## File Extensions
| Extension | Purpose |
| :--- | :--- |
| `.c` | C source code and function implementations |
| `.h` | C header files and declarations |
| `.asm` | NASM assembly source code |
| `.inc` | Reusable NASM definitions, macros, and constants |
| `.md` | Markdown documentation |
| `Makefile` | Build and compilation instructions |




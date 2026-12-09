# SSSSecret build rules (C + NASM x86-32 + Raylib).
#
#   make        build bin/ssssecret
#   make run    build, then launch the game
#   make clean  delete build output
#
# Raylib is vendored in raylib32/ (headers in include/, per-platform
# libraylib.a in lib/linux and lib/windows). To use your own 32-bit build:
#   make RAYLIB_DIR=/path/to/raylib32
# (expects $(RAYLIB_DIR)/include and $(RAYLIB_DIR)/lib/<platform>)

TARGET := ssssecret
RAYLIB_DIR ?= raylib32

# --- Platform detection -------------------------------------------------
# Checked twice on purpose: native Windows make sets OS=Windows_NT, but an
# MSYS2/Cygwin make leaves it empty, so uname is checked as well.
UNAME := $(shell uname -s 2>/dev/null)

ifeq ($(OS),Windows_NT)
  PLATFORM := windows
else ifneq (,$(findstring MINGW,$(UNAME)))
  PLATFORM := windows
else ifneq (,$(findstring MSYS,$(UNAME)))
  PLATFORM := windows
else ifneq (,$(findstring CYGWIN,$(UNAME)))
  PLATFORM := windows
else
  PLATFORM := $(UNAME)
endif

NASM := nasm
CC   := gcc

ifeq ($(PLATFORM),windows)
  # COFF objects. Symbols are decorated with a leading underscore.
  # Console subsystem keeps a terminal open for printf debugging.
  ASFLAGS := -f win32
  LDFLAGS := -Wl,-subsystem,console
  LIBS    := -lraylib -lopengl32 -lgdi32 -lwinmm
  EXE     := .exe
  RAYLIB_LIBDIR := $(RAYLIB_DIR)/lib/windows
else
  # ELF objects. -d ELF_TYPE makes each .asm file's %ifdef ELF_TYPE block
  # use undecorated symbol names, as C does on Linux.
  ASFLAGS := -f elf32 -d ELF_TYPE
  # -no-pie: our assembly uses absolute addressing, which can't be
  # relocated in a position-independent executable.
  LDFLAGS := -no-pie
  LIBS    := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
  EXE     :=
  RAYLIB_LIBDIR := $(RAYLIB_DIR)/lib/linux
endif

# --- Flags --------------------------------------------------------------
# -m32 is required: the assembly is x86-32, so C must be 32-bit too.
# -Iinclude lets C files write #include "shared/cdecl.h" etc.
# -MMD -MP generates .d files so editing a header rebuilds the C files
# that include it (e.g. cdecl.h or game_state.h).
CFLAGS   := -m32 -std=c99 -Wall -Wextra -g -Iinclude -MMD -MP
# NASM needs the trailing slash on the include path.
ASFLAGS  += -g -I src/asm/include/

# Vendored Raylib (headers and the platform's libraylib.a).
CFLAGS  += -I$(RAYLIB_DIR)/include
LDFLAGS += -L$(RAYLIB_LIBDIR)

# --- Sources and objects ------------------------------------------------
# C sources: src/c/ and one subfolder level. ASM sources: src/asm/.
# ASM objects use .obj and C objects use .o, matching the lab convention.
C_SRC   := $(wildcard src/c/*.c src/c/*/*.c)
ASM_SRC := $(wildcard src/asm/*.asm)

C_OBJ   := $(C_SRC:src/c/%.c=build/c/%.o)
ASM_OBJ := $(ASM_SRC:src/asm/%.asm=build/asm/%.obj)
DEPS    := $(C_OBJ:.o=.d)

BIN := bin/$(TARGET)$(EXE)

# --- Rules --------------------------------------------------------------
all: $(BIN)

# Link every C and ASM object together with Raylib.
$(BIN): $(C_OBJ) $(ASM_OBJ)
	@mkdir -p $(@D)
	$(CC) -m32 $^ -o $@ $(LDFLAGS) $(LIBS)

# Compile one C file into build/c/<path>.o
build/c/%.o: src/c/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

# Assemble one NASM file into build/asm/<name>.obj
# Depends on the .inc files so offset/platform changes trigger a rebuild.
build/asm/%.obj: src/asm/%.asm $(wildcard src/asm/include/*.inc)
	@mkdir -p $(@D)
	$(NASM) $(ASFLAGS) $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build/c build/asm $(BIN)

# Pull in the generated header dependencies (ignored if missing).
-include $(DEPS)

.PHONY: all run clean
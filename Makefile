# SSSSecret - C + NASM (x86-32), Raylib

TARGET := ssssecret

# Optional: point to a 32-bit Raylib build (headers in $(RAYLIB_DIR)/include, lib in $(RAYLIB_DIR)/lib)
# Leave empty if installed system-wide.
RAYLIB_DIR ?=

ifeq ($(OS),Windows_NT)
    NASMFMT := win32
    EXE     := .exe
    ARCH    :=
    LIBS    := -lraylib -lopengl32 -lgdi32 -lwinmm
else
    NASMFMT := elf32
    EXE     :=
    ARCH    := -m32 -no-pie
    LIBS    := -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
endif

CC     := gcc
NASM   := nasm
CFLAGS := $(ARCH) -std=c99 -Wall -Wextra -g -Iinclude
ASFLAGS := -f $(NASMFMT) -g -I src/asm/include/

ifneq ($(RAYLIB_DIR),)
    CFLAGS += -I$(RAYLIB_DIR)/include
    LDFLAGS += -L$(RAYLIB_DIR)/lib
endif

C_SRC   := $(wildcard src/c/*.c src/c/*/*.c)
ASM_SRC := $(wildcard src/asm/*.asm)

C_OBJ   := $(C_SRC:src/c/%.c=build/c/%.o)
ASM_OBJ := $(ASM_SRC:src/asm/%.asm=build/asm/%.o)

BIN := bin/$(TARGET)$(EXE)

.PHONY: all run clean

all: $(BIN)

$(BIN): $(C_OBJ) $(ASM_OBJ)
	@mkdir -p $(@D)
	$(CC) $(ARCH) $^ -o $@ $(LDFLAGS) $(LIBS)

build/c/%.o: src/c/%.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

build/asm/%.o: src/asm/%.asm
	@mkdir -p $(@D)
	$(NASM) $(ASFLAGS) $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build/c build/asm $(BIN)
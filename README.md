# SSSSecret

SSSSecret is a dachshund-themed snake game developed using C, Raylib and x86-32 NASM Assembly for CMSC 131 Special Topics.

Players control a growing dachshund as it moves around the game area, collects fruit, and avoids collisions. The project combines C programming and Assembly language through a shared game-state structure.

## 🛠️ Built With

| Layer | What we used |
| :--- | :--- |
| 💻 Application | C |
| 🎮 Graphics and Input | Raylib (vendored 32-bit build in `raylib32/`) |
| ⚙️ Game Logic | x86-32 NASM Assembly |
| 🔗 Integration | C and NASM through a shared `GameState` structure |
| 🖥️ Target Platforms | Windows (Win32) and Linux (ELF32) |

The C layer handles application initialization, keyboard input, graphical rendering, game screens, and leaderboard persistence. The NASM Assembly layer handles the core game logic, including snake movement, collision detection, fruit spawning, scoring, and game-state updates.

Both layers communicate through a shared `GameState` structure.

## Members and Contributions

| Name | Contributions |
| :--- | :--- |
| Edriellen Mey Cambel | Grid initialization, border, collision logic |
| Mikaela De Guzman | C bridging NASM logic, keyboard input, sprites, sprite logic, gameplay render |
| Trisha Mae Hechenagocia | Snake initialization, movement,  direction handling |
| Rose Antonette Kaindoy| C window setup & build (Makefile), name i/o, leaderboard, audio, screen wiring |
| Aleighia Keith Reyes | Fruit spawning, snake lengthening, score count |

## Target Platforms
- Windows(Win32)
- Linux (ELF32)

## Project Structure
```
./
├── assets/
│   ├── audio/
│   ├── fonts/
│   └── sprites/
├── bin/
├── build/
├── docs/
│   ├── architecture.md
│   └── folder-structure.md
├── include/
│   ├── app/
│   │   └── app.h
│   ├── game/
│   │   └── game.h
│   ├── input/
│   │   └── input.h
│   ├── leaderboard/
│   │   └── leaderboard.h
│   ├── rendering/
│   │   └── renderer.h
│   └── shared/
│       ├── cdecl.h
│       └── game_state.h
├── Makefile
├── raylib32/
│   ├── include/
│   ├── lib/
│   │   ├── linux/
│   │   └── windows/
│   ├── LICENSE
│   └── VERSION
├── README.md
├── src/
│   ├── asm/
│   │   ├── collision.asm
│   │   ├── fruit.asm
│   │   ├── game_init.asm
│   │   ├── game_status.asm
│   │   ├── include/
│   │   │   ├── game_state_offsets.inc
│   │   │   └── platform.inc
│   │   ├── movement.asm
│   │   └── scoring.asm
│   │  
│   └── c/
│       ├── app/
│       │   └── app.c
│       ├── game/
│       │   └── game.c
│       ├── input/
│       │   └── input.c
│       ├── leaderboard/
│       │   └── leaderboard.c
│       ├── main.c
│       ├── rendering/
│       │   └── renderer.c
│       └── screens/
│           ├── end_screen.c
│           ├── game_play_screen.c
│           └── start_screen.c
└── tests/
    ├── asm/
    └── c/




```

For a more detailed explanation of the folders and files, see Folder Structure in docs/folder-structure.md.

## Architecture
 The project follows a modular, layered architecture inspired by the Model-View-Controller (MVC) pattern.

The system is divided into two primary implementation layers:
- **C Layer:** Responsible for application initialization, user input, graphical rendering, game screens, and leaderboard persistence.
- **NASM Layer** Responsible for core game logic, including movement, collision detection, fruit spawning, scoring, and game-state updates.

For more information, see System Architecture in docs/architecture.md.

## Current Development Status
This project is currently ongoing

## Building and Running

The game is built for **x86-32**, so the C code and Raylib are 32-bit. Raylib is vendored in `raylib32/`, so there is no separate Raylib install.

### Linux (Debian/Ubuntu)

```
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install build-essential nasm gcc-multilib libgl1-mesa-dev:i386 libx11-dev:i386
make run
```

If linking or launching fails on missing X11 libraries, also install `libxrandr-dev:i386 libxi-dev:i386 libxcursor-dev:i386 libxinerama-dev:i386`. Run from a terminal inside the desktop session, since the game needs a display.

### Windows

1. Install [MSYS2](https://www.msys2.org/).
2. Open the **MSYS2 MINGW32** shell from the Start menu. It must be MINGW32, not UCRT64, MINGW64 or MSYS, because the game is 32-bit.
3. Install the tools:
   ```
   pacman -S --needed git make mingw-w64-i686-gcc mingw-w64-i686-nasm
   ```
4. Clone this repo and run from the repo root:
   ```
   make run
   ```
   A window titled SSSSecret should open with "NASM build test: 42" in the corner.

If linking fails with `cannot find -lraylib`, `raylib32/lib/windows/libraylib.a` is missing. See "Adding the Windows Raylib library" below.

### macOS

macOS cannot run 32-bit programs. Use an x86_64 Debian or Ubuntu VM (UTM, Emulate mode) and follow the Linux steps. Run the game from the VM's desktop, not over SSH.

### Make targets

| Command | What it does |
| :--- | :--- |
| `make` | Builds `bin/ssssecret` (`.exe` on Windows) |
| `make run` | Builds, then launches the game |
| `make clean` | Deletes build output |

Note: Ensure the `assets` folder is copied inside `bin` to ensure .`exe` is fully renders the game.


### Adding the Windows Raylib library (one-time setup)

The Linux library is already in the repo. The Windows one must be built on Windows from the same Raylib version recorded in `raylib32/VERSION`. Use the **MINGW32** shell.

1. From the repo root, save its path, then clone Raylib **outside** the repo at that version:
   ```
   REPO=$(pwd)
   cd ~
   git clone https://github.com/raysan5/raylib.git
   cd raylib
   git checkout $(cat $REPO/raylib32/VERSION)
   ```
2. Build a static library. The MINGW32 compiler is already 32-bit, so no `-m32` is needed:
   ```
   cd src
   make PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC
   ```
3. Copy it into the repo (the headers are already there):
   ```
   mkdir -p $REPO/raylib32/lib/windows
   cp libraylib.a $REPO/raylib32/lib/windows/
   ```
4. Back in the repo root, run `make run` and confirm "NASM build test: 42" appears.
5. Commit only the library:
   ```
   cd $REPO
   git add raylib32/lib/windows
   git commit -m "build(deps): add windows libraylib.a"
   ```

### Updating the vendored Raylib

Rebuild on every platform from the same Raylib version, then replace `raylib32/include/`, `raylib32/lib/<platform>/libraylib.a` and `raylib32/VERSION`.

- **Linux:** run the clone and build commands below.
- **Windows:** follow "Adding the Windows Raylib library" above, using the new version instead of the one in `VERSION`.

```
cd ~
git clone --depth 1 https://github.com/raysan5/raylib.git
cd raylib/src
make PLATFORM=PLATFORM_DESKTOP RAYLIB_LIBTYPE=STATIC CUSTOM_CFLAGS="-m32"
```

Always clone outside this repo so the `raylib/` folder isn't committed.


## About this Project
This project fulfills the Special Topics requirement for **CMSC 131: Introduction to Computer Organization & Machine Level Programming**, taken during the first semester of our third year at the **University of the Philippines Visayas** under **Ma'am Nicole Beatriz F. Pascasio**.




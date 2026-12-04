# Pour Logic

Water-sort puzzle with a BFS solver. CMSC 122 machine problem, Dan Benedict G. Yu.

## Build on macOS

Needs CMake 3.28+ (`brew install cmake`) and Xcode Command Line Tools (`xcode-select --install`).

```
cmake -S . -B build
cmake --build build
./build/bin/PourLogic
```

## Build on Windows (needs CMake 3.28+ and a C++17 compiler)

```
cmake -S . -B build
cmake --build build --config Release
```

The first configure downloads SFML 3.0.2 automatically (needs internet).
Run `build/bin/PourLogic.exe` (MSVC: `build/bin/Release/PourLogic.exe`).
The `assets` folder is copied next to the exe for you.

## Folders

```
src/logic/   game rules, no SFML (Tube, Board, ArrayQueue, StateTable, Solver, Levels, SaveFile, GameSession)
src/gui/     the SFML window (Game = screens/clicks/animation, Ui = drawing helpers)
src/main/    main.cpp (game), testing.cpp + solverTest.cpp + sessionTest.cpp + dataStructuresTest.cpp (console tests)
assets/      fonts (DejaVu, free license included)
```

The save file `pourlogic_save.txt` is written next to wherever the game runs from.

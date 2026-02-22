# Assignment 2: Bouncy Rectangle

## Prerequisites
- CMake (version 3.15 or later recommended)
- A C++ compiler (GCC, Clang, MSVC, etc.)
- (Optional) Git if cloning the repository

## Build Instructions

### Generate CMakeLists.txt
As the project uses cmkr.toml and cmkr.cmake, run this once to create/update CMakeLists.txt:
```
cmake -P cmkr.cmake
```

### Configure the build system
Create a build directory and generate platform-specific build files:
```
cmake -B build
```

### Build Executable
Compile the project:
```
cmake --build build
```

### Run The Program
Execute the program:
```
.\build\Debug\assignment-2.exe
```

## Controls
- Move mouse horizontally: Move paddle
- `R`: Reset ball and score
- Close window: Quit

## Gameplay Notes
- Ball bounces off left/right/top walls.
- Ball bounce angle changes based on where it hits the paddle.
- Score increases by 1 on each paddle hit.
- Score is displayed as green 10x10 squares at top-left (capped at 10).
- If the ball falls below the bottom edge, the game waits briefly, then resets ball and score.

# Assignment 1: Moving Rectangle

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

### Build Executible
Compile the project:
```
cmake --build build
```

### Run The Program
Execute the program:
```
.\build\Debug\assignment-1.exe
```


# COP3530 - Project 3: Game

## Setup

CMake, a C++14 compiler, Git, and internet access are required for the first build because CMake downloads `faker-cxx`.

1. Download the source code by clicking **Code > Download ZIP**.
2. Extract the ZIP file.
3. Open a terminal in the project directory.

### Linux and macOS

Install CMake and a C++ compiler, then run:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/bin/myapp
```

### Windows

Install Visual Studio with C++ build tools and CMake, then run:

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\bin\myapp.exe
```

Make sure CMake and your compiler are available on `PATH`.


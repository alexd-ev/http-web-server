# HTTP Web Server
## Overview
My HTTP web server written in C that is platform cross-compatible. The project showcases binding a network socket to a local port (8080), listening for incoming TCP connections and replying with raw HTTP-formatted text.

## Technical Specification
To build and run the program, [CMake 3.10+](https://cmake.org/download/) is required. Alongside a C compiler such as [gcc](https://ftp.gnu.org/gnu/gcc/) if on macOS/Linux/WSL as well as a build engine such as [make](https://ftp.gnu.org/gnu/make/). if on macOS/Linux/WSL a shell script has been provided to automate the below:
```bash
bash start_server.sh
```
If using most IDE CMake plugins, set the build variant to `Release`. The build files should also automatically generate and can build and run from IDE. Otherwise, can work with the terminal:
Generate build files:
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
```
Build code:
```bash
cmake --build build --config Release
```
Run the program:
#### macOS/Linux/WSL
```bash
./build/server
```

#### Windows
```bash
./build/Release/server
```

## Libraries
* `http.h` (Client HTTP response handling)
* `platform.h` (Cross-platform setup configuration)
* `server.h` (Server initialisation and running logic)

## Source Files
```
http.c                                      - Client HTTP response handling implementation
main.c                                      - Main application entrypoint
platform.c                                  - Cross-platform setup configuration implementation
server.c                                    - Server initialisation and running logic implementation
```

## Project Structure
```
skyblock-generator/
├── build/                                  - Generated build directory
├── include/
│   └── *.h                                 - Header files
├── src/
│   └── *.c                                 - C source files
├── .gitignore                              - Ignore C++ and CMake files
├── CMakeLists.txt                          - Configure build for executable
├── LICENSE                                 - GPL-3.0 licence
├── README.md                               - Documentation
└── start_server.sh                         - Shell script for convenient running
```

# Author
`alexd-ev` (Alex Davidson)

Copyright Alex Davidson (c) 2026

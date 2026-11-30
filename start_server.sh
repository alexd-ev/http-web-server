#!/usr/bin/env bash
set -e  # Exit immediately if any command fails

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/server

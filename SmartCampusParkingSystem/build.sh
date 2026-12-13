#!/usr/bin/env bash
# Smart Campus Parking System - build script for Linux / macOS / Git Bash.
# Run from the project folder:  bash build.sh   then   ./build/SmartParking
set -e
cd "$(dirname "$0")"
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o build/SmartParking
echo "Build succeeded. Run from this folder: ./build/SmartParking"

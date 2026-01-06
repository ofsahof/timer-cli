#!/bin/bash
set -e  # Exit immediately if a command exits with a non-zero status

# Usage: ./build.sh [--clean] [--install]

# 1. Check for --clean flag to remove the existing build directory
if [[ "$*" == *"--clean"* ]]; then
    echo "[INFO] Cleaning up old build files..."
    rm -rf build
fi

# 2. Create build directory and enter it
mkdir -p build
cd build

# 3. Configure and Build
echo "[INFO] Configuring with CMake..."
cmake ..

echo "[INFO] Starting build process..."
cmake --build .

# 4. Check for --install flag to install to the system
if [[ "$*" == *"--install"* ]]; then
    echo "[INFO] Installing to system (Root privileges may be required)..."
    sudo cmake --install .
    echo "[SUCCESS] Installation complete. You can run 'timer' from anywhere."
else
    echo "[SUCCESS] Build complete."
    echo "To run the app: ./build/timer"
    echo "To install:     ./build.sh --install"
fi
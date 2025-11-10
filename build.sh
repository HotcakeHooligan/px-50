#!/bin/bash

# Build script for PX-50 VST3 Plugin

set -e

echo "Building PX-50 VST3 Plugin..."

# Check if signalsmith-stretch exists
if [ ! -d "signalsmith-stretch" ]; then
    echo "Error: signalsmith-stretch directory not found!"
    echo "Please run ./setup.sh first"
    exit 1
fi

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring CMake..."
# Build universal binary by default (Intel + Apple Silicon)
# To build for specific architecture, uncomment one of these:
# cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=x86_64  # Intel only
# cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64  # Apple Silicon only
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"  # Universal (both)

# Build
echo "Building..."
cmake --build . --config Release

echo ""
echo "Build complete!"
echo "The VST3 plugin should be in: ~/Library/Audio/Plug-Ins/VST3/"


#!/bin/bash

# Setup script for PX-50 VST3 Plugin

echo "Setting up PX-50 VST3 Plugin..."

# Clone signalsmith-linear (dependency) if it doesn't exist
if [ ! -d "signalsmith-linear" ]; then
    echo "Cloning signalsmith-linear library (dependency)..."
    git clone https://github.com/Signalsmith-Audio/linear.git signalsmith-linear
else
    echo "signalsmith-linear already exists, skipping clone..."
fi

# Clone signalsmith-stretch if it doesn't exist
if [ ! -d "signalsmith-stretch" ]; then
    echo "Cloning signalsmith-stretch library..."
    git clone https://github.com/Signalsmith-Audio/signalsmith-stretch.git
else
    echo "signalsmith-stretch already exists, skipping clone..."
fi

echo "Setup complete!"
echo ""
echo "To build the plugin, run:"
echo "  mkdir build && cd build"
echo "  cmake .. -DCMAKE_BUILD_TYPE=Release"
echo "  cmake --build . --config Release"


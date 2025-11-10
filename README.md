# PX-50 VST3 Plugin

A real-time pitch shifter VST3 plugin that duplicates a single audio input into 4 pitch-shifted voices.

## Features

- Single audio input
- 4 independent pitch-shifted voices
- Real-time processing using Signalsmith Stretch algorithm
- Individual pitch control for each voice

## Requirements

- CMake 3.22 or higher
- JUCE framework (will be downloaded automatically)
- C++17 compatible compiler
- Mac M1 (tested) or compatible system

## Setup

1. Clone this repository:
```bash
git clone <your-repo-url>
cd px-50
```

2. Run the setup script to clone the Signalsmith Stretch library:
```bash
./setup.sh
```

Or manually clone it:
```bash
git clone https://github.com/Signalsmith-Audio/signalsmith-stretch.git
```

3. Build the plugin:
```bash
./build.sh
```

Or manually:
```bash
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
```

The VST3 plugin will be built and copied to your VST3 directory (typically `~/Library/Audio/Plug-Ins/VST3/` on macOS).

## Requirements

- CMake 3.22 or higher
- C++17 compatible compiler (Clang recommended for Mac M1)
- Git (for fetching JUCE and signalsmith-stretch)

JUCE will be automatically downloaded during the CMake configuration step.

## Usage

Load the plugin in your DAW (tested with Bitwig Studio). The plugin provides:
- 4 independent pitch shift controls (in semitones)
- Real-time audio processing with minimal latency

## License

This project uses the Signalsmith Stretch library, which is MIT licensed.


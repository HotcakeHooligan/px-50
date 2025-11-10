# Building PX-50

## Quick Start

```bash
./setup.sh    # Clone signalsmith-stretch
./build.sh     # Build the plugin
```

## Manual Build

1. **Clone signalsmith-stretch:**
   ```bash
   git clone https://github.com/Signalsmith-Audio/signalsmith-stretch.git
   ```

2. **Create build directory:**
   ```bash
   mkdir build && cd build
   ```

3. **Configure CMake:**
   ```bash
   cmake .. -DCMAKE_BUILD_TYPE=Release
   ```
   
   This will automatically download JUCE via FetchContent.

4. **Build:**
   ```bash
   cmake --build . --config Release
   ```

## Troubleshooting

### Include Path Issues

If you get errors about `signalsmith-stretch/signalsmith-stretch.h` not found, verify the directory structure:

```bash
ls signalsmith-stretch/include/
```

The header should be at: `signalsmith-stretch/include/signalsmith-stretch/signalsmith-stretch.h`

If the structure is different, update the include path in `CMakeLists.txt`:

```cmake
target_include_directories(PX-50 PRIVATE
    Source
    signalsmith-stretch/include  # Adjust this path if needed
)
```

### JUCE Download Issues

If JUCE fails to download, you can manually clone it:

```bash
git clone https://github.com/juce-framework/JUCE.git
```

Then update `CMakeLists.txt` to use `add_subdirectory(JUCE)` instead of `FetchContent`.

### Mac M1 Specific Issues

- Ensure you're using a native ARM64 build (not x86_64)
- CMake should automatically detect the architecture
- If issues persist, try: `cmake .. -DCMAKE_OSX_ARCHITECTURES=arm64`

## Plugin Location

After building, the VST3 will be copied to:
- macOS: `~/Library/Audio/Plug-Ins/VST3/PX-50.vst3`

You may need to restart your DAW (Bitwig) for it to recognize the new plugin.


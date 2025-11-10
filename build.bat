@echo off
REM Build script for PX-50 VST3 Plugin (Windows)

echo Building PX-50 VST3 Plugin...

REM Check if signalsmith-stretch exists
if not exist "signalsmith-stretch" (
    echo Error: signalsmith-stretch directory not found!
    echo Please run setup.sh first (or clone manually)
    exit /b 1
)

REM Create build directory
if not exist "build" mkdir build
cd build

REM Configure with CMake
echo Configuring CMake...
cmake .. -DCMAKE_BUILD_TYPE=Release

REM Build
echo Building...
cmake --build . --config Release

echo.
echo Build complete!
echo The VST3 plugin should be in: C:\Program Files\Common Files\VST3\


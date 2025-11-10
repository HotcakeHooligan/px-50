cmake_minimum_required(VERSION 3.22)

project(PX-50 VERSION 1.0.1)

# Fetch JUCE
include(FetchContent)
FetchContent_Declare(
    juce
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.9
)
FetchContent_MakeAvailable(juce)

# Disable VST2 SDK requirement (we only need VST3)
add_compile_definitions(JUCE_VST3_CAN_REPLACE_VST2=0)

# Disable JUCE splash screen
add_compile_definitions(JUCE_DISPLAY_SPLASH_SCREEN=0)

# macOS: Build universal binary (Intel + Apple Silicon) by default
# To build for specific architecture only, use:
#   - Intel only: cmake .. -DCMAKE_OSX_ARCHITECTURES=x86_64
#   - Apple Silicon only: cmake .. -DCMAKE_OSX_ARCHITECTURES=arm64
#   - Universal (both): cmake .. -DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"
if(APPLE AND NOT DEFINED CMAKE_OSX_ARCHITECTURES)
    set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64" CACHE STRING "Build architectures")
    message(STATUS "Building universal binary for Intel and Apple Silicon Macs")
endif()

# Bundle design assets and font as binary data
juce_add_binary_data(PX-50_BinaryData
    SOURCES
        design/background.png
        design/knob-overlay.png
        design/button.png
        design/button-on.png
        design/button-pressed.png
        design/font.ttf
)

# Create the plugin target
juce_add_plugin(PX-50
    COMPANY_NAME "Phreaky Audio"
    BUNDLE_ID "com.phreakyaudio.px50"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE BrRd
    PLUGIN_CODE Px50
    FORMATS VST3
    PRODUCT_NAME "PX-50"
    DISPLAY_SPLASH_SCREEN FALSE
)

# Add source files
target_sources(PX-50 PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
    Source/CustomLookAndFeel.cpp
    Source/CustomLookAndFeel.h
)

# Include directories
target_include_directories(PX-50 PRIVATE
    Source
    signalsmith-stretch/include
    signalsmith-linear/include
)

# Link libraries
target_link_libraries(PX-50 PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_core
    juce::juce_data_structures
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
    juce::juce_gui_extra
    PX-50_BinaryData
)

# C++ standard
target_compile_features(PX-50 PUBLIC cxx_std_17)


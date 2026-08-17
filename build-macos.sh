#!/bin/bash
# LoogSynth macOS Build Script
# Run this on macOS with Xcode and CMake installed

set -e

echo "Building LoogSynth for macOS..."
echo ""

# Install deps if needed
if ! command -v cmake &> /dev/null; then
    echo "Installing CMake via Homebrew..."
    brew install cmake
fi

# Configure
echo "Configuring..."
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build all formats
echo "Building VST3..."
cmake --build build --target LoogSynth_VST3 -j$(sysctl -n hw.ncpu)

echo "Building Standalone..."
cmake --build build --target LoogSynth_Standalone -j$(sysctl -n hw.ncpu)

echo "Building AU..."
cmake --build build --target LoogSynth_AU -j$(sysctl -n hw.ncpu) 2>/dev/null || echo "AU build skipped (requires AU validation)"

echo ""
echo "Done! Artifacts in build/LoogSynth_artefacts/Release/"
echo ""
echo "To install:"
echo "  VST3:      cp -R build/LoogSynth_artefacts/Release/VST3/LoogSynth.vst3 ~/Library/Audio/Plug-Ins/VST3/"
echo "  Standalone: cp -R build/LoogSynth_artefacts/Release/Standalone/LoogSynth.app /Applications/"

#!/bin/bash
set -e
cd "$(dirname "$0")"
echo "PHAT BASS - Intel Mac / Monterey build"
echo "This downloads JUCE 7.0.12 from the official JUCE repository."
if ! command -v cmake >/dev/null 2>&1; then
  echo "CMake is required. Install Xcode Command Line Tools and CMake first."
  echo "For example: brew install cmake"
  read -r -p "Press return to close..."
  exit 1
fi
if ! xcode-select -p >/dev/null 2>&1; then
  echo "Install Xcode Command Line Tools with: xcode-select --install"
  read -r -p "Press return to close..."
  exit 1
fi
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=x86_64 \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13
cmake --build build --config Release --target PHAT_BASS_AU -j 2
AU_PATH="$(find build -name 'PHAT BASS.component' -type d | head -n 1)"
if [ -z "$AU_PATH" ]; then
  echo "Build completed but AU component could not be located."
  exit 1
fi
mkdir -p "$HOME/Library/Audio/Plug-Ins/Components"
cp -R "$AU_PATH" "$HOME/Library/Audio/Plug-Ins/Components/"
echo
echo "Installed PHAT BASS.component to:"
echo "$HOME/Library/Audio/Plug-Ins/Components/"
echo "Restart Logic Pro, then create a Software Instrument track."
echo "Look under AU Instruments > PHAT Audio > PHAT BASS."
read -r -p "Press return to close..."

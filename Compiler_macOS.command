#!/bin/bash
# FM-9 (NINE HANDS | DSP) : compilation locale sous macOS, sans GitHub.
# Il faut : Xcode (ou ses outils en ligne de commande), CMake 3.22 ou plus, Rust (rustup).
cd "$(dirname "$0")" || exit 1
export PATH="$HOME/.cargo/bin:/opt/homebrew/bin:/usr/local/bin:$PATH"
command -v cmake >/dev/null || { echo "CMake est introuvable : brew install cmake (ou https://cmake.org/download/)"; exit 1; }
command -v rustup >/dev/null || { echo "Rust est introuvable : installez-le depuis https://rustup.rs"; exit 1; }
rustup target add aarch64-apple-darwin x86_64-apple-darwin || exit 1
cmake -B build -G Xcode -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=10.13 || exit 1
cmake --build build --config Release --parallel || exit 1
cd build/FM9_artefacts/Release/VST3 || exit 1
xattr -cr "FM-9.vst3"; codesign --force --deep --sign - "FM-9.vst3"
mkdir -p "$HOME/Library/Audio/Plug-Ins/VST3" && cp -R "FM-9.vst3" "$HOME/Library/Audio/Plug-Ins/VST3/"
echo "Termine : FM-9.vst3 installe dans ~/Library/Audio/Plug-Ins/VST3 (relancez le scan des plugins dans Reaper)."

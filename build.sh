#!/bin/bash
# build.sh - Build Script for oyam_os

echo "Building oyam_os bootloader..."

# Check for dependencies
command -v aarch64-linux-gnu-gcc >/dev/null 2>&1 || {
    echo "Error: aarch64-linux-gnu-gcc not found!"
    echo "Please install ARM64 cross-compiler toolchain"
    exit 1
}

# Build bootloader
cd bootloader
make clean
make all
make size

echo "Build complete!"
echo "Bootloader binary: bootloader/build/bootloader.bin"
echo "To run in QEMU: make run"

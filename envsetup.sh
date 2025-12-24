#!/bin/bash
# envsetup.sh - Development Environment Setup

echo "Setting up oyam_os development environment..."

# Install dependencies (for Termux)
if [ -d "/data/data/com.termux" ]; then
    echo "Detected Termux environment"
    pkg install clang make binutils -y
    pkg install qemu-system-arm -y
    
    # Download ARM toolchain if not available
    if ! command -v aarch64-linux-gnu-gcc >/dev/null 2>&1; then
        echo "Downloading ARM toolchain..."
        wget https://developer.arm.com/-/media/Files/downloads/gnu/14.2.rel1/binrel/arm-gnu-toolchain-14.2.rel1-aarch64-aarch64-none-elf.tar.xz
        tar -xf arm-gnu-toolchain-*.tar.xz -C $PREFIX/local/
        export PATH=$PATH:$PREFIX/local/arm-gnu-toolchain-*/bin
    fi
fi

# Setup environment variables
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
export PROJECT_ROOT=$(pwd)

echo "Environment setup complete!"
echo "Project root: $PROJECT_ROOT"
echo "To build: ./build.sh"

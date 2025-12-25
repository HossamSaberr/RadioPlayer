#!/bin/bash
# Quick build script for Radio Player

set -e

echo "======================================"
echo "Radio Player - Build Script"
echo "======================================"
echo ""

# Check if we're in the right directory
if [ ! -f "CMakeLists.txt" ]; then
    echo "Error: CMakeLists.txt not found!"
    echo "Please run this script from the project root directory."
    exit 1
fi

# Create build directory
echo "Creating build directory..."
mkdir -p build
cd build

# Run CMake
echo ""
echo "Configuring with CMake..."
cmake ..

if [ $? -ne 0 ]; then
    echo ""
    echo "CMake configuration failed!"
    echo "Make sure all dependencies are installed."
    echo "Run: ./install_dependencies.sh"
    exit 1
fi

# Build
echo ""
echo "Building Radio Player..."
make -j$(nproc)

if [ $? -ne 0 ]; then
    echo ""
    echo "Build failed!"
    exit 1
fi

echo ""
echo "======================================"
echo "Build successful!"
echo "======================================"
echo ""
echo "To run the application:"
echo "  cd build"
echo "  ./RadioPlayer"
echo ""
echo "Or from this directory:"
echo "  ./build/RadioPlayer"
echo ""
echo "To install system-wide:"
echo "  cd build"
echo "  sudo make install"
echo ""
echo "To create a .deb package:"
echo "  cd build"
echo "  cpack -G DEB"
echo ""

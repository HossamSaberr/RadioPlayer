# Build Instructions for Radio Player

Detailed instructions for building the Radio Player on Ubuntu Linux.

## Prerequisites

### Ubuntu 22.04 LTS or later

```bash
sudo apt-get update
sudo apt-get install -y \
    build-essential \
    cmake \
    git \
    qt6-base-dev \
    qt6-multimedia-dev \
    libqt6multimedia6-plugins \
    qt6-base-private-dev \
    libgl1-mesa-dev \
    gstreamer1.0-tools \
    gstreamer1.0-plugins-base \
    gstreamer1.0-plugins-good \
    gstreamer1.0-plugins-bad \
    gstreamer1.0-plugins-ugly \
    gstreamer1.0-libav \
    libgstreamer1.0-dev \
    libgstreamer-plugins-base1.0-dev
```

### Verify Qt 6 Installation

```bash
qmake6 --version
# or
/usr/lib/qt6/bin/qmake --version
```

Expected output should show Qt version 6.x.x

## Building

### 1. Navigate to Source Directory

```bash
cd /root/Documents/RadioPlayer
```

### 2. Create Build Directory

```bash
mkdir -p build
cd build
```

### 3. Configure with CMake

```bash
cmake ..
```

**Expected output**:
```
-- The CXX compiler identification is GNU ...
-- Found Qt6: ...
-- Configuring done
-- Generating done
```

**If CMake can't find Qt6**, specify the Qt path:
```bash
cmake -DCMAKE_PREFIX_PATH=/usr/lib/x86_64-linux-gnu/cmake/Qt6 ..
```

### 4. Build the Application

```bash
make -j$(nproc)
```

This uses all available CPU cores for faster compilation.

**Expected output**:
```
[ 16%] Building CXX object CMakeFiles/RadioPlayer.dir/src/main.cpp.o
[ 33%] Building CXX object CMakeFiles/RadioPlayer.dir/src/radioplayer.cpp.o
...
[100%] Built target RadioPlayer
```

### 5. Test the Application

```bash
./RadioPlayer
```

The radio icon should appear in your system tray.

## Installation

### Local Installation (Recommended for Testing)

Run directly from the build directory:
```bash
cd /root/Documents/RadioPlayer/build
./RadioPlayer
```

### System-wide Installation

```bash
cd build
sudo make install
```

This installs to:
- `/usr/local/bin/RadioPlayer`
- `/usr/local/share/radioplayer/icon.png`
- `/usr/local/share/radioplayer/stations.json`

After installation, run from anywhere:
```bash
RadioPlayer
```

### Custom Installation Prefix

To install to a different location:
```bash
cmake -DCMAKE_INSTALL_PREFIX=/opt/radioplayer ..
make
sudo make install
```

## Creating a .deb Package

### 1. Install packaging tools

```bash
sudo apt-get install dpkg-dev
```

### 2. Build the package

```bash
cd build
cpack -G DEB
```

### 3. Install the package

```bash
sudo dpkg -i RadioPlayer-1.0.0-Linux.deb
```

### 4. Uninstall the package

```bash
sudo dpkg -r radioplayer
```

## Troubleshooting Build Issues

### Qt 6 Not Found

**Problem**: CMake can't find Qt 6

**Solution 1**: Install Qt 6 dev packages
```bash
sudo apt-get install qt6-base-dev qt6-multimedia-dev
```

**Solution 2**: Specify Qt path
```bash
cmake -DCMAKE_PREFIX_PATH=/usr/lib/x86_64-linux-gnu/cmake/Qt6 ..
```

**Solution 3**: Use qt-cmake wrapper (if available)
```bash
/usr/lib/qt6/bin/qt-cmake ..
```

### Missing GStreamer Plugins

**Problem**: Audio doesn't play

**Solution**: Install all GStreamer plugins
```bash
sudo apt-get install \
    gstreamer1.0-plugins-good \
    gstreamer1.0-plugins-bad \
    gstreamer1.0-plugins-ugly \
    gstreamer1.0-libav
```

### MOC/RCC/UIC Errors

**Problem**: Meta-object compiler errors

**Solution**: Ensure CMAKE_AUTOMOC is enabled (already set in CMakeLists.txt)
```bash
# Clean build
rm -rf build
mkdir build
cd build
cmake ..
make
```

### Linking Errors

**Problem**: Undefined reference errors during linking

**Solution**: Verify all Qt modules are linked
```bash
# Check CMakeLists.txt includes:
# Qt6::Widgets Qt6::Multimedia Qt6::Network
```

### Icon Not Displaying

The app will fall back to system theme icons if custom icon is not found. To convert the SVG icon to PNG:

```bash
sudo apt-get install librsvg2-bin
rsvg-convert -w 64 -h 64 assets/icon.svg -o assets/icon.png
```

Or use ImageMagick:
```bash
sudo apt-get install imagemagick
convert -background none -size 64x64 assets/icon.svg assets/icon.png
```

## Clean Build

To start fresh:

```bash
rm -rf build
mkdir build
cd build
cmake ..
make -j$(nproc)
```

## Build Options

### Debug Build

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### Release Build (Optimized)

```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

### Verbose Build Output

```bash
make VERBOSE=1
```

## Cross-Compilation (Advanced)

For building on one architecture for another (e.g., ARM):

```bash
# Install cross-compiler
sudo apt-get install g++-arm-linux-gnueabihf

# Configure for cross-compilation
cmake -DCMAKE_TOOLCHAIN_FILE=path/to/toolchain.cmake ..
make
```

## Verifying Dependencies

### Check Qt modules

```bash
pkg-config --modversion Qt6Widgets
pkg-config --modversion Qt6Multimedia
```

### Check GStreamer

```bash
gst-inspect-1.0 --version
gst-inspect-1.0 playbin
```

### List all dependencies of the binary

```bash
ldd build/RadioPlayer
```

Should show all Qt and system libraries.

## Performance Tips

- Use Release build for better performance
- Ensure hardware acceleration is enabled for multimedia
- Use `-j$(nproc)` with make for faster compilation

## Next Steps

After successful build:
1. Read [README.md](README.md) for usage instructions
2. Customize `assets/stations.json` with your favorite stations
3. Test all stations for playback
4. Configure auto-start if desired

---

**Build System**: CMake 3.16+  
**Compiler**: GCC 9+ or Clang 10+  
**Qt Version**: 6.2+  
**Platform**: Ubuntu 20.04 LTS or later

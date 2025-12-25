#!/bin/bash
# Installation script for Radio Player on Ubuntu

set -e

echo "======================================"
echo "Radio Player - Dependency Installation"
echo "======================================"
echo ""

echo "This script will install the required dependencies for building Radio Player."
echo "You will need sudo privileges."
echo ""

read -p "Continue? (y/n) " -n 1 -r
echo
if [[ ! $REPLY =~ ^[Yy]$ ]]
then
    echo "Installation cancelled."
    exit 1
fi

echo ""
echo "Updating package lists..."
sudo apt-get update

echo ""
echo "Installing build tools..."
sudo apt-get install -y \
    build-essential \
    cmake \
    git

echo ""
echo "Installing Qt 6 development packages..."
sudo apt-get install -y \
    qt6-base-dev \
    qt6-multimedia-dev \
    qt6-base-private-dev \
    libqt6multimedia6 \
    libqt6multimediawidgets6

echo ""
echo "Installing GStreamer plugins for audio streaming..."
sudo apt-get install -y \
    gstreamer1.0-tools \
    gstreamer1.0-plugins-base \
    gstreamer1.0-plugins-good \
    gstreamer1.0-plugins-bad \
    gstreamer1.0-plugins-ugly \
    gstreamer1.0-libav

echo ""
echo "Installing optional tools..."
sudo apt-get install -y \
    librsvg2-bin \
    dpkg-dev

echo ""
echo "======================================"
echo "Dependencies installed successfully!"
echo "======================================"
echo ""
echo "Next steps:"
echo "1. cd /home/homz/Documents/plyn"
echo "2. mkdir build && cd build"
echo "3. cmake .."
echo "4. make -j\$(nproc)"
echo "5. ./RadioPlayer"
echo ""
echo "For GNOME users: If the tray icon doesn't appear, install AppIndicators:"
echo "  sudo apt-get install gnome-shell-extension-appindicator"
echo "  gnome-extensions enable ubuntu-appindicators@ubuntu.com"
echo ""

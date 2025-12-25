# Radio Player - Quick Start Guide

## 🚀 One-Command Installation

```bash
git clone https://github.com/HossamSaberr/RadioPlayer.git
cd RadioPlayer
sudo ./install.sh
```

That's it! RadioPlayer will be installed and available in your application menu.

---

## 📦 Installation Options

### Option 1: Easy Install Script (Recommended)

```bash
# Clone the repository
git clone https://github.com/HossamSaberr/RadioPlayer.git
cd RadioPlayer

# Install system-wide (with sudo)
sudo ./install.sh

# OR install for current user only (without sudo)
./install.sh
```

The install script will:
- ✅ Check for required dependencies
- ✅ Build the application
- ✅ Install RadioPlayer to your system
- ✅ Add it to your application menu

### Option 2: Manual Build & Run

```bash
# Install dependencies first
sudo apt-get update
sudo apt-get install -y cmake qt6-base-dev qt6-multimedia-dev \
    gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-libav

# Clone and build
git clone https://github.com/HossamSaberr/RadioPlayer.git
cd RadioPlayer
mkdir build && cd build
cmake ..
make -j$(nproc)

# Run directly
./RadioPlayer
```

### Option 3: Create a .deb Package

```bash
cd RadioPlayer/build
cpack -G DEB
sudo dpkg -i RadioPlayer-1.0.0-Linux.deb
```

---

## 🎵 After Installation

### Running RadioPlayer

```bash
# From terminal
RadioPlayer

# Or find it in your application menu under "Sound & Video"
```

### First Time Usage

1. **Look for the radio icon** in your system tray (top-right corner)
2. **Left-click** the icon to start playing
3. **Right-click** to open the menu with all options

---

## 🎛️ Menu Options

| Option | Description |
|--------|-------------|
| ▶ Play | Start playback |
| ⏹ Stop | Stop playback |
| 📻 Stations | Select a station |
| 📡 Discover | Browse 30,000+ online stations |
| 🔊 Volume | Adjust volume (0-100%) |
| ℹ About | App information |
| ✕ Quit | Exit application |

---

## ⚠️ Troubleshooting

### System Tray Icon Not Visible (GNOME)

```bash
sudo apt-get install gnome-shell-extension-appindicator
gnome-extensions enable ubuntu-appindicators@ubuntu.com
# Press Alt+F2, type 'r', press Enter to restart GNOME Shell
```

### No Audio

```bash
sudo apt-get install gstreamer1.0-plugins-good gstreamer1.0-plugins-bad gstreamer1.0-libav
```

### Missing Dependencies

```bash
./install_dependencies.sh
```

---

## 💾 Your Settings Are Saved

The app remembers your last station and volume level.

Config location: `~/.config/RadioPlayer/RadioPlayer.conf`

---

## 🗑️ Uninstall

```bash
# If installed with sudo
sudo rm /usr/local/bin/RadioPlayer
sudo rm -rf /usr/local/share/radioplayer
sudo rm /usr/share/applications/radioplayer.desktop

# If installed without sudo
rm ~/.local/bin/RadioPlayer
rm -rf ~/.local/share/radioplayer
rm ~/.local/share/applications/radioplayer.desktop
```

---

**Enjoy your radio!** 🎧

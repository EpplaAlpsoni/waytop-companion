# Waytop Companion

A customized version of [Waytop](https://github.com/vevota/waytop), featuring a redesigned interface, improved overlay controls, and integration with my Waytop Companion Firefox extension.

## Attribution

**This project is a modified version of Waytop, originally created by [vevota](https://github.com/vevota).**

I am not the original creator of Waytop. This repository contains my personal modifications to the original project.

- **Original project:** https://github.com/vevota/waytop
- **Original developer:** vevota
- **Modified version:** EpplaAlpsoni

This is an unofficial modification and is not affiliated with or endorsed by the original developer.

## Overview

Waytop is a native floating video overlay for Wayland compositors. It allows videos to remain visible above other applications while providing optional mouse click-through functionality.

My modified version focuses on improving the user experience and providing compatibility with my Firefox extension.

![Waytop Companion interface](example.png)

## Modifications

- Redesigned playback interface.
- Rounded overlay corners.
- Smooth playback control transitions.
- Improved window dragging.
- Aspect-ratio-preserving resizing.
- Draggable playback progress bar.
- Hover-activated volume slider.
- Playback speed selection from 0.25× to 2×.
- Independent position locking and click-through functionality.
- Redesigned right-click context menu.
- Firefox extension integration through native messaging.

## Compatibility

This version was developed primarily for my personal setup:

- CachyOS
- Hyprland
- Wayland
- Zen Browser

Compatibility with other Linux distributions, compositors, and Firefox-based browsers is not guaranteed.

## Installation

### Dependencies

For Arch Linux and Arch-based distributions:

```bash
sudo pacman -S --needed base-devel git wayland wayland-protocols egl-wayland libglvnd mpv cairo yt-dlp python
```

### Compilation

```bash
git clone https://github.com/EpplaAlpsoni/waytop-companion.git ~/waytop
cd ~/waytop
make
```

The Firefox extension's native messaging host expects the compiled executable at `~/waytop/waytop`.

## Usage

Launch a video:

```bash
~/waytop/waytop "VIDEO_URL"
```

Launch with a specific overlay size:

```bash
~/waytop/waytop -s 480x270 "VIDEO_URL"
```

Toggle click-through mode:

```bash
~/waytop/waytop -c toggle
```

Close the overlay:

```bash
~/waytop/waytop -c quit
```

## Firefox Extension

This is the customized version of Waytop intended for use with my Waytop Companion Firefox extension.

The extension provides convenient YouTube integration, overlay size selection, click-through controls, and remote overlay management.

The extension requires a locally installed native messaging host to communicate with Waytop.

## Licensing

The original Waytop repository does not currently declare a software license.

All rights to the original source code remain with its respective copyright holders. No ownership of the original project is claimed.

The independently developed Companion extension and native messaging host are licensed separately under the MIT License.

Attribution does not constitute permission to redistribute the original source code.

## Disclaimer

This project was created primarily for personal use. Compatibility, continued maintenance, and technical support are not guaranteed.

For the original implementation, please visit [vevota/waytop](https://github.com/vevota/waytop).

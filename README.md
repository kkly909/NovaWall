<p align="center"><img src="NovaWall.png" width="160" alt="NovaWall"></p>

<h1 align="center">NovaWall</h1>

> Animated video wallpapers for the PS5 home screen

**Created by klykla** · Inspired by and based on LiveShell 1.7.0

---

## About

NovaWall customizes LiveShell by ZiZc3 (AZIZ) to bring animated video wallpapers to the PS5 home screen, with an experimental option to choose a different video for each game or app.

## Discover preview

![NovaWall Discover preview](NovaWall-Discover.gif)

## Features

- Discover and download wallpapers in the app.
- Use your own clips from internal storage or USB.
- Choose a video for each game or app (experimental).

## Compatibility

Target platform: PS5. The creator reports successful testing on firmware 14.42. Other firmware versions have not been verified.

## Installation

These steps follow LiveShell. A PS5 capable of running ELF payloads and a payload loader are required.

1. Download `NovaWall-v2.1.0.elf` from the [v2.1.0 release](https://github.com/kkly909/NovaWall/releases/tag/v2.1.0).
2. Load the ELF through your payload loader.
3. Open NovaWall from Media and use Discover to browse and download wallpapers.
4. Optional: copy your own MP4 files to `/data/LiveShell/video` or a `liveshell` folder on a USB drive.

LiveShell supports H.264 or HEVC 8-bit video up to 4K, with or without sound.

## Release and catalog

[NovaWall v2.1.0](https://github.com/kkly909/NovaWall/releases/tag/v2.1.0) is available. Its assets include the ELF, a SHA-256 checksum, `payloads.json`, `icons.json`, and source archives.

The correspondence between the published source and ELF has not been independently verified. Some internal source filenames retain `liveshell_` because the build references them.

## Credits and license

NovaWall is by klykla, based on LiveShell by AZIZ (ZiZc3): https://github.com/ZiZc3/LiveShell. See CREDITS.txt and LICENSE for attribution and license details.

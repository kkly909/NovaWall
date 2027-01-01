<p align="center"><img src="NovaWall.png" width="160" alt="NovaWall"></p>

<h1 align="center">NovaWall</h1>

> Animated video wallpapers for the PS5 home screen

**Created by klykla** · Inspired by and based on LiveShell 1.7.0

---

## About

NovaWall customizes LiveShell by ZiZc3 (AZIZ) to bring animated video wallpapers to the PS5 home screen, with an experimental option to choose a different video for each game or app.

## Features

- Discover and download wallpapers in the app.
- Use your own clips from internal storage or USB.
- Choose a video for each game or app (experimental).

## Compatibility

Target platform: PS5. Firmware compatibility, including newer releases, has not yet been verified on hardware for NovaWall.

## Installation

These steps follow LiveShell and still need validation for NovaWall. A PS5 capable of running ELF payloads and a payload loader are required.

1. Optional: copy your own MP4 files to /data/LiveShell/video or a liveshell folder on a USB drive.
2. Load the preview `NovaWall-v2.1.0.elf` through your payload loader.
3. Open NovaWall from Media and use Discover to browse and download wallpapers directly. Manual MP4 transfer is optional.

LiveShell supports H.264 or HEVC 8-bit video up to 4K, with or without sound. NovaWall playback still needs hardware verification.

## Releases and catalog

No NovaWall release has been published yet. The PLDMGR catalog requires a release asset, corresponding source and build instructions, and verified links before publication.

The repository includes `NovaWall-v2.1.0.elf` as a preview build. It has not been verified on PS5 hardware, and the exact correspondence between the staged source and ELF has not been independently verified. Some internal source filenames retain `liveshell_` because the build references them.

## Credits and license

NovaWall is by klykla, based on LiveShell by AZIZ (ZiZc3): https://github.com/ZiZc3/LiveShell. See CREDITS.txt and LICENSE for attribution and license details.

# GTs (Beta)

<p align="center">
  <img src="assets/images/gts-trailer.svg" alt="GTs Downhill promotional trailer artwork" width="100%">
</p>

**GTs** is an original downhill mountain-biking game prototype targeting PlayStation 2. The project is set up as an American-made game concept.

## Current prototype
- C++ gameplay foundation with DualShock 2 input.
- Basic bike acceleration, braking, steering, jump state and distance.
- Main menu with Downhill Race, Free Ride and Time Trial selections.
- Scenic mountain and forest menu background with a basic gameplay HUD.
- Original low-poly bicycle and downhill rider OBJ source assets.
- PS2SDK Makefile using the EE toolchain and gsKit.

## Build on GitHub
Every push to `main`, or a manual run of **Build GTs PS2 ELF**, starts GitHub Actions. The workflow downloads the official prebuilt PS2DEV toolchain (including PS2SDK and gsKit) into the temporary runner workspace, compiles the project, and uploads `build/GTs.elf` as the artifact **GTs-PS2-ELF**.

The SDK archive is fetched from the official [ps2dev/ps2dev releases](https://github.com/ps2dev/ps2dev/releases). It is intentionally not committed into this game repository: the toolchain is large and is downloaded for each clean build instead.

## Controls
- D-pad Up / Down: select a game mode
- Cross: start / pedal
- Left analog stick: steer
- Square: brake
- Circle: jump
- Start: return to the menu

## Status
The automated ELF build is configured. This remains an early technical prototype. The OBJ bicycle and rider files are source assets and are **not yet loaded as 3D meshes by the runtime renderer**; the current in-game bike/rider visuals are still drawn with simple GSKit primitives. Full 3D mesh rendering, track collision, skeletal animation, audio and differentiated rules for each mode remain in development.

## Main folders
- `src/`: gameplay and PS2 entry point
- `include/`: shared declarations
- `assets/models/`: bicycle and rider OBJ source assets
- `assets/images/`: README promotional artwork
- `assets/maps/`: track concept files
- `.github/workflows/`: automated PS2SDK download and build

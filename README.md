# GTs (Beta)

<p align="center">
  <img src="assets/images/gts-trailer.svg" alt="GTs Downhill promotional trailer artwork" width="100%">
</p>

**GTs** is an original arcade downhill mountain-biking game project targeting PlayStation 2.

## Current game features

- Main menu with Downhill Race, Free Ride, Time Trial, Settings and Exit.
- Arcade bike controls: acceleration, braking, steering and jump.
- Downhill course distance tracking and finish state for race modes.
- Free Ride has no finish trigger.
- Graphics settings: Low, Medium and High detail.
- Optional camera shake and HUD visibility.
- Expanded forest and mountain scenery, trail perspective lines, rocks, detailed wheel spokes and rider/bike drawing.
- Rider pose animation values and cycling movement.
- DualShock 2 controls.

## Controls

- D-pad Up / Down: navigate menus
- Cross: select / pedal
- Left analog stick: steer
- Square: brake
- Circle: jump
- Start: return to menu or leave Settings

## Build on GitHub

Every push to `main`, or a manual run of **Build GTs PS2 ELF**, starts GitHub Actions. The workflow downloads the official prebuilt PS2DEV toolchain, compiles the project, and uploads `build/GTs.elf` as the artifact **GTs-PS2-ELF**.

## Project status

This is an expanded playable prototype, not a finished commercial-quality game yet. The current renderer uses GSKit primitives and 2D-style perspective drawing. The OBJ bicycle and rider source models are not yet loaded as 3D meshes. Full 3D mesh rendering, proper track collision, physics, audio, memory-card settings, and a complete animated course remain future development tasks.

## Main folders

- `src/`: gameplay, rendering and PS2 entry point
- `include/`: shared declarations
- `assets/models/`: bicycle and rider OBJ source assets
- `assets/images/`: README promotional artwork
- `assets/maps/`: track concept files
- `.github/workflows/`: automated PS2SDK build

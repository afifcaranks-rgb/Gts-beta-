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


## New arcade update

- Added a short loading screen before entering a ride.
- Added four Settings entries: graphics quality, camera shake, HUD, and a sound toggle.
- Added four track obstacles. Riders who stay near the center line at the obstacle can crash.
- Added a short wipeout state, fallen-rider pose, and automatic recovery.
- Corrected the control mapping so Cross accelerates and Square brakes.

### Audio status

The sound toggle is currently a settings placeholder. Actual SPU2 sound playback and bundled IOP audio-driver loading are not connected yet, so this build does not claim to have audible effects. Engine, tire, jump, and crash sounds remain to be integrated and tested in PCSX2 or on hardware.


## Expanded content and gameplay systems

- Five collectible boost pickups along the course.
- Boost meter that fills when a pickup is collected; Circle can spend stored boost.
- Four checkpoint markers tracked during a run.
- Eight generated 1024x1024 material textures for dirt, rock, bark, foliage, metal, fabric, mud and tire rubber.
- Original OBJ/MTL bicycle and rider mesh source files generated for the data pack.
- Original synthesized WAV effects for engine, jump, crash, pickup and checkpoint.
- GitHub Actions now uploads two artifacts: `GTs-PS2-ELF` and `GTs-PS2-Data`. The expanded data archive targets roughly 0.8-1.0 GB uncompressed texture content; actual ZIP size depends on generated texture compression.

**Important technical status:** the data pack is a separate asset archive, not a bootable ISO. The current PS2 renderer still uses GSKit primitive drawing; loading the packaged OBJ/PPM/WAV assets into the live renderer and SPU2 audio system is a separate integration step. The Sound setting is therefore still a placeholder.

## Bootable PS2 ISO packaging

The GitHub Actions workflow now assembles a PlayStation 2 ISO image:
- `SYSTEM.CNF` points to `cdrom0:\\GTs.ELF;1`.
- `GTs.ELF` is placed at the disc root.
- The generated data pack is unpacked under `DATA/` with textures, models, course definitions and audio.
- The workflow uploads `GTs-PS2-ISO` as a separate artifact.

The ISO is a bootable packaging target, but this does not mean every asset is already rendered or played by the current game runtime. OBJ/PPM/WAV loading and course streaming still need to be integrated and tested. The ISO size is determined by the actual generated content and is not artificially padded to 1 GB.

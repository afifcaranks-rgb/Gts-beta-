# GTs (Beta)

GTs is an original downhill mountain-biking game prototype targeting PlayStation 2.

## Current prototype
- C++ gameplay foundation with DualShock 2 input.
- Basic bike acceleration, braking, steering, jump state and distance.
- Pine Ridge downhill track concept and original placeholder assets.
- PS2SDK Makefile using the EE toolchain and gsKit.

## Build on GitHub
Every push to `main`, or a manual run of **Build GTs PS2 ELF**, starts GitHub Actions. The workflow downloads the official prebuilt PS2DEV toolchain (including PS2SDK and gsKit) into the temporary runner workspace, compiles the project, and uploads `build/GTs.elf` as the artifact **GTs-PS2-ELF**.

The SDK archive is fetched from the official [ps2dev/ps2dev releases](https://github.com/ps2dev/ps2dev/releases). It is intentionally not committed into this game repository: the toolchain is large and is downloaded for each clean build instead.

## Local build
Requires Linux with PS2DEV/PS2SDK and gsKit installed.

```sh
export PS2DEV=/opt/ps2dev
export PS2SDK=$PS2DEV/ps2sdk
export GSKIT=$PS2DEV/gsKit
export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PS2DEV/dvp/bin:$PS2SDK/bin:$PATH"
make
```

Expected output: `build/GTs.elf`.

## Controls
- Left analog stick: steer
- Cross: pedal / accelerate
- Square: brake
- Circle: jump (prototype input)

## Status
The automated ELF build is now configured. The current executable is only an early technical prototype: 3D rendering, track collision, rider/bike animation, audio, menus and complete gameplay remain in development.

## Main folders
- `src/`: gameplay and PS2 entry point
- `include/`: shared declarations
- `assets/models/`: model placeholders
- `assets/maps/`: track concept files
- `.github/workflows/`: automated PS2SDK download and build

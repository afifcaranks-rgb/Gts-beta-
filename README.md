# GTs (Beta)

Is beta bro.

GTs is an original downhill mountain-biking game prototype targeting PlayStation 2.

## Prototype contents
- C++ gameplay foundation with DualShock 2 input.
- Bike handling prototype: steering, acceleration, braking, jump input, speed and distance.
- Pine Ridge downhill track concept.
- Original low-poly OBJ placeholders for bike and rider.
- PS2SDK build starter.

## Build requirements
A Linux environment with PS2DEV/PS2SDK and gsKit installed.

```sh
export PS2DEV=/opt/ps2dev
export PATH="$PS2DEV/bin:$PS2DEV/ee/bin:$PS2DEV/iop/bin:$PATH"
make
```

Expected output: `build/GTs.elf`.

## Controls
- Left analog stick: steer
- Cross: pedal / accelerate
- Square: brake
- Circle: jump (prototype input)

## Status
This is an early source prototype, not a finished game or ELF build. 3D rendering, track collision, animation playback, audio, menus and full gameplay are still being developed.

## Structure
- `src/`: gameplay and PS2 entry point
- `include/`: shared declarations
- `assets/models/`: original model placeholders
- `assets/maps/`: track concept files

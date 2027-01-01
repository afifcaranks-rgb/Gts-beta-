# GTs gameplay design

## Pine Ridge downhill
- One continuous forest descent with a dirt trail, banked turns, rock gardens, a wooden bridge and a finish gate.
- Checkpoints divide the course into readable sections.
- Track boundaries and collision volumes must be authored alongside visual geometry.

## Bike handling
- Acceleration is controlled by Cross, braking by Square and steering by the left analog stick.
- Speed is limited by slope, traction and braking rather than a single arcade boost.
- Jumping requires a ramp or terrain edge. Air control is weaker than ground steering.
- Landing uses suspension compression and a short stability window.

## Race loop
1. Countdown at the start gate.
2. Descend through checkpoints.
3. Reach the finish gate.
4. Show elapsed time and checkpoint results.
5. Restart or return to the title screen.

## Content pipeline
Models should be authored as low-poly meshes with separate materials for frame, tires, fork, rider clothing and helmet. Textures should use small power-of-two dimensions and be mipmapped only when memory allows. Audio should be streamed or loaded per course section to respect PS2 memory limits.

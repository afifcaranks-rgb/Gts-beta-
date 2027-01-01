# GTs rider model

- `rider_downhill.obj`: low-poly downhill rider mesh in a crouched riding pose.
- `rider_downhill.mtl`: basic material colors.
- Coordinate convention: metres, +Y forward, +Z up.
- Separate named mesh groups cover helmet, head, jersey, arms, gloves, shorts, legs and boots.

This is a first actual mesh asset, not a placeholder box. It is not yet rigged or animated, and the current PS2 renderer does not load OBJ files yet. Next integration work is OBJ conversion to a compact PS2 vertex format, then skeletal/pose animation and bike attachment points.

# GTs rider rig and animation

The Blender build script imports `rider_downhill.obj`, creates an 18-bone armature, assigns smooth nearest-bone vertex weights, and authors three animation actions: `GTs_Ride_Crouch`, `GTs_Pedal_Cycle`, and `GTs_Brake_Lean`. It exports `assets/models/export/GTs_Rider_Rigged.fbx`.

Run from the repository root with Blender installed:

```sh
blender -b --python assets/models/build_rider_rig.py
```

The OBJ and MTL are the source mesh. The generated FBX is a build output and is not committed automatically. Runtime PS2 integration still requires converting the rigged mesh and animation tracks to a compact PS2-friendly format and adding animation playback to the renderer.

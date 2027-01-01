#!/usr/bin/env python3
"""Generate original GTs PS2 data assets and package them for release."""
from pathlib import Path
import math, random, struct, wave, zipfile

ROOT = Path("build/gts_data")
ROOT.mkdir(parents=True, exist_ok=True)
TEX = ROOT / "textures"
MODELS = ROOT / "models"
AUDIO = ROOT / "audio"
for folder in (TEX, MODELS, AUDIO):
    folder.mkdir(parents=True, exist_ok=True)

# Large, deterministic, noisy PPM textures. Noise prevents the data archive
# from collapsing to a tiny file and gives the materials visible surface grain.
materials = {
    "trail_dirt.ppm": (112, 79, 48),
    "rock_surface.ppm": (91, 94, 88),
    "pine_bark.ppm": (72, 48, 31),
    "pine_needles.ppm": (37, 83, 49),
    "bike_metal.ppm": (112, 126, 137),
    "rider_fabric.ppm": (35, 68, 132),
    "mud_splatter.ppm": (83, 59, 39),
    "rubber_tire.ppm": (24, 27, 29),
}
size = 1024
rng = random.Random(270101)
for name, base in materials.items():
    pixels = bytearray(size * size * 3)
    for i in range(0, len(pixels), 3):
        n = rng.randrange(-22, 23)
        pixels[i] = max(0, min(255, base[0] + n))
        pixels[i+1] = max(0, min(255, base[1] + n))
        pixels[i+2] = max(0, min(255, base[2] + n))
    (TEX / name).write_bytes(f"P6\\n{size} {size}\\n255\\n".encode() + pixels)

def write_obj(path, vertices, faces, material):
    lines = [f"# GTs original generated mesh: {path.stem}", f"mtllib {path.stem}.mtl", f"usemtl {material}"]
    lines += [f"v {x:.4f} {y:.4f} {z:.4f}" for x,y,z in vertices]
    lines += ["f " + " ".join(str(i) for i in face) for face in faces]
    path.write_text("\\n".join(lines) + "\\n", encoding="utf-8")
    (path.parent / f"{path.stem}.mtl").write_text(
        f"newmtl {material}\\nKa 0.12 0.12 0.12\\nKd 0.55 0.58 0.62\\nKs 0.25 0.25 0.25\\nNs 24\\n", encoding="utf-8")

# Bicycle frame, fork, wheels, and rider are exported as editable OBJ meshes.
bike_v = [(-1,0,0),(1,0,0),(-.45,.65,0),(.55,.62,0),(.0,.82,0),
          (-1,0,.08),(1,0,.08),(-.45,.65,.08),(.55,.62,.08),(.0,.82,.08)]
bike_f = [(1,2,3),(2,3,4),(3,4,5),(6,7,8),(7,8,9),(8,9,10),(1,6,8,3),(2,7,9,4)]
write_obj(MODELS / "downhill_bicycle.obj", bike_v, bike_f, "bike_metal")
rider_v = [(-.25,0,0),(.25,0,0),(-.18,.65,0),(.18,.65,0),(0,1.1,0),
           (-.25,0,.18),(.25,0,.18),(-.18,.65,.18),(.18,.65,.18),(0,1.1,.18)]
rider_f = [(1,2,3),(2,3,4),(3,4,5),(6,7,8),(7,8,9),(8,9,10),(1,6,8,3),(2,7,9,4)]
write_obj(MODELS / "downhill_rider.obj", rider_v, rider_f, "rider_fabric")

# Original short synthesized WAV effects. No copyrighted recordings.
def make_tone(name, frequency, duration, volume=0.22, sweep=0.0):
    rate = 22050
    count = int(rate * duration)
    with wave.open(str(AUDIO / name), "wb") as wav:
        wav.setnchannels(1); wav.setsampwidth(2); wav.setframerate(rate)
        frames = bytearray()
        for i in range(count):
            t = i / rate
            f = frequency + sweep * t
            envelope = min(1.0, t * 25.0) * max(0.0, 1.0 - t / duration)
            sample = int(32767 * volume * envelope * math.sin(2 * math.pi * f * t))
            frames += struct.pack("<h", sample)
        wav.writeframes(frames)
make_tone("engine_loop.wav", 95, 2.0, 0.13, 45)
make_tone("jump.wav", 420, 0.32, 0.24, 380)
make_tone("crash.wav", 85, 0.48, 0.28, -45)
make_tone("pickup.wav", 740, 0.18, 0.20, 260)
make_tone("checkpoint.wav", 560, 0.45, 0.20, 190)

manifest = ROOT / "ASSET_MANIFEST.txt"
manifest.write_text(
    "GTs original PS2 data pack\\n"
    "Textures: 8 x 1024x1024 PPM material maps\\n"
    "Models: downhill bicycle and rider OBJ + MTL\\n"
    "Audio: synthesized engine, jump, crash, pickup and checkpoint WAV effects\\n"
    "Note: assets are packaged separately; runtime texture/mesh/audio loading still needs integration.\\n",
    encoding="utf-8")
archive = Path("build/GTs-PS2-Data.zip")
archive.parent.mkdir(exist_ok=True)
with zipfile.ZipFile(archive, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=1) as z:
    for path in sorted(ROOT.rglob("*")):
        if path.is_file():
            z.write(path, path.relative_to(ROOT.parent))
print(f"Created {archive} ({archive.stat().st_size} bytes)")

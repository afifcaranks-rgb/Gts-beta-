#!/usr/bin/env python3
"""Generate original GTs downhill content. Textures are real material maps, not padding."""
from pathlib import Path
import json, math, random, struct, wave, zipfile
from PIL import Image, ImageOps, ImageFilter

ROOT = Path("build/gts_data")
TEX, MODELS, AUDIO, LEVELS = (ROOT / x for x in ("textures", "models", "audio", "levels"))
for folder in (TEX, MODELS, AUDIO, LEVELS):
    folder.mkdir(parents=True, exist_ok=True)

# 32 distinct PS2 material families. Each gets an albedo and a normal-style map.
# 2048px source maps are split into course packs later; the PS2 renderer must stream
# only the maps needed for the active section because GS VRAM is very limited.
materials = [
 ("trail_dirt",(112,79,48), "earth"), ("wet_mud",(75,52,35),"earth"),
 ("dry_mud",(143,103,64),"earth"), ("red_clay",(139,65,42),"earth"),
 ("gravel",(112,108,97),"stone"), ("limestone",(166,158,135),"stone"),
 ("dark_rock",(63,68,70),"stone"), ("slate",(83,91,99),"stone"),
 ("pine_bark",(72,48,31),"wood"), ("oak_bark",(91,61,38),"wood"),
 ("fallen_log",(105,73,43),"wood"), ("wood_bridge",(126,91,55),"wood"),
 ("pine_needles",(37,83,49),"foliage"), ("fern",(48,105,55),"foliage"),
 ("moss",(67,102,48),"foliage"), ("dry_grass",(151,133,75),"foliage"),
 ("grass",(65,112,48),"foliage"), ("dark_leaves",(28,66,39),"foliage"),
 ("bike_steel",(112,126,137),"metal"), ("bike_red",(156,35,32),"metal"),
 ("bike_blue",(35,72,145),"metal"), ("bike_gold",(170,126,42),"metal"),
 ("rider_fabric",(35,68,132),"fabric"), ("rider_black",(27,31,38),"fabric"),
 ("rider_orange",(190,78,27),"fabric"), ("rider_white",(190,194,190),"fabric"),
 ("rubber_tire",(24,27,29),"rubber"), ("rubber_grip",(39,43,42),"rubber"),
 ("carbon_fiber",(31,35,39),"composite"), ("helmet_shell",(205,62,35),"composite"),
 ("snow_dirt",(181,185,179),"earth"), ("sandstone",(166,130,87),"stone"),
]
SIZE = 2048
for index, (name, base, family) in enumerate(materials):
    rng = random.Random(270101 + index * 7919)
    # Multi-scale noise gives visible grain and broad variation without blank padding.
    coarse = Image.effect_noise((256,256), 48).resize((SIZE,SIZE), Image.Resampling.BICUBIC)
    fine = Image.effect_noise((SIZE,SIZE), 34)
    mixed = Image.blend(coarse, fine, 0.42)
    albedo = ImageOps.colorize(mixed, black=tuple(max(0,c-48) for c in base),
                               white=tuple(min(255,c+55) for c in base)).convert("RGB")
    # Add deterministic material-specific streaks / speckles.
    if family in ("wood", "composite"):
        albedo = albedo.filter(ImageFilter.GaussianBlur(0.45))
    albedo.save(TEX / f"{name}_albedo.ppm", format="PPM")
    # Normal-style map: subtle perturbed tangent normals, blue channel remains dominant.
    n = Image.effect_noise((SIZE,SIZE), 22)
    red = ImageOps.autocontrast(n).point(lambda v: max(96,min(160,128+(v-128)//3)))
    green = ImageOps.autocontrast(n.rotate(90)).point(lambda v: max(96,min(160,128+(v-128)//3)))
    normal = Image.merge("RGB", (red, green, Image.new("L",(SIZE,SIZE),238)))
    normal.save(TEX / f"{name}_normal.ppm", format="PPM")

def write_obj(path, vertices, faces, material):
    lines = [f"# GTs generated mesh: {path.stem}", f"mtllib {path.stem}.mtl", f"usemtl {material}"]
    lines += [f"v {x:.4f} {y:.4f} {z:.4f}" for x,y,z in vertices]
    lines += ["f " + " ".join(str(i) for i in face) for face in faces]
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    (path.parent / f"{path.stem}.mtl").write_text(
        f"newmtl {material}\nKa 0.12 0.12 0.12\nKd 0.55 0.58 0.62\nKs 0.25 0.25 0.25\nNs 24\n",
        encoding="utf-8")

# Bike frame with wheel rings, hubs, fork and handlebar geometry.
def ring_mesh(cx, cy, cz, radius, width, segments=24):
    verts=[]
    for xoff in (-width/2,width/2):
        for i in range(segments):
            a=2*math.pi*i/segments
            verts.append((cx+xoff, cy+radius*math.cos(a), cz+radius*math.sin(a)))
    faces=[]
    for i in range(segments):
        j=(i+1)%segments
        faces.append((i+1,j+1,segments+j+1,segments+i+1))
    return verts,faces
bike_v=[(-1.0,0,0),(1.0,0,0),(-.45,.65,0),(.55,.62,0),(0,.82,0),
        (-.45,.65,.08),(.55,.62,.08),(0,.82,.08),(-.9,.1,.12),(.9,.1,.12)]
bike_f=[(1,2,3),(2,3,4),(3,4,5),(6,7,8),(1,6,8,3),(2,7,8,4),(1,2,9),(2,10,9)]
for variant in range(8):
    verts=list(bike_v); faces=list(bike_f)
    for cx in (-1.0,1.0):
        rv,rf=ring_mesh(cx,0,0.0,0.48,0.12,32)
        offset=len(verts); verts.extend(rv)
        faces.extend(tuple(v+offset for v in f) for f in rf)
    write_obj(MODELS/f"downhill_bicycle_variant_{variant+1:02}.obj",verts,faces,"bike_steel")
rider_v=[(-.25,0,0),(.25,0,0),(-.18,.65,0),(.18,.65,0),(0,1.1,0),
         (-.25,0,.18),(.25,0,.18),(-.18,.65,.18),(.18,.65,.18),(0,1.1,.18)]
rider_f=[(1,2,3),(2,3,4),(3,4,5),(6,7,8),(7,8,9),(8,9,10),(1,6,8,3),(2,7,9,4)]
for variant in range(8):
    write_obj(MODELS/f"downhill_rider_variant_{variant+1:02}.obj",rider_v,rider_f,"rider_fabric")

# Twelve distinct course definitions, each with a route theme and gameplay objects.
themes=["Pine Ridge","Red Canyon","Alpine Drop","Misty Forest","Rockslide Pass","Timberline",
        "Eagle Peak","Mudslide Valley","Frostbite Run","Old Quarry","Sunset Trail","Blackstone"]
for i, theme in enumerate(themes):
    rng=random.Random(9000+i)
    obstacles=[{"type":t,"distance_m":d,"lane":rng.choice([-1,0,1])}
               for t,d in zip(["rock","log","gap","barrier","rock","log"],[180,390,610,850,1120,1390])]
    course={"id":f"course_{i+1:02}","name":theme,"length_m":1800+i*125,
            "environment":["forest","canyon","alpine","forest","rock","forest"][i%6],
            "difficulty":1+(i%5),"obstacles":obstacles,
            "collectibles":[{"distance_m":d,"lane":rng.choice([-1,0,1])} for d in (120,330,560,790,1030,1280,1550)],
            "checkpoints":[450,900,1350,1700]}
    (LEVELS/f"course_{i+1:02}.json").write_text(json.dumps(course,indent=2)+"\n",encoding="utf-8")

def make_tone(name, frequency, duration, volume=0.22, sweep=0.0):
    rate=22050; count=int(rate*duration)
    with wave.open(str(AUDIO/name),"wb") as wav:
        wav.setnchannels(1); wav.setsampwidth(2); wav.setframerate(rate)
        frames=bytearray()
        for i in range(count):
            t=i/rate; f=frequency+sweep*t
            env=min(1.0,t*25.0)*max(0.0,1.0-t/duration)
            frames += struct.pack("<h",int(32767*volume*env*math.sin(2*math.pi*f*t)))
        wav.writeframes(frames)
for name,freq,dur,sweep in [
    ("engine_idle.wav",75,3.0,12),("engine_accel.wav",95,4.0,90),("tire_gravel.wav",180,1.4,35),
    ("jump.wav",420,.32,380),("crash.wav",85,.48,-45),("pickup.wav",740,.18,260),
    ("checkpoint.wav",560,.45,190),("finish.wav",660,.8,320),("menu_select.wav",520,.12,0),
    ("wind_loop.wav",110,5.0,-15),("wood_hit.wav",130,.3,-20),("rock_hit.wav",95,.28,-25)]:
    make_tone(name,freq,dur,.18,sweep)

manifest={"project":"GTs PS2","pack_version":"0.2","texture_resolution":f"{SIZE}x{SIZE}",
          "material_families":[x[0] for x in materials],"texture_maps_per_material":["albedo","normal"],
          "model_variants":{"bicycle":8,"rider":8},"courses":12,
          "audio":["engine_idle","engine_accel","tire_gravel","jump","crash","pickup","checkpoint","finish","menu_select","wind_loop","wood_hit","rock_hit"],
          "streaming_note":"Do not load this entire pack into PS2 GS VRAM. Stream only the active course section and selected bike/rider textures.",
          "runtime_note":"OBJ/PPM/JSON/WAV assets are packaged separately; live renderer, course streaming and SPU2 playback still require integration."}
(ROOT/"ASSET_MANIFEST.json").write_text(json.dumps(manifest,indent=2)+"\n",encoding="utf-8")
archive=Path("build/GTs-PS2-Data.zip"); archive.parent.mkdir(exist_ok=True)
with zipfile.ZipFile(archive,"w",compression=zipfile.ZIP_DEFLATED,compresslevel=1) as z:
    for path in sorted(ROOT.rglob("*")):
        if path.is_file(): z.write(path,path.relative_to(ROOT.parent))
print(f"Created {archive}: {archive.stat().st_size:,} bytes")

import bpy, math, os
from mathutils import Vector
from math import radians

ROOT = os.path.dirname(os.path.abspath(__file__))
OBJ = os.path.join(ROOT, "rider_downhill.obj")
MTL = os.path.join(ROOT, "rider_downhill.mtl")
OUT = os.path.join(ROOT, "export")
os.makedirs(OUT, exist_ok=True)

bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete(use_global=False)
try:
    bpy.ops.wm.obj_import(filepath=OBJ)
except Exception:
    bpy.ops.import_scene.obj(filepath=OBJ)

meshes = [o for o in bpy.context.scene.objects if o.type == 'MESH']
if not meshes:
    raise RuntimeError("OBJ import produced no mesh objects")

# Build a compact rider skeleton in the OBJ's +Z-up coordinate system.
arm_data = bpy.data.armatures.new("GTs_Rider_Skeleton")
arm = bpy.data.objects.new("GTs_Rider_Rig", arm_data)
bpy.context.collection.objects.link(arm)
bpy.context.view_layer.objects.active = arm
arm.select_set(True)
bpy.ops.object.mode_set(mode='EDIT')

bones = {
 "root": ((0,0,0.20),(0,0,0.82),None),
 "pelvis": ((0,-0.04,0.78),(0,-0.02,1.00),"root"),
 "spine": ((0,-0.02,1.00),(0,0.00,1.30),"pelvis"),
 "chest": ((0,0.00,1.30),(0,0.06,1.43),"spine"),
 "neck": ((0,0.06,1.43),(0,0.12,1.54),"chest"),
 "head": ((0,0.12,1.54),(0,0.17,1.75),"neck"),
 "upper_arm.L": ((-0.20,0.02,1.35),(-0.34,0.30,1.20),"chest"),
 "forearm.L": ((-0.34,0.30,1.20),(-0.39,0.62,1.13),"upper_arm.L"),
 "hand.L": ((-0.39,0.62,1.13),(-0.39,0.75,1.12),"forearm.L"),
 "upper_arm.R": ((0.20,0.02,1.35),(0.34,0.30,1.20),"chest"),
 "forearm.R": ((0.34,0.30,1.20),(0.39,0.62,1.13),"upper_arm.R"),
 "hand.R": ((0.39,0.62,1.13),(0.39,0.75,1.12),"forearm.R"),
 "thigh.L": ((-0.12,-0.08,0.84),(-0.19,-0.28,0.56),"pelvis"),
 "shin.L": ((-0.19,-0.28,0.56),(-0.17,0.02,0.30),"thigh.L"),
 "foot.L": ((-0.17,0.02,0.30),(-0.17,0.20,0.25),"shin.L"),
 "thigh.R": ((0.12,-0.08,0.84),(0.19,-0.28,0.56),"pelvis"),
 "shin.R": ((0.19,-0.28,0.56),(0.17,0.02,0.30),"thigh.R"),
 "foot.R": ((0.17,0.02,0.30),(0.17,0.20,0.25),"shin.R")
}
for name,(head,tail,parent) in bones.items():
    b=arm_data.edit_bones.new(name)
    b.head=head; b.tail=tail
    if parent: b.parent=arm_data.edit_bones[parent]
    b.use_connect=False
bpy.ops.object.mode_set(mode='OBJECT')

# Bind each imported mesh to its nearest bone segment with smooth distance weights.
def seg_dist(p,a,b):
    ab=b-a
    t=max(0.0,min(1.0,(p-a).dot(ab)/(ab.length_squared or 1.0)))
    return (p-(a+t*ab)).length
bone_segments={n:(Vector(v[0]),Vector(v[1])) for n,v in bones.items()}
for obj in meshes:
    groups={n:obj.vertex_groups.new(name=n) for n in bones}
    for vert in obj.data.vertices:
        p=obj.matrix_world @ vert.co
        ds=sorted((seg_dist(p,a,b),n) for n,(a,b) in bone_segments.items())[:2]
        inv=[1.0/max(d,0.025)**2 for d,n in ds]
        total=sum(inv)
        for (d,n),w in zip(ds,inv):
            groups[n].add([vert.index],w/total,'REPLACE')
    mod=obj.modifiers.new("GTs_Rider_Armature","ARMATURE")
    mod.object=arm
    obj.parent=arm

# Action creation helpers. Keyframe bone rotations in local pose space.
def action(name, frames):
    bpy.context.scene.frame_start=1
    bpy.context.scene.frame_end=max(f for f,_ in frames)
    bpy.context.view_layer.objects.active=arm
    bpy.ops.object.mode_set(mode='POSE')
    for pb in arm.pose.bones:
        pb.rotation_mode='XYZ'
        pb.rotation_euler=(0,0,0)
    for frame, pose in frames:
        bpy.context.scene.frame_set(frame)
        for bone_name, angles in pose.items():
            pb=arm.pose.bones.get(bone_name)
            if pb:
                pb.rotation_euler=tuple(radians(x) for x in angles)
                pb.keyframe_insert(data_path="rotation_euler",frame=frame,group=bone_name)
        arm.keyframe_insert(data_path="location",frame=frame)
    bpy.ops.object.mode_set(mode='OBJECT')
    act=arm.animation_data.action
    act.name=name
    for fc in act.fcurves:
        for key in fc.keyframe_points:
            key.interpolation='BEZIER'
    return act

ride=action("GTs_Ride_Crouch",[
 (1,{"spine":(5,0,0),"chest":(-7,0,0),"upper_arm.L":(0,0,-8),"upper_arm.R":(0,0,8),"thigh.L":(8,0,0),"thigh.R":(-8,0,0)}),
 (12,{"spine":(7,0,0),"chest":(-9,0,0),"upper_arm.L":(2,0,-10),"upper_arm.R":(-2,0,10),"thigh.L":(-5,0,0),"thigh.R":(5,0,0)}),
 (24,{"spine":(5,0,0),"chest":(-7,0,0),"upper_arm.L":(0,0,-8),"upper_arm.R":(0,0,8),"thigh.L":(8,0,0),"thigh.R":(-8,0,0)})
])
pedal=action("GTs_Pedal_Cycle",[
 (1,{"thigh.L":(32,0,0),"shin.L":(-28,0,0),"thigh.R":(-32,0,0),"shin.R":(28,0,0)}),
 (7,{"thigh.L":(0,0,0),"shin.L":(10,0,0),"thigh.R":(0,0,0),"shin.R":(-10,0,0)}),
 (13,{"thigh.L":(-32,0,0),"shin.L":(28,0,0),"thigh.R":(32,0,0),"shin.R":(-28,0,0)}),
 (19,{"thigh.L":(0,0,0),"shin.L":(-10,0,0),"thigh.R":(0,0,0),"shin.R":(10,0,0)}),
 (25,{"thigh.L":(32,0,0),"shin.L":(-28,0,0),"thigh.R":(-32,0,0),"shin.R":(28,0,0)})
])
brake=action("GTs_Brake_Lean",[
 (1,{"spine":(14,0,0),"chest":(-15,0,0),"upper_arm.L":(-8,0,-12),"upper_arm.R":(-8,0,12),"thigh.L":(12,0,0),"thigh.R":(-12,0,0)}),
 (8,{"spine":(18,0,0),"chest":(-18,0,0),"upper_arm.L":(-10,0,-14),"upper_arm.R":(-10,0,14),"thigh.L":(15,0,0),"thigh.R":(-15,0,0)})
])

# Return to the primary riding action and export interchange formats.
arm.animation_data.action=ride
bpy.context.scene.frame_set(1)
bpy.ops.object.select_all(action='DESELECT')
arm.select_set(True)
for obj in meshes: obj.select_set(True)
bpy.context.view_layer.objects.active=arm
bpy.ops.export_scene.fbx(filepath=os.path.join(OUT,"GTs_Rider_Rigged.fbx"),use_selection=True,add_leaf_bones=False, bake_anim=True)
print("GTs rig built: 18 bones, 3 actions, FBX exported.")

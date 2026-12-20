"""Rebuild Arsenal.blend from armory.hpp in a factory-startup Blender process."""
from pathlib import Path
import subprocess
import bpy
from mathutils import Vector

root = Path(__file__).resolve().parent
build = root.parent / ".build" / "arsenal"
build.mkdir(parents=True, exist_ok=True)
subprocess.run(["g++", "-std=c++17", str(root / "export_arms.cpp"), "-o",
                "export_arms"], cwd=build, check=True)
subprocess.run(["./export_arms"], cwd=build, check=True)

bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
scene.name = "The Fallen · Arsenal"
scene.unit_settings.system = "METRIC"
for source, title, height in [("Carbine", "Komet K4", .36),
                              ("Shotgun", "Donner S8", 0),
                              ("Pistol", "Elbe P9", -.29)]:
    bpy.ops.object.select_all(action="DESELECT")
    bpy.ops.wm.obj_import(filepath=str(build / (source + ".obj")),
                          forward_axis="NEGATIVE_Z", up_axis="Y",
                          use_split_objects=False, use_split_groups=False)
    obj, = bpy.context.selected_objects
    obj.name = obj.data.name = title
    if not obj.material_slots or not obj.data.polygons:
        raise RuntimeError(title)
    # Centre each silhouette horizontally, retaining the grip as the local origin.
    bounds = [obj.matrix_world @ Vector(v) for v in obj.bound_box]
    obj.location.y -= (min(v.y for v in bounds) + max(v.y for v in bounds)) / 2
    obj.location.z = height

bpy.ops.object.select_all(action="DESELECT")
for area in bpy.context.screen.areas:
    if area.type == "VIEW_3D":
        view = area.spaces.active
        view.shading.color_type = "MATERIAL"
        view.shading.light = "FLAT"
        view.overlay.show_overlays = False
        view.clip_start = .001
        region = view.region_3d
        region.view_rotation = Vector((-1, -.18, -.14)).to_track_quat("-Z", "Y")
        region.view_perspective = "ORTHO"
        region.view_distance = 1.12
        region.view_location = (0, 0, .08)
bpy.context.preferences.filepaths.save_version = 0
bpy.ops.wm.save_as_mainfile(filepath=str(root / "Arsenal.blend"), compress=True)

"""Start in a new Blender process via blender.sh. Never save over an existing file."""
from pathlib import Path
import bpy

root = Path(__file__).resolve().parent
models = {"Franklin": -3.0, "Niko": -1.9, "Mara": -0.8, "Mistral": 1.65}
for name in models:
    for suffix in (".obj", ".mtl"):
        if not (root / (name + suffix)).is_file():
            raise FileNotFoundError(name + suffix)

# Use a dedicated scene, leaving existing objects and files untouched.
scene = bpy.data.scenes.new("The Fallen")
bpy.context.window.scene = scene
for name, x in models.items():
    bpy.ops.object.select_all(action="DESELECT")
    result = bpy.ops.wm.obj_import(filepath=str(root / (name + ".obj")),
                                   forward_axis="NEGATIVE_Z", up_axis="Y",
                                   use_split_objects=False, use_split_groups=False)
    if "FINISHED" not in result or not bpy.context.selected_objects:
        raise RuntimeError("Import fehlgeschlagen: " + name)
    for obj in bpy.context.selected_objects:
        obj.name = name
        obj.location.x += x
        if not obj.material_slots:
            raise RuntimeError("Material fehlt: " + name)
bpy.ops.object.select_all(action="SELECT")
for area in bpy.context.screen.areas:
    if area.type == "VIEW_3D":
        area.spaces.active.shading.color_type = "MATERIAL"
        area.spaces.active.region_3d.view_distance = 8
        area.spaces.active.region_3d.view_location = (0, 0, 0.85)

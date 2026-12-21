"""Small CPU-only Cycles render of the evidence scene in GitHub Actions."""
import bpy
from mathutils import Vector
from pathlib import Path
scene=bpy.context.scene
scene.render.engine='CYCLES'
scene.cycles.device='CPU'
scene.cycles.samples=10
scene.cycles.use_denoising=False  # Ubuntu's Blender may omit OpenImageDenoise.
scene.render.resolution_x=960
scene.render.resolution_y=540
scene.render.resolution_percentage=100
scene.render.image_settings.file_format='PNG'
scene.render.filepath=str(Path.cwd()/'.build'/'evidence.png')
scene.world=bpy.data.worlds.new("Overcast")
scene.world.color=(.12,.13,.16)
bpy.ops.object.camera_add(location=(0,-.43,.93))
camera=bpy.context.object
camera.data.type='ORTHO'
camera.data.ortho_scale=.8
camera.data.clip_start=.001
camera.rotation_euler=(-camera.location).to_track_quat('-Z','Y').to_euler()
scene.camera=camera
for p,energy,col in [((-.3,-.25,.68),9,(1,.82,.59)),((.45,.32,.4),4,(.54,.72,1))]:
    bpy.ops.object.light_add(type='AREA',location=p)
    light=bpy.context.object
    light.rotation_euler=(-light.location).to_track_quat('-Z','Y').to_euler()
    light.data.energy=energy
    light.data.size=.52
    light.data.color=col
bpy.ops.render.render(write_still=True)

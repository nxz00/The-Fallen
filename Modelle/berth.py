"""Bevelled steel mooring fixtures, exported in metres for Unreal."""
import bpy,struct
from pathlib import Path
root=Path(__file__).parent
bpy.ops.wm.read_factory_settings(use_empty=True)
data=bytearray()
def piece(x,y,z,r,h,c,cube=False):
    loc=(x,y,z)
    if cube:
        bpy.ops.mesh.primitive_cube_add(size=1,location=loc)
        bpy.context.object.dimensions=(r,0.65,h)
        bpy.ops.object.transform_apply(location=False,rotation=False,scale=True)
    else:bpy.ops.mesh.primitive_cylinder_add(vertices=24,radius=r,depth=h,location=loc)
    ob=bpy.context.object
    mat=bpy.data.materials.new('Dock steel')
    mat.diffuse_color=(*(a/255 for a in c),1)
    ob.data.materials.append(mat)
    b=ob.modifiers.new('Rolled rim','BEVEL')
    b.width=min(.016,h*.15);b.segments=2
    bpy.ops.object.modifier_apply(modifier=b.name)
    mesh=ob.data
    mesh.calc_loop_triangles()
    for t in mesh.loop_triangles:
        coords=[]
        for i in t.vertices:
            a,d,f=ob.matrix_world@mesh.vertices[i].co
            coords.extend(round(v*500) for v in (a,f,-d))
        data.extend(struct.pack('<3B9h',*c,*coords))
steel=(47,54,67);paint=(242,142,38)
piece(0,0,.06,1.12,.12,steel,True)
for s in [-1,1]:
    piece(.26*s,0,.32,.14,.46,steel)
    piece(.26*s,0,.56,.2,.1,paint)
    for k in [-1,1]:piece(.43*s,.23*k,.14,.046,.048,paint)
(root/'Berth.bin').write_bytes(struct.pack('<I',len(data)//21)+data)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Berth.blend'))

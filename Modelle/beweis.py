"""blender -b --factory-startup --python-exit-code 1 -P Modelle/beweis.py"""
import bpy
import struct
from math import sin, cos, tau
from pathlib import Path
from mathutils import Vector

root = Path(__file__).resolve().parent
bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
materials = {}
ink, cream, red, brass = 0x18212B, 0xFFEAC1, 0xF4502C, 0xD6A557


def group(name, x, y, z, angle):
    global parent
    parent = bpy.data.objects.new(name, None)
    scene.collection.objects.link(parent)
    parent.location = Vector((x,y,z)) * .001
    parent.rotation_euler.z = angle
    parent.empty_display_size = .02


def finish(obj, name, color, radius=0):
    obj.name = name
    obj.parent = parent
    if color not in materials:
        mat = bpy.data.materials.new(f'{color:06x}')
        mat.diffuse_color = [(((color >> bit) & 255)/255)**2.2 for bit in (16,8,0)] + [1]
        materials[color] = mat
    obj.data.materials.append(materials[color])
    if radius:
        bevel = obj.modifiers.new('Soft edge','BEVEL')
        bevel.width = radius*.001
        bevel.segments = 2
    return obj


def block(name, color, x,y,z, w,h,d, r=0, angle=0):
    bpy.ops.mesh.primitive_cube_add(size=.001,location=(x*.001,y*.001,z*.001))
    obj = bpy.context.object
    for v in obj.data.vertices:
        v.co = (v.co.x*w,v.co.y*h,v.co.z*d)
    obj.rotation_euler.z = angle
    return finish(obj,name,color,r)


def disk(color,x,y,z,r,h=1,n=20):
    bpy.ops.mesh.primitive_cylinder_add(vertices=n,radius=r*.001,depth=h*.001,
                                       location=(x*.001,y*.001,z*.001))
    return finish(bpy.context.object,'Beschlag',color)


def label(body,color,x,y,z,size):
    bpy.ops.object.text_add(location=(x*.001,y*.001,z*.001))
    obj = bpy.context.object
    obj.data.body = body
    obj.data.align_x = 'CENTER'
    obj.data.align_y = 'CENTER'
    obj.data.size = size*.001
    obj.data.resolution_u = 2
    finish(obj,body,color)


group('Gepolsterte Hülle',-37,0,-25,.065)
block('Keder',0x56372F,0,0,0,480,338,34,15)
block('Leder',0x935039,0,0,9,472,330,31,15)
block('Futter',0x713C30,0,-31,20,444,242,14,6)
block('Klappe',0xB66942,0,108,27,453,90,17,8)
for side in (-1,1):
    for i in range(15):
        block('Naht',0xE2A675,side*217,i*19-133,25,2,11,1)
    for i in range(21):
        block('Naht',0xE2A675,i*20-200,side*145,36 if side>0 else 25,12,2,1)
    disk(brass,side*192,103,36,13,4)
    disk(0x643D2B,side*192,103,39,7)
label('B E W E I S',cream,-34,125,36,25)

group('Tonband',-82,-20,31,-.091)
block('Gehäuse',ink,0,0,0,345,216,39,9)
block('Rand',0x40505B,0,0,18,334,205,8,4)
block('Etikett',cream,0,18,22,307,142,3,1)
block('Signalrot',red,0,66,24,307,43,2)
label('A',cream,-130,66,26,42)
label('NACHTSCHICHT',ink,6,66,26,24)
block('Bandfenster',0x344452,0,0,24,245,77,5,2)
block('Glas',0x86999D,0,0,27,86,36,2)
for i in range(-3,4):
    block('Skala',cream,i*10,-10,29,2,14 if i%2==0 else 8,1)
block('Kopf',ink,0,-81,23,215,47,9,4)
for s in (-1,1):
    x=s*79
    disk(0x11151E,x,0,27,35,3,32)
    disk(cream,x,0,29,26,3,24)
    disk(ink,x,0,31,18,2,24)
    for i in range(6):
        a=i*tau/6
        block('Zahn',cream,x+16*cos(a),16*sin(a),33,9,6,3,angle=a)
    for y in (-93,94):
        disk(0xAAB8BE,s*157,y,23,5,2,10)
        block('Schlitz',ink,s*157,y,25,7,1.5,1,angle=.7)
    for dx in (43,83):
        disk(0x63717C,s*dx,-83,28,9)
        disk(0x10121B,s*dx,-83,29,6)

for i,(x,y,a,col) in enumerate([(202,62,.13,0xF3BC51),(204,-64,-.17,0x99D4CD)]):
    group('Schichtmarke',x,y,15 if i==0 else 5,a)
    tag=block('Karton',col,0,0,0,172,102,5,2)
    ring=disk(brass,-62,0,3,14,2)
    punch=disk(ink,-62,0,0,8,20)
    for obj in [tag,ring]:
        hole=obj.modifiers.new('Loch','BOOLEAN')
        hole.object=punch
        hole.operation='DIFFERENCE'
    punch.hide_render=True
    punch.hide_set(True)
    block('Stempel',ink,17,29,3,118,22,1)
    label('NACHT',cream,17,29,4,20)
    label(f'0{i+1}',ink,14,-10,4,50)
    for j in range(14):
        block('Code',ink,j*8-36,-39,3,2+j%3,9,1)

bpy.ops.object.camera_add(location=(0,-.17,.82))
camera=bpy.context.object
camera.rotation_euler=(Vector((0,0,0))-camera.location).to_track_quat('-Z','Y').to_euler()
camera.data.type='ORTHO'
camera.data.ortho_scale=.76
scene.camera=camera
scene.render.resolution_x,scene.render.resolution_y=1360,1000
bpy.ops.object.light_add(type='AREA',location=(-.2,-.25,.78))
light=bpy.context.object
light.data.energy=15
light.data.size=.6
scene.world=bpy.data.worlds.new('Studio')
scene.world.color=(.21,.23,.26)
bpy.context.preferences.filepaths.save_version=0
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Beweis.blend'),compress=True)

graph=bpy.context.evaluated_depsgraph_get()
vertices={}
faces=[]
for obj in scene.objects:
    if obj.type not in ('MESH','FONT') or obj.hide_render:
        continue
    evaluated=obj.evaluated_get(graph)
    mesh=evaluated.to_mesh()
    rgb=int(obj.data.materials[0].name,16)
    for tri in mesh.loop_triangles:
        normal=obj.matrix_world.to_3x3() @ tri.normal
        gain=.69+.31*normal.z-.17*normal.x-.09*normal.y
        color=tuple(min(255,round(((rgb>>bit)&255)*gain)) for bit in (16,8,0))
        face=[]
        for index in tri.vertices:
            x,y,z=obj.matrix_world @ mesh.vertices[index].co
            key=tuple(round(t*10000) for t in (x,z,-y))+color
            face.append(vertices.setdefault(key,len(vertices)))
        if len(set(face))==3:
            faces.append(face)
    evaluated.to_mesh_clear()
with (root/'Beweis.bin').open('wb') as file:
    file.write(struct.pack('<4sHH',b'EVD1',len(vertices),len(faces)))
    for v in vertices:
        file.write(struct.pack('<3h3B',*v))
    for face in faces:
        file.write(struct.pack('<3H',*face))
print(len(vertices),len(faces))

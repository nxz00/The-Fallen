"""Blender gantry in metres. Emit the same triangulation for OpenGL and Unreal."""
from pathlib import Path
import bpy, struct, sys
from mathutils import Vector
root=Path(__file__).resolve().parent
sys.path.insert(0,str(root))
from standorte_glb import export
bpy.ops.wm.read_factory_settings(use_empty=True)
rust='C04B27'; dark='253549'; ivory='E9C990'; yellow='F7AD36'; glass='337D91'
materials={}
verts=[]; faces=[]; colors=[]
def beam(a,b,w,d,color):
    a,b=Vector(a),Vector(b)
    axis=(b-a).normalized()
    u=(Vector((0,0,1)) if abs(axis.z)<.99 else Vector((1,0,0))).cross(axis).normalized()*w/2
    v=axis.cross(u).normalized()*d/2
    base=len(verts)
    for end in (a,b):
        for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]:
            x,y,z=end+i*u+j*v
            verts.append((x,-z,y))
    for f in [(3,2,1,0),(4,5,6,7)]+[(i,(i+1)%4,(i+1)%4+4,i+4) for i in range(4)]:
        faces.append(tuple(base+k for k in f)); colors.append(color)
def box(x,y,z,w,h,d,c):
    beam((x,y-h/2,z),(x,y+h/2,z),w,d,c)
for side in [-1,1]:
    x=side*6.8
    for z in [-2.7,2.7]:
        box(x,.34,z,1.12,.68,1.7,dark)
        beam((x,.68,z),(side*5.7,9,z*.38),.46,.56,rust)
        for k in range(4):
            box(x-side*.05*k,.85+k*.2,z-z*.018*k,.58,.13,.61,yellow if k%2 else dark)
        beam((x,.65,z),(side*5.7,8.75,-z*.38),.14,.16,ivory)
    box(x,.74,0,.68,.21,7,rust)
    box(x,.09,0,.27,.12,15,dark)
    z=side*1.08
    for y in [8.6,9.8]:
        box(0,y,z,16.2,.26,.28,rust)
    for k in range(16):
        beam((k-8,8.66+1.1*(k%2),z),(k-7,9.76-1.1*(k%2),z),.13,.14,ivory)
    for k in range(17):
        box(k-8,10.32,z,.05,.97,.05,yellow)
    box(0,10.78,z,16.1,.07,.07,yellow)
    box(side*7.8,10.01,0,.25,.32,2.6,dark)
    box(side*7.8,10.43,0,.18,.46,.18,'FF5231')
for k in range(9):box(k*1.95-7.8,9.67,0,.16,.13,2.2,rust)
for x in [-6.4,-5.7]:box(x,4.6,3,.07,8.6,.07,ivory)
for k in range(24):box(-6.05,.55+k*.34,3,.74,.05,.08,dark)
box(-5.4,8.22,1.9,2.3,.24,2.1,dark)
box(-5.4,8.96,1.9,1.96,1.42,1.87,glass)
box(-5.4,9.79,1.9,2.29,.24,2.14,yellow)
for x in [-6.4,-5.4,-4.4]:box(x,9,2.84,.12,1.45,.09,dark)
for x in [-4,4]:
    box(x,8.36,1.1,.92,.3,.44,dark)
    box(x,8.31,1.34,.77,.17,.055,'FFE4AB')
mesh=bpy.data.meshes.new('Nordhafen')
mesh.from_pydata(verts,[],faces)
obj=bpy.data.objects.new('Portico 12',mesh)
bpy.context.scene.collection.objects.link(obj)
for col in dict.fromkeys(colors):
    mat=bpy.data.materials.new(col)
    mat.diffuse_color=tuple((v/255)**2.2 for v in bytes.fromhex(col))+(1,)
    mat.metallic=.48;mat.roughness=.38
    materials[col]=len(mesh.materials);mesh.materials.append(mat)
for poly,c in zip(mesh.polygons,colors):poly.material_index=materials[c]
mesh.update();mesh.calc_loop_triangles()
packed=bytearray()
for tri in mesh.loop_triangles:
    col=bytes.fromhex(colors[tri.polygon_index])
    light=.78+.18*tri.normal.z-.14*tri.normal.y
    points=[]
    for i in tri.vertices:
        x,y,z=mesh.vertices[i].co
        points.extend(round(t*500) for t in (x,z,-y))
    packed.extend(struct.pack('<3B9h',*(min(255,round(t*light)) for t in col),*points))
(root/'Portico.bin').write_bytes(struct.pack('<I',len(packed)//21)+packed)
export('Portico_12',packed,root)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Portico.blend'),compress=True)

"""Generate seamless material maps and an editable Blender sample board."""
import bpy, math, random
from mathutils import noise
from pathlib import Path
from array import array
root=Path(__file__).resolve().parent.parent/'Private'
bpy.ops.wm.read_factory_settings(use_empty=True)
import json
palette=json.loads((root/'palette.json').read_text())
rng=random.Random(292)
N=384
def field(x,y,f,g):
    # Smooth periodic continuation across both seams.
    u=x*x*(3-2*x); v=y*y*(3-2*y)
    def n(a,b):return noise.noise((a*f,b*g,2.1))
    return (1-v)*((1-u)*n(x,y)+u*n(x-1,y))+v*((1-u)*n(x,y-1)+u*n(x-1,y-1))
maps=[array('f') for i in range(3)]
for j in range(N):
    y=j/N
    for i in range(N):
        x=i/N
        a=field(x,y,5,6)
        b=field(x,y,29,30)
        c=field(x,y,4,91)
        grain=rng.random()-.5
        ring=(math.sin(2*math.pi*(36*y+1.6*a+.24*c))*.5+.5)**7
        oak=.81+.12*a+.22*c-.22*ring+.07*grain
        lime=.81+.14*a+.18*b+.17*grain-(.21 if grain<-.463 else 0)
        steel=.79+.08*a+.24*c+.08*grain-.26*max(0,b+.65*a)
        for out,value,tint in zip(maps,(oak,lime,steel),palette):
            out.extend([max(0,min(1,value*q)) for q in tint]+[1])
for k,name in enumerate(('Oak','Lime','Steel')):
    image=bpy.data.images.new(name,width=N,height=N,alpha=False)
    image.pixels.foreach_set(maps[k]); image.update()
    image.filepath_raw=str(root/(name+'.png')); image.file_format='PNG'; image.save()
    mat=bpy.data.materials.new(name); mat.use_nodes=True
    nodes=mat.node_tree.nodes
    surface=nodes.get('Principled BSDF')
    tex=nodes.new('ShaderNodeTexImage');tex.image=image;tex.location=(-520,350)
    mat.node_tree.links.new(tex.outputs['Color'],surface.inputs['Base Color'])
    surface.inputs['Roughness'].default_value=(.51,.91,.34)[k]
    surface.inputs['Metallic'].default_value=float(k==2)
    bpy.ops.mesh.primitive_cube_add(location=((k-1)*2.2,0,0))
    obj=bpy.context.object;obj.name=name;obj.scale.z=.09
    obj.data.materials.append(mat)
    bevel=obj.modifiers.new('Soft rim','BEVEL');bevel.width=.04;bevel.segments=4
    image.filepath='//'+name+'.png'
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Materials.blend'),relative_remap=False)

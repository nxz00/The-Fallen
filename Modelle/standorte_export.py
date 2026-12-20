"""Export Die Nachtschicht's two collections as packed, colored triangles."""
import bpy,struct
from pathlib import Path
root=Path(__file__).resolve().parent
deps=bpy.context.evaluated_depsgraph_get()
scene=bpy.data.scenes['Die Nachtschicht']
out=bytearray(b'TF04')
for idx,group in enumerate(scene.collection.children):
    faces=[]
    for o in group.objects:
        obj=o.evaluated_get(deps)
        if o.type not in ('MESH','FONT'):continue
        model=obj.to_mesh()
        model.calc_loop_triangles()
        for f in model.loop_triangles:
            c=model.materials[f.material_index].diffuse_color
            k=.75+.23*abs(f.normal.y)+.21*max(0,f.normal.z)
            rgb=[min(255,round(255*k*max(0,ch)**(1/2.2))) for ch in c[:3]]
            coords=[]
            for vi in f.vertices:
                x,y,z=obj.matrix_world@model.vertices[vi].co
                coords.extend(round(v*500) for v in (x-23*idx,z,-y))
            faces.append(struct.pack('<3B9h',*rgb,*coords))
        obj.to_mesh_clear()
    assert 0<len(faces)<50000
    print(group.name,len(faces))
    out+=struct.pack('<I',len(faces))+b''.join(faces)
assert len(scene.collection.children)==2
(root/'Standorte.bin').write_bytes(out)

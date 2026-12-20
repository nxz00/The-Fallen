"""Generate the Bremen roastery and Berlin radio station from a fresh Blender session."""
from pathlib import Path
import bpy, math, struct
from mathutils import Vector
from math import sin,cos,pi
root=Path(__file__).resolve().parent
scene=bpy.data.scenes.new("Die Nachtschicht")
bpy.context.window.scene=scene
colors={}
def mesh(name,verts,faces,col):
    if col not in colors:
        m=bpy.data.materials.new(col)
        m.diffuse_color=tuple((b/255)**2.2 for b in bytes.fromhex(col))+(1,)
        colors[col]=m
    m=bpy.data.meshes.new(name)
    m.from_pydata([(x,-z,y) for x,y,z in verts],[],faces)
    m.materials.append(colors[col])
    ob=bpy.data.objects.new(name,m)
    group.objects.link(ob)
    ob.location.x=offset
def box(col,x,y,z,w,h,d):
    v=[(x+a*w/2,y+b*h/2,z+c*d/2) for b in (-1,1) for a,c in [(-1,-1),(1,-1),(1,1),(-1,1)]]
    mesh("Träger",v,[(0,1,2,3),(7,6,5,4)]+[(i,i+4,(i+1)%4+4,(i+1)%4) for i in range(4)],col)
def pipe(col,p,q,r,r2=None,n=10):
    p,q=Vector(p),Vector(q)
    axis=(q-p).normalized()
    u=axis.orthogonal().normalized()
    v=axis.cross(u)
    rings=[a+(u*cos(i*2*pi/n)+v*sin(i*2*pi/n))*b for a,b in [(p,r),(q,r2 or r)] for i in range(n)]
    mesh('Rohr',rings,[tuple(reversed(range(n))),tuple(range(n,n*2))]+[(i,(i+1)%n,(i+1)%n+n,i+n) for i in range(n)],col)
steel,ink,cream,red,glass='475561','17242D','FFE4A0','B6442A','233D48'
for idx,name in enumerate(["Bremen · Rösterei 17","Berlin · Funkhaus 09"]):
    group=bpy.data.collections.new(name)
    scene.collection.children.link(group)
    offset=idx*23
    box(steel,0,.12,0,17,.24,17)
    box('A25A40' if not idx else '7E9396',0,4,0,16,7.8,15.8)
    for y in [3.65,7.84]:
        box(ink,0,y,0,16.35,.27,16.12)
        box('D1B592',0,y+.19,0,16.4,.11,16.2)
    for k in range(4):
        for i in range(-3,4):
            def front(col,u,y,d,w,h,depth):
                sx,sz=[(u,d),(-d,u),(-u,-d),(d,-u)][k]
                box(col,sx,y,sz,w if k%2==0 else depth,h,depth if k%2==0 else w)
            x=i*2.15
            front('CBA47F' if not idx else steel,x-1,4,8.05,.17,7.5,.22)
            for y in [1.95,5.78]:
                if y<3 and k==0 and abs(i)<=1: continue
                front(ink,x,y,8,1.76,2.4,.13)
                front(glass if (i+k)%3 else 'DF9756',x,y,8.09,1.56,2.13,.07)
                front(steel,x,y,8.14,.074,2.2,.06)
                front(steel,x,y+.31,8.14,1.56,.075,.05)
                front('C3BBB0',x,y-1.21,8.14,1.91,.13,.26)
    box(ink,0,1.93,8,6,3.54,.21)
    for j in range(11):box(steel,0,.51+j*.242,8.15,5.8,.196,.12)
    box(red if not idx else '147073',0,3.71,8.39,7.34,1.08,.24)
    for x in [-3.15,3.15]:box(cream,x,2.21,8.23,.09,1.61,.14)
    data=bpy.data.curves.new("Schrift","FONT")
    data.body='ROESTEREI  17' if not idx else 'FUNKHAUS  09'
    data.align_x=data.align_y='CENTER'
    data.size=.83
    data.materials.append(colors[cream])
    ob=bpy.data.objects.new(data.body,data)
    group.objects.link(ob)
    ob.location=(offset,-8.55,3.72)
    ob.rotation_euler.x=pi/2
    if not idx:
        for x in [-5,0,5]:
            pipe('A66B47',(x,8,1),(x,12.25,1),1.85,n=20)
            pipe('CBD0BC',(x,12.25,1),(x,13.3,1),1.87,.22,20)
            for y in [8.44,10,11.94]:pipe(steel,(x,y,1),(x,y+.12,1),1.92,n=20)
        pipe(red,(-5,8,-5),(-5,21,-5),.94,.58,20)
        for y in [18,19.5,20.8]:pipe(cream,(-5,y,-5),(-5,y+.28,-5),.68)
    else:
        for j in range(8):
            w=2.28-j*.23
            h=8+3*j
            col=cream if j%2 else red
            for a,b in [(-1,-1),(-1,1),(1,1),(1,-1)]:
                p=(a*w,h,b*w)
                pipe(col,p,(a*(w-.23),h+3,b*(w-.23)),.1,n=6)
                pipe(col,p,(-b*(w-.23),h+3,a*(w-.23)),.063,n=6)
                pipe(col,p,(-b*w,h,a*w),.087,n=6)
        pipe(red,(0,32,0),(0,36,0),.24,.05)
        for x in [-5,5]:
            pipe(steel,(x,8,3),(x,10,3),.2)
            pipe('B2B7AC',(x,10,3),(x,10.64,4.2),.37,1.78,24)
            pipe(ink,(x,10.64,4.2),(x,11.1,5.1),.072)
bpy.context.view_layer.update()
for area in bpy.context.screen.areas:
    if area.type=='VIEW_3D':
        area.spaces.active.shading.color_type='MATERIAL'
        area.spaces.active.region_3d.view_distance=62
        area.spaces.active.region_3d.view_location=(11,0,10)
bpy.ops.wm.save_as_mainfile(filepath=str(root/'Standorte.blend'),compress=True)
exec((root/'standorte_export.py').read_text())

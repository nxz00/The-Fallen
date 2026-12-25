"""Convert the existing Blender TF04 export into two standalone glTF 2.0 models."""
from pathlib import Path
import json
import struct
from math import hypot

root = Path(__file__).resolve().parent
triangle = struct.Struct('<3B9h')


def export(name, data, dest):
    positions, normals, colors = bytearray(), bytearray(), bytearray()
    for r, g, b, *xyz in triangle.iter_unpack(data):
        a, c, d = (xyz[i:i+3] for i in (0, 3, 6))
        x, y, z = (m-n for m, n in zip(c, a))
        u, v, w = (m-n for m, n in zip(d, a))
        normal = (y*w-z*v, z*u-x*w, x*v-y*u)
        length = hypot(*normal)
        if not length:
            continue
        positions.extend(struct.pack('<9f', *(q / 500 for q in xyz)))
        normals.extend(struct.pack('<3f', *(q / length for q in normal)) * 3)
        # Blender export stores display RGB. glTF vertex colors are linear.
        colors.extend(struct.pack('<3f', *((q/255)**2.2 for q in (r,g,b))) * 3)
    count = len(positions) // 12
    if not count:
        raise ValueError('No valid triangles')
    axes = list(zip(*struct.iter_unpack('<3f', positions)))
    block = positions + normals + colors
    attrs = ['POSITION', 'NORMAL', 'COLOR_0']
    accessors = [dict(bufferView=i, componentType=5126, count=count, type='VEC3') for i in range(3)]
    accessors[0].update(min=list(map(min, axes)), max=list(map(max, axes)))
    doc = dict(asset=dict(version='2.0', generator='The Fallen TF04'), scene=0,
               scenes=[dict(nodes=[0])], nodes=[dict(name=name, mesh=0)],
               meshes=[dict(name=name, primitives=[dict(attributes=dict(zip(attrs,range(3))), material=0)])],
               materials=[dict(doubleSided=True, pbrMetallicRoughness=dict(metallicFactor=0,roughnessFactor=.85))],
               buffers=[dict(byteLength=len(block))], accessors=accessors,
               bufferViews=[dict(buffer=0, byteOffset=i*len(positions), byteLength=len(positions),
                                 target=34962) for i in range(3)])
    raw = json.dumps(doc, separators=(',', ':')).encode()
    raw += b' ' * (-len(raw) % 4)
    header = struct.pack('<4sIII4s', b'glTF', 2, 28+len(raw)+len(block), len(raw), b'JSON')
    (dest / (name+'.glb')).write_bytes(header + raw + struct.pack('<I4s',len(block),b'BIN\0') + block)
    print(name, count//3, 'triangles')


if __name__ == '__main__':
    dest = root.parent / '.build' / 'Unreal'
    dest.mkdir(parents=True, exist_ok=True)
    with (root/'Standorte.bin').open('rb') as source:
        if source.read(4) != b'TF04':
            raise ValueError('Expected TF04')
        for name in ('Bremen_Roesterei_17', 'Berlin_Funkhaus_09'):
            n, = struct.unpack('<I', source.read(4))
            data = source.read(n*triangle.size)
            if len(data) != n*triangle.size:
                raise ValueError('Truncated model')
            export(name, data, dest)
        if source.read(1):
            raise ValueError('Unexpected trailing data')

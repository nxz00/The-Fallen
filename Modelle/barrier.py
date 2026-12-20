"""Bake Poly Haven's CC0 concrete_road_barrier 1K glTF from .build."""
import json
from pathlib import Path
import struct
import subprocess

root = Path(__file__).resolve().parents[1]
src = root / ".build"
asset = json.loads((src / "concrete_road_barrier_1k.gltf").read_text())
data = (src / asset["buffers"][0]["uri"]).read_bytes()
pixels = subprocess.check_output(["magick", src / "concrete_road_barrier_diff_1k.jpg",
                                  "-depth", "8", "rgb:-"])
assert len(pixels) == 1024 * 1024 * 3


def read(index, fmt):
    accessor = asset["accessors"][index]
    view = asset["bufferViews"][accessor["bufferView"]]
    start = view["byteOffset"]
    return struct.iter_unpack("<" + fmt, data[start:start + view["byteLength"]])


# Cluster the scan in 45 mm cells and average diffuse samples and baked light.
cells = {}
groups = []
mapping = []
for pos, normal, uv in zip(read(0, "3f"), read(1, "3f"), read(2, "2f")):
    key = tuple(round(v / .045) for v in pos)
    if key not in cells:
        cells[key] = len(groups)
        groups.append([0] * 7)
    mapping.append(cells[key])
    group = groups[cells[key]]
    u, v = (int((coord % 1) * 1024) for coord in uv)
    offset = 3 * (1024 * v + u)
    light = .81 + .29 * normal[1] + .12 * normal[0] - .07 * normal[2]
    for i in range(3):
        group[i] += pos[i]
        group[i + 3] += light * pixels[offset + i]
    group[6] += 1

faces = {}
indices = (mapping[i] for i, in read(3, "H"))
for face in zip(indices, indices, indices):
    if len(set(face)) == 3:
        faces.setdefault(tuple(sorted(face)), face)

used = sorted({i for face in faces.values() for i in face})
remap = {i: j for j, i in enumerate(used)}
vertices = [[v / groups[i][6] for v in groups[i][:6]] for i in used]
x, y, z, *_ = zip(*vertices)
origin = [(max(x) + min(x)) / 2, min(y), (max(z) + min(z)) / 2]
scale = 2400 / (max(x) - min(x))
with (root / "Modelle/CC0/Barrier.bin").open("wb") as out:
    out.write(struct.pack("<4sHH", b"BAR1", len(used), len(faces)))
    for vertex in vertices:
        xyz = [round((v - o) * scale) for v, o in zip(vertex, origin)]
        rgb = [min(255, round(v)) for v in vertex[3:]]
        out.write(struct.pack("<3h3B", *xyz, *rgb))
    for face in faces.values():
        out.write(struct.pack("<3H", *(remap[i] for i in face)))
print(len(used), "vertices,", len(faces), "triangles")

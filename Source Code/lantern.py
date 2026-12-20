"""Pack the CC0 glTF lantern (Microsoft / Frank Galligan) for OpenGL."""
from pathlib import Path
import base64, json, struct
model=json.loads(Path("Modelle/CC0/Hafenlaterne.gltf").read_text())
raw=base64.b64decode(model["buffers"][0]["uri"].split(",")[1])
def read(i,fmt):
    view=model["bufferViews"][i]
    off=view.get("byteOffset",0)
    return list(struct.iter_unpack("<"+fmt,raw[off:off+view["byteLength"]]))
points=read(0,"fff")
faces=read(1,"HHH")
assert max(max(f) for f in faces)<len(points)
with open(".build/lantern.inc","w") as out:
    print("static constexpr float lampPoints[][3]={",file=out)
    for v in points:print("{%.6f,%.6f,%.6f},"%v,file=out)
    print("}; static constexpr unsigned short lampFaces[][3]={",file=out)
    for f in faces:print("{%d,%d,%d},"%f,file=out)
    print("};",file=out)

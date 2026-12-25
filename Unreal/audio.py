"""Build PCM event clips. The runtime and capture use identical samples."""
from pathlib import Path
import math, wave, random, array, sys
root=Path(__file__).resolve().parents[1]
out=Path(sys.argv[1])/'Content/Geometry'
out.mkdir(parents=True,exist_ok=True)
with wave.open(str(root/'Audio/Dialogue.wav')) as w:
    assert w.getframerate()==22050 and w.getnchannels()==1 and w.getsampwidth()==2
    for cue in (root/'Audio/Dialogue.txt').read_text().splitlines():
        key,start,count=map(int,cue.split())
        w.setpos(start)
        (out/f'{key}.pcm').write_bytes(w.readframes(count))
rng=random.Random(44)
for key,duration in [(30,.17),(31,.68),(32,1.3),(33,.41),(34,.29)]:
    pcm=array.array('h')
    low=0
    for i in range(round(22050*duration)):
        t=i/22050
        n=rng.uniform(-1,1)
        low+=.09*(n-low)
        if key==30:v=(.3*n+.4*math.sin(5400*t))*math.exp(-38*t)
        if key==31:v=(low*2+.45*math.sin(470*t)+.18*math.sin(1701*t))*math.exp(-8*t)
        if key==32:v=(low+math.sin(366*t)*.12+math.sin(1380*t)*.035)*math.sin(t*math.pi/duration)
        if key==33:v=(low*2+.28*math.sin(316*t))*math.exp(-10*t)
        if key==34:v=(n*.65+low+math.sin(620*t)*.3)*math.exp(-16*t)
        pcm.append(int(14500*v))
    (out/f'{key}.pcm').write_bytes(pcm.tobytes())

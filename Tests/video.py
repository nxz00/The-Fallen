"""Mux the bridge's real OpenGL frames and timed dialogue/effect cues for review."""
from pathlib import Path
import math, struct, wave, subprocess, sys
from array import array
w,h=(864,486) if '--lite' in sys.argv else (1280,720)
raw=Path('.build/game.rgb')
frames,rem=divmod(raw.stat().st_size,w*h*3)
assert frames and not rem
rate=22050
with wave.open('Audio/Dialogue.wav') as f:
    assert f.getframerate()==rate and f.getnchannels()==1
    speech=array('h',f.readframes(f.getnframes()))
clips={k:(start,n) for k,start,n in (map(int,l.split()) for l in Path('Audio/Dialogue.txt').read_text().splitlines())}
track=array('h',[0])*(frames*rate//24)
def shot(k):
    # Reconstruct the game's procedural report at the dialogue sample rate.
    seed=123+k
    bass=0
    freq=[0,96,68,138,84,118][k]
    for i in range(int(rate*.3)):
        t=i/rate
        seed=(seed*1664525+1013904223)&0xffffffff
        noise=(seed>>16)/32768-1
        bass+=.14*(noise-bass)
        yield int(9200*(noise*math.exp(-t*58)+(bass+.45*math.sin(t*freq*6.28+4*math.sin(t*30)))*math.exp(-t*freq*.19)))
for l in Path('.build/cues.txt').read_text().splitlines():
    frame,key=map(int,l.split())
    pos=frame*rate//24
    if key in clips:
        start,n=clips[key]
        samples=speech[start:start+n]
    else:samples=shot(key-30)
    for i,sample in enumerate(samples,pos):
        if i>=len(track):break
        track[i]=max(-32767,min(32767,track[i]+sample))
with wave.open('.build/game.wav','wb') as f:
    f.setparams((1,2,rate,0,'NONE','NONE'))
    f.writeframes(track.tobytes())
subprocess.run(['ffmpeg','-v','error','-y','-filter_threads','1','-f','rawvideo','-pixel_format','rgb24','-video_size',f'{w}x{h}','-framerate','24','-i',str(raw),'-i','.build/game.wav','-vf','vflip','-pix_fmt','yuv420p','-c:v','libx264','-threads','2','-preset','veryfast','-crf','24','-ar','48000','-c:a','aac','-aac_coder','fast','-b:a','96k','-movflags','+faststart','Videos/Gameplay-0.10.mp4' if '--tour' in sys.argv else 'Videos/Gameplay-06.mp4'],check=True)

"""Verify the UE simulation log, then mux native viewport frames and logged audio cues."""
from pathlib import Path
import array, re, subprocess, sys, wave, os
root=Path(__file__).resolve().parents[1]
game=Path(os.environ.get('FALLEN_PROJECT',root.parent/'FallenUE'))
log=Path(sys.argv[1]).read_text(errors='replace')
assert 'FALLEN CHECKS 1' in log
assert 'Fallen runtime assets=1 material=1' in log
assert 'Fatal error:' not in log and 'Assertion failed:' not in log
for expected in ['PLAY 120 mode 15 phase 1','PLAY 264 mode 15 phase 2','PLAY 291 mode 15 phase 3',
                 'PLAY 315 mode 15 phase 4','PLAY 409 mode 1 phase 0 x 16.3 speed 12.2',
                 'VERIFY 730 room 0 clues 1','destination 17 shots 0','destination 0 shots 2']:
    assert expected in log,expected
for frame,fallen in [(503,1),(552,0)]:
    assert re.search(f'PLAY {frame} .*fallen {fallen}',log)
frames=game/'Saved/FinalTour'
for n in range(883):
    assert (frames/f'F{n:04d}.png').stat().st_size>10000,n
print('UE gameplay states and 883 frames OK',flush=True)
track=array.array('h',[0])*(883*22050//24)
for frame,key in re.findall(r'SOUND (\d+) (\d+)',log):
    samples=array.array('h',(game/'Content/Geometry'/f'{key}.pcm').read_bytes())
    for i,v in enumerate(samples,int(frame)*22050//24):
        if i>=len(track):break
        track[i]=min(32767,max(-32768,track[i]+v))
assert max(track)>5000
audio=root/'.build/ue.wav'
with wave.open(str(audio),'wb') as w:
    w.setparams((1,2,22050,0,'NONE','NONE'))
    w.writeframes(track.tobytes())
subprocess.run(['ffmpeg','-v','error','-y','-framerate','24','-i',str(frames/'F%04d.png'),'-i',str(audio),
    '-frames:v','883','-pix_fmt','yuv420p','-c:v','libx264','-threads','3','-preset','veryfast','-crf','18',
    '-ar','48000','-c:a','aac','-aac_coder','fast','-b:a','112k','-movflags','+faststart',
    str(root/'Videos/The-Fallen-UE59.mp4')],check=True)

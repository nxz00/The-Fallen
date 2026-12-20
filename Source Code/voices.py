"""Generate English voice cues offline with Piper 1.9.2. Run from the project root."""
from pathlib import Path
import numpy as np
from piper_tts import PiperVoice, SynthesisConfig
import wave, gc
# Speech, pauses and radio filters are baked once so no inference runs in-game.
script={
0:[("kristin","Last job of the night. Drop the box at the quay. Go home.")],
1:[("kristin","Wait. That rattle... Dock shift tags. Mom kept hers in a coffee tin.")],
2:[("joe","Who's driving my crew's car?")],
3:[("joe","My brother's on the list? He's been missing eleven months.")],
4:[("norman","My cartel pays the missing. I signed the first check myself.")],
5:[("norman","They're paying the dead. Again.")],
6:[("kristin","The numbers match. We have proof."),("joe","Print those names, and my brother disappears for good.")],
7:[("kristin","By morning the whole city knew their names. Then my phone lit up."),("joe","We know who you are.")],
8:[("joe","I sold the only copy. By nightfall the account was gone.")],
10:[("kathleen","I filed every tag myself. There were two of this one."),("kristin","Two men with one number? Show me the crate.")],
11:[("joe","Two child seats, paid in cash. My brother doesn't even have a license. Who drove his car?")],
12:[("kristin","A strip of film. Look at the date. Three weeks after Anton supposedly died.")],
13:[("joe","That's Anton's ring. On the back, in a kid's handwriting... For Uncle Niko. At Nordtor.")],
14:[("joe","If you hear this, shut down the small transmitter in Berlin."),("norman","I know that frequency. We used to talk prices on it.")],
15:[("norman","I cut the power. Two seconds later, same address. This is just an echo.")],
16:[("kathleen","Franklin. Leave the cable in. Come alone to the western crossroads.")],
17:[("kathleen","The wages were bait. A withdrawal gives away your address."),("norman","I sent the first payment. I thought I was helping you.")],
18:[("norman","The address is a trap. One line left. Do we warn her, or answer Anton?")],
19:[("kristin","They got out in time. Three empty chairs. And a fourth tag, with Franklin's name on it.")],
20:[("joe","He said my accountant's name. Then the line went dead.")],
21:[("kristin","Mom?"),("kathleen","Mara. If you found this, don't come looking for me. Check the lining of the bag.")],
22:[("kristin","It's her clock number. She was on that shift.")]}
cache=Path('.build/lines');cache.mkdir(parents=True,exist_ok=True)
import hashlib
def out(name,line):
    return cache/(name+'-'+hashlib.sha256(line.encode()).hexdigest()[:10]+'.raw')
for name in ['kristin','kathleen','joe','norman']:
    model=PiperVoice.load('.tools/voices/'+name+'.onnx')
    for key,rows in script.items():
        for who,line in rows:
            if who!=name or out(who,line).exists():continue
            synth=SynthesisConfig(length_scale={'joe':1.04,'kristin':1.0,'norman':1.06,'kathleen':1.01}[name],noise_scale=.52,noise_w_scale=.36,sentence_silence=.14)
            buf=b''.join(chunk.audio_int16_bytes for chunk in model.synthesize(line,syn_config=synth))
            assert len(buf)>11025
            out(who,line).write_bytes(buf)
            print(name,key,len(buf),flush=True)
    del model
    gc.collect()
with wave.open('Audio/Dialogue.wav','wb') as w,open('Audio/Dialogue.txt','w') as cues:
    w.setparams((1,2,22050,0,'NONE','NONE'))
    for key,rows in script.items():
        start=w.tell()
        for i,(name,line) in enumerate(rows):
            x=np.frombuffer(out(name,line).read_bytes(),dtype='<i2').astype(float)
            above=np.flatnonzero(abs(x)>320)
            x=x[max(0,above[0]-900):above[-1]+2200]
            x*=min(1.45,3900/np.sqrt(np.mean(x*x)))
            if (key in (14,16) and i==0) or (key in (7,21) and i==1):
                x=np.convolve(x,np.ones(5)/5,'same')-np.convolve(x,np.ones(64)/64,'same')
                x=15500*np.tanh(x/12500)
            x[:150]*=np.linspace(0,1,150);x[-150:]*=np.linspace(1,0,150)
            if i:w.writeframes(bytes(12500))
            w.writeframes(np.clip(x,-29500,29500).astype('<i2').tobytes())
        print(key,start,w.tell()-start,file=cues)

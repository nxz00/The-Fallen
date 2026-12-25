"""Record native test inputs, one frame per tick. No desktop capture."""
from pathlib import Path
import subprocess as sp, json, os, shutil
os.environ.update(SDL_AUDIODRIVER="dummy",FALLEN_CAPTURE="1")
game=sp.Popen(['./Das Spiel selbst/TheFallen','--bridge','--plus'],stdin=sp.PIPE,stdout=sp.PIPE,text=True)
def step(n=1,keys='-',dx=0,dy=0,b=0,shot=None):
    print(n,keys,dx,dy,b,file=game.stdin,flush=True)
    for line in game.stdout:
        if not line.startswith('STATE '):continue
        state=json.loads(line[6:])
        if shot:
            shutil.copyfile('.build/browser.bmp','.build/'+shot+'.bmp')
            print(shot,state,flush=True)
        return state
    raise RuntimeError('No game frame')
def pan(dx,dy,frames):
    # Ease in and out. Mouse deltas accumulate in the native SDL input path.
    last_x=last_y=0
    for frame in range(1,frames+1):
        t=frame/frames
        t=t*t*(3-2*t)
        x,y=round(t*dx),round(t*dy)
        step(1,dx=x-last_x,dy=y-last_y)
        last_x,last_y=x,y
def tap(key):
    state=step(2,key)
    step(2)
    return state
try:
    step(26,'n')
    for key in 'aaaaww':tap(key)
    assert tap('space')['locks']==1
    for key in 'aaaasss':tap(key)
    assert tap('space')['shift']==1
    step(48,'d')
    assert step(99,shot='Cargo')['aligned']
    tap('space')
    step(56)
    assert tap('1')['shift']==4
    step(29)
    tap('return')
    for key in 'ddss':tap(key)
    tap('space')
    for key in 'dddddwww':tap(key)
    assert tap('space')['shift']==1
    step(48,'a')
    assert step(99)['aligned']
    tap('space')
    scan=step(35)
    for i in range(110):
        if scan['shift']!=7:break
        scan=step(4) if abs(scan['beam']-scan['runner'])<1.9 else step(3,'d')
    assert scan['shift']==3
    step(23)
    assert tap('2')['shift']==5
    step(28)
    tap('escape')
    step(7,'return')
    step(38,'a')
    assert step(9,'i',shot='Wohnung')['room']==0
    step(62,'w')
    assert step(93,'x',shot='Radio')['clues']==1
    pan(-136,92,24)
    pan(238,-62,32)
    step(3,'i')
    step(76,'d')
    assert step(12,'i',shot='Werkstatt')['room']==1
    pan(-202,28,22)
    step(9)
    pan(202,-28,22)
    step(62,'w')
    assert step(166,'x',shot='Relay')['clues']==3
    step(6,'i')
    step(3,'escape');step(3,'h')
    step(3,'f')
    approach=step(26,'w')
    step(36,'w,d')
    exit_turn=step(23,'w',shot='Corner')
    assert exit_turn['x']>14 and abs(exit_turn['z'])<3 and exit_turn['speed']>approach['speed']
    step(4,'escape');step(3,'h')
    step(6,'f')
    assert step(17,'k',shot='Fjord')['vehicle']==1
    step(7)
    assert step(23,'k',shot='Violet')['vehicle']==2
    start=step(39,'w')
    bend=step(12,'w,d')
    step(9,'w,a')
    stopped=step(22,'s',shot='Brake')
    assert stopped['driving'] and abs(bend['z']-start['z'])>1
    step(4,'escape');step(3,'h')
    step(6,'return')
    step(27,'w,lshift')
    assert step(23,'g',shot='Dive')['fallen']
    step(30)
    assert not step(23,'z')['fallen']
    step(2,'escape');step(3,'h');step(5,'p')
    step(16,b=4,shot='Optik')
    step(7,b=5);step(8)
    assert step(15,'7',shot='Eiche')['weapon']==4
    step(8,b=1);step(11)
    assert step(14,'8',shot='Falke')['weapon']==5
    step(14,b=1);step(15)
finally:
    game.stdin.close()
    game.wait()

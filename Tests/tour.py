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
try:
    step(7,'return')
    step(38,'a')
    assert step(9,'i',shot='Wohnung')['room']==0
    step(62,'w')
    assert step(93,'x',shot='Radio')['clues']==1
    step(12,'-',-110,100)
    step(18,'-',195,-64)
    step(3,'i')
    step(76,'d')
    assert step(12,'i',shot='Werkstatt')['room']==1
    step(62,'w')
    assert step(166,'x',shot='Relay')['clues']==3
    step(6,'i')
    step(3,'escape');step(3,'h')
    step(6,'f')
    assert step(17,'k',shot='Fjord')['vehicle']==1
    step(7)
    assert step(23,'k',shot='Violet')['vehicle']==2
    step(39,'w')
    step(4,'escape');step(3,'h')
    step(6,'return')
    step(27,'w,lshift')
    assert step(23,'g',shot='Dive')['fallen']
    step(18)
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

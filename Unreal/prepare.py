"""Build the portable simulation and mesh generators for Unreal without SDL or GL."""
from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]
def read(n):
    s=(root/'Source Code'/(n+'.hpp')).read_text()
    return re.sub(r'^#(?:include|pragma).*$', '', s, flags=re.M)
def before(n,t):
    return read(n).split(t)[0]
sites=read('sites').replace('Modelle/','').replace('mesh[3]','mesh[4]').replace('i<3;i++','i<4;i++').replace('if(i==2)', 'if(i==3){in.close();in.open("Berth.bin",std::ios::binary);}\n            if(i==2)')
sites=re.sub(r'"(\w+.bin)"',r'geometryPath("\1")',sites).replace('inline Assets assets;', 'inline Assets& data(){static Assets loaded;return loaded;}').replace('assets.mesh','data().mesh')
dock=before('shift_view','inline void dockHud')
dock=dock[:dock.index('    static GLuint')]+dock[dock.index('    glBegin'):]
dock=dock.replace('glEndList();','').replace('sites::site(2,0,0);','sites::site(2,0,0); for(int k=-3;k<=3;k++)sites::site(3,k*4,-7);')
props=before('props','inline void lamp')+'}'
world=before('world','inline void draw(float')+'}'
mission="""struct Goal { float x,z;int hero; };
inline Goal goal(int s){
    constexpr Goal route[]={{0,-24,0},{0,-93,0},{32,48,1},{32,-96,1},{-32,-32,2},{-32,-96,2},{0,-96,2}};
    return route[std::clamp(s,0,6)];
}
inline int advance(int s,float x,float z,bool seat){
    Goal a=goal(s);
    return s+(s<6&&(s==2?seat:((s!=3||seat)&&hypotf(x-a.x,z-a.z)<=3)));
}
"""
src='\n'.join([sites,read('city').replace('sites::assets.good','sites::data().good'),read('models'),world,props,mission,read('game'),read('case'),read('ragdoll'),read('range'),read('shift'),dock,before('rooms','inline void draw(int kind)')+'}',read('armory')])
src=re.sub(r'gl([A-Z]\w*)\(',r'mesh\1(',src)
(root/'Unreal/Source/FallenUE/Simulation.inl').write_text(src)

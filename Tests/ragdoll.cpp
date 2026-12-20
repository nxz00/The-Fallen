#include <cassert>
#include <cstdio>
#include "../Source Code/models.hpp"
#include "../Source Code/world.hpp"
#include "../Source Code/props.hpp"
extern "C" size_t advance(size_t,float,float,bool);
#include "../Source Code/game.hpp"
#include "../Source Code/ragdoll.hpp"

BodyFX exercise(int hz){
    Game g; g.mode=1;
    BodyFX fx;
    g.walkZ=-3;g.amount=1;g.phase=.7f;
    fx.tick(g,1.f/hz);
    assert(fx.sway!=0&&fx.bounce!=0);
    g.height=.7f;g.vertical=1;
    fx.trigger(g);
    assert(fx.fallen&&g.walkZ==0);
    for(int i=0;i<3*hz;i++){
        fx.tick(g,1.f/hz);
        for(auto p:fx.pos)assert(p.y>=.04f&&!g.obstacle(p.x,p.z));
    }
    assert(fx.pos[12].y<.4f);
    for(int i:{0,6})assert(fabsf((fx.pos[i]-fx.pos[i+1]).length()-.423f)<.01f);
    BodyFX result=fx;
    fx.trigger(g);
    assert(!fx.fallen&&g.footSpace(g.p.x,g.p.z));
    g.jump();assert(g.vertical>0);
    return result;
}
int main(){
    auto a=exercise(30),b=exercise(120);
    for(int i=0;i<13;i++)assert((a.pos[i]-b.pos[i]).length()<.001f);
    for(bool sprint:{false,true}){
        Game g;g.mode=1;g.roam=true;g.p={0,16};g.vehicle={32,32};
        BodyFX fx;
        for(int i=0;i<240&&!fx.fallen;i++){
            g.tick(1.f/120,0,1,sprint);fx.tick(g,1.f/120);
        }
        assert(fx.fallen==sprint);
    }
    puts("Ragdoll OK");
}

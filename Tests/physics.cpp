// Run from the project root after ./build.sh:
// g++ -std=c++17 -O2 Tests/physics.cpp .build/story.a -o .build/physics && .build/physics
#include <cassert>
#include <cstdio>
#include "../Source Code/models.hpp"
#include "../Source Code/world.hpp"
#include "../Source Code/props.hpp"
extern "C" size_t advance(size_t,float,float,bool);
#include "../Source Code/game.hpp"

int main(){
    Game g;g.mode=1;
    for(int i=0;i<12000&&g.mode==1;i++){
        if(g.stage==2&&g.near())g.enter();
        g.tick(1.f/120,1,0,true);
    }
    assert(g.mode==3);
    g=Game{};g.roam=true;g.travel();
    Game slow=g;
    for(int i=0;i<120;i++)g.tick(1.f/120,1,0,false);
    for(int i=0;i<30;i++)slow.tick(1.f/30,1,0,false);
    assert(g.speed>5&&g.speed<8&&g.wheel!=0&&g.pitch>0);
    assert(fabsf(slow.p.z-g.p.z)<.001f);
    g.enter();assert(g.driving);
    Game braking=g;
    for(int i=0;i<30;i++)braking.tick(1.f/60,-1,0,false);
    assert(braking.speed<2&&braking.pitch<0);
    braking.enter();assert(!braking.driving);
    for(int i=0;i<15;i++)g.tick(1.f/60,1,1,false);
    assert(g.p.x>0&&g.roll>0&&g.steering>0);
    g.handbrake=true;
    for(int i=0;i<120;i++)g.tick(1.f/60,1,0,false);
    assert(hypotf(g.speed,g.lateral)<.01f);
    g.travel();g.enter();assert(!g.driving);
    g.jump();g.tick(.3f,0,0,false);
    assert(g.height>.8f);
    float v=g.vertical;g.jump();assert(g.vertical==v);
    g.tick(1,0,0,false);assert(g.height==0);
    g.crouching=true;g.jump();g.tick(1,1,0,true);
    assert(g.height==0&&fabsf(g.walkZ)<2);
    g.travel();g.roam=false;g.stage=0;g.p.x=32;
    g.tick(10,1,0,false);
    assert(g.p.z>-97&&g.p.z<-96&&fabsf(g.speed)<1);
    g.roam=true;g.travel();
    for(int i=0;i<1200;i++)g.tick(1.f/60,1,0,false);
    assert(g.speed>30&&g.p.z<-400);
    g.handbrake=true;
    for(int i=0;i<60;i++)g.tick(1.f/60,0,1,false);
    assert(fabsf(g.lateral)>1&&g.yawRate>0);
    g.travel();g.tick(2,-1,0,false);
    assert(g.speed<0&&g.p.z>12);
    for(int i=0;i<germany::count;i++){
        g.selection=i;g.travel();
        assert(g.carSpace(g.p.x,g.p.z,g.p.yaw));
        g.tick(1,1,0,false);assert(g.p.z<256*germany::hubs[i].j+10);
    }
    puts("Physics checks passed.");
}

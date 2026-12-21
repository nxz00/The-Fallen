#include <cassert>
#include <cstdio>
#include "../Source Code/models.hpp"
#include "../Source Code/world.hpp"
#include "../Source Code/props.hpp"
extern "C" size_t advance(size_t,float,float,bool);
#include "../Source Code/game.hpp"

int main(){
    float velocity[3],lean[3];
    for(int variant=0;variant<3;variant++){
        Game g;
        g.roam=true;g.variant=variant;g.travel();
        g.tick(1,1,0,false);
        velocity[variant]=g.speed;
        g.speed=10;
        g.tick(.25f,0,.4f,false);
        lean[variant]=g.roll;
        assert(g.yawRate>0&&g.roll>0);
        g.travel();g.roam=false;g.p={32,-96.8f};g.speed=31;
        assert(g.carSpace(g.p.x,g.p.z,0));
        g.tick(1.f/120,0,0,false);
        assert(g.carSpace(g.p.x,g.p.z,0));
        assert(g.impact>29&&g.speed<0&&g.p.z<-96.8f);
    }
    assert(velocity[1]<velocity[0]&&velocity[0]<velocity[2]);
    assert(lean[1]>lean[0]&&lean[0]>lean[2]);
    puts("Fleet checks passed.");
}

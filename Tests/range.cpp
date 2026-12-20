// g++ -std=c++17 -O2 Tests/range.cpp -o .build/range-test && .build/range-test
#include "../Source Code/range.hpp"
#include <cassert>
#include <cstring>

int main(){
    Range r;
    auto shoot=[&](){return r.fire(0,1.55f,12,0,0,-2);};
    assert(r.automatic()&&r.capacity()==30&&!std::strcmp(r.name(),"Komet K4"));
    assert(!r.fire(0,0,0,0,0,0));
    assert(shoot()&&r.hits==1&&r.score==140&&r.traces[0].z==-20);
    assert(r.flash&&r.recoil&&r.hitTime&&!shoot());
    r.update(.12f);
    assert(!r.flash&&!r.traces[0].life&&r.targets[2].x>0);
    assert(shoot()&&r.hits==1&&r.shots==2);
    r.reload();
    assert(r.reloadTime&&!shoot());
    r.select(2);
    assert(!r.reloadTime&&!r.automatic()&&r.ammo[1]==28);
    r.update(2);
    assert(!r.targets[2].down&&!r.recoil&&!r.hitTime);
    assert(shoot());
    for(auto t:r.traces)assert(t.life>0);
    assert(r.traces[1].x!=r.traces[0].x&&!shoot());
    r.select(3);
    r.select(0);
    assert(r.weapon==3&&r.capacity()==15);
    r.start();
    assert(r.weapon==3&&r.timed&&!r.score&&!r.shots);
    for(int i=0;i<15;i++){
        assert(r.fire(0,1,0,0,1,0));
        r.update(.25f);
    }
    assert(!shoot()&&!r.ammo[3]);
    r.reload();
    r.update(.5f);
    assert(!shoot());
    r.update(.7f);
    assert(r.ammo[3]==15&&shoot());
    r.update(31);
    assert(r.finished&&!r.remaining&&!shoot());
    r.reset();
    r.update(60);
    assert(!r.finished&&!r.timed&&r.weapon==1&&r.ammo[1]==30);
    assert(r.fire(0,1.55f,12,0,0,-1,false)&&!r.hits&&!r.score);
    r.reset();
    r.targets[0]={0,1.55f,-8,.6f};
    r.targets[1]={0,1.55f,-13,.6f};
    assert(shoot()&&r.targets[0].down&&!r.targets[1].down);
}

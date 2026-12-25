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
    assert(fx.recovering&&fx.fallen);
    for(int i=0;i<hz/2;i++)fx.tick(g,1.f/hz);
    for(int i:{0,6})assert(fabsf((fx.pos[i]-fx.pos[i+1]).length()-.423f)<.03f);
    assert(fx.fallen&&fx.pos[12].y>.7f&&fx.pos[12].y<1.67f);
    for(int i=0;i<hz/2;i++)fx.tick(g,1.f/hz);
    assert(!fx.fallen&&g.footSpace(g.p.x,g.p.z));
    g.jump();assert(g.vertical>0);
    return result;
}
int main(){
    {
        BodyFX fx;
        for(int i=0;i<13;i++)fx.pos[i]=fx.old[i]={float(i),1,0};
        // A hand driven into the head separates without moving the heavy head as far.
        fx.pos[5]=fx.pos[12];
        BodyFX::Vec start=fx.pos[12];
        fx.selfContact();
        assert(fabsf((fx.pos[5]-fx.pos[12]).length()-fx.radius(5)-fx.radius(12))<.00001f);
        assert((fx.pos[5]-start).length()>(fx.pos[12]-start).length());
    }
    // A fast impact near the floor must rebound just like one from higher up.
    for(float clearance:{.003f,.04f}){
        Game g; g.mode=1;g.vehicle={32,32};g.height=clearance;
        BodyFX fx;fx.trigger(g);
        for(int i=0;i<13;i++)fx.old[i]=fx.pos[i]+BodyFX::Vec{0,8*BodyFX::h,0};
        fx.tick(g,BodyFX::h);
        // Friction must not erase the normal rebound of a vertical drop.
        for(int ankle:{2,8}){
            float speed=(fx.pos[ankle].y-fx.old[ankle].y)/BodyFX::h;
            assert(speed>1.3f&&speed<1.6f);
        }
    }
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
    for(float yaw:{0.f,.7f,1.57f}){
        Game g;
        float c=cosf(yaw),s=sinf(yaw);
        {
            using V=BodyFX::Vec;
            g.vehicle={0,0,yaw};
            V n{c,0,s},along{-s,0,c};
            V point=n*.91f;
            V previous=point+n*.05f-along*.03f;
            BodyFX::carContact(g,point,0,&previous);
            assert((point-n*(1.04f+BodyFX::radius(0))).length()<1e-5f);
            assert((point-previous-along*.03f).length()<1e-5f);
        }
        g.vehicle={g.p.x+2*c,g.p.z+2*s,yaw};
        g.walkX=6*c;g.walkZ=6*s;
        BodyFX fx;fx.trigger(g);
        for(int frame=0;frame<600;frame++){
            fx.tick(g,BodyFX::h);
            for(int i=0;i<13;i++){
                auto p=fx.pos[i];
                float dx=p.x-g.vehicle.x,dz=p.z-g.vehicle.z;
                assert(fabsf(c*dx+s*dz)>=1.039f+fx.radius(i)||
                       fabsf(c*dz-s*dx)>=2.119f+fx.radius(i));
                if(frame==599)assert((p-fx.old[i]).length()<.001f);
            }
        }
    }
    Game g;g.mode=1;g.vehicle={32,32};
    BodyFX fx;
    g.hitZ=-3.8f;fx.tick(g,BodyFX::h);
    assert(!fx.fallen&&g.walkZ>0);
    g.stop();g.jump();fx.dive(g);
    assert(fx.fallen);
    bool inverted=false;
    for(int frame=0;frame<480;frame++){
        fx.tick(g,BodyFX::h);
        inverted|=fx.pos[12].y<fx.pos[2].y;
        for(auto p:fx.pos)assert(p.y>=.04f&&!g.obstacle(p.x,p.z));
    }
    assert(inverted&&fx.pos[12].y<.5f);
    fx.dive(g);fx.tick(g,BodyFX::h);
    assert(fx.pos[0].y>fx.old[0].y);
    puts("Ragdoll OK");
}

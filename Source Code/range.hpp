#pragma once
#include <algorithm>
#include <array>
#include <cmath>

class Range {
    struct Spec {const char *name; int size; float interval,load,kick;};
    static constexpr Spec guns[]={
        {"",0,0,0,0},{"Komet K4",30,.105f,1.55f,.52f},
        {"Donner S8",8,.76f,2.25f,1.f},{"Elbe P9",15,.23f,1.1f,.68f},
        {"Eiche L7",7,.62f,1.9f,.88f},{"Falke M24",24,.075f,1.32f,.32f}
    };
    float elapsed=0;
public:
    struct Target {float x,y,z,radius,down=0;};
    struct Trace {float x=0,y=0,z=0,life=0;};
    std::array<Target,5> targets{{
        {-2.6f,1.35f,-8,.6f},{2.8f,1.6f,-13,.65f},
        {0,1.55f,-20,.72f},{-3.5f,1.9f,-29,.8f},{2,2.1f,-38,.9f}
    }};
    std::array<Trace,9> traces{};
    int weapon=1,score=0,hits=0,shots=0;
    int ammo[6]={0,guns[1].size,guns[2].size,guns[3].size,guns[4].size,guns[5].size};
    float recoil=0,reloadTime=0,cooldown=0,hitTime=0,remaining=30,flash=0;
    bool timed=false,finished=false;

    int capacity()const{return guns[weapon].size;}
    const char *name()const{return guns[weapon].name;}
    bool automatic()const{return weapon==1||weapon==5;}
    void reset(){*this=Range{};}
    void start(){
        int selected=weapon;
        reset();
        weapon=selected;
        timed=true;
    }
    void select(int id){
        if(id<1||id>5||id==weapon)return;
        weapon=id;
        recoil=flash=0;
        reloadTime=0;
    }
    void reload(){
        if(!finished&&reloadTime==0&&ammo[weapon]<capacity())reloadTime=guns[weapon].load;
    }
    void update(float dt){
        if(dt<=0)return;
        auto tick=[dt](float &v){v=std::max(0.f,v-dt);};
        tick(cooldown);tick(hitTime);tick(flash);
        recoil=std::max(0.f,recoil-4.f*dt);
        for(auto &t:traces)tick(t.life);
        if(reloadTime>0){
            tick(reloadTime);
            if(!reloadTime)ammo[weapon]=capacity();
        }
        if(finished)return;
        if(timed){
            dt=std::min(dt,remaining);
            remaining-=dt;
            finished=remaining==0;
        }
        elapsed+=dt;
        for(auto &t:targets)t.down=std::max(0.f,t.down-dt);
        targets[2].x=3.1f*std::sin(elapsed*1.35f);
        targets[4].x=2.f+2.f*std::sin(elapsed*.92f);
    }

    bool fire(float x,float y,float z,float dx,float dy,float dz,bool plates=true){
        float len=std::sqrt(dx*dx+dy*dy+dz*dz);
        if(finished||cooldown>0||reloadTime>0||!ammo[weapon]||len<1e-6f)return false;
        dx/=len;dy/=len;dz/=len;
        --ammo[weapon];++shots;
        cooldown=guns[weapon].interval;
        recoil=guns[weapon].kick;
        flash=.055f;
        traces={};
        // Build an orthonormal spread ring around the center ray.
        float h=std::hypot(dx,dz);
        float ux=h>0?-dz/h:1.f,uz=h>0?dx/h:0.f;
        bool connected=false;
        for(int i=0;i<(weapon==2?9:1);++i){
            float angle=i*.78539816f;
            float a=i?.049f*std::cos(angle):0,b=i?.049f*std::sin(angle):0;
            float vx=dx+a*ux+b*dy*uz,vy=dy-b*h,vz=dz+a*uz-b*dy*ux;
            float distance=80;
            Target *best=nullptr;
            // Flat circular plates are parallel to XY. Only the nearest plate scores.
            if(plates&&std::abs(vz)>1e-6f)for(auto &t:targets){
                float d=(t.z-z)/vz;
                if(t.down>0||d<=0||d>=distance)continue;
                if(std::hypot(x+d*vx-t.x,y+d*vy-t.y)<=t.radius){
                    best=&t;
                    distance=d;
                }
            }
            traces[i]={x+distance*vx,y+distance*vy,z+distance*vz,.09f};
            if(best){
                score+=100+10*int(-best->z/5);
                best->down=1.5f;
                connected=true;
            }
        }
        if(connected){++hits;hitTime=.18f;}
        return true;
    }
};

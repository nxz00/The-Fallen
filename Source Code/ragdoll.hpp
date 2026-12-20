#pragma once
#include "models.hpp"

// One per player. Toggle with trigger, skip locomotion while fallen.
// Draw the fallen pose in world space, or drawExtras after the cached base.
struct BodyFX {
    struct Vec {
        float x,y,z;
        Vec operator+(Vec v)const{return {x+v.x,y+v.y,z+v.z};}
        Vec operator-(Vec v)const{return {x-v.x,y-v.y,z-v.z};}
        Vec operator*(float k)const{return {x*k,y*k,z*k};}
        Vec cross(Vec v)const{return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
        float length()const{return sqrtf(x*x+y*y+z*z);}
        Vec unit()const{return *this*(1/std::max(.000001f,length()));}
    };
    // Two chains of hip, knee, ankle, shoulder, elbow, hand and a head.
    Vec pos[13]{},old[13]{},velocity{};
    bool fallen=false;
    float sway=0,bounce=0,spin=0,lift=0,clock=0;
    static constexpr float h=1.f/120;
    void trigger(Game &g){
        if(g.driving)return;
        if(fallen){*this=BodyFX{};g.stop();return;}
        fallen=true;
        float c=cosf(g.p.yaw),s=sinf(g.p.yaw);
        auto seed=[&](int i,float x,float y,float z){
            Vec v{g.walkX+s*y,g.vertical,g.walkZ-c*y};
            pos[i]={g.p.x+c*x-s*z,g.height+y+.04f,g.p.z+s*x+c*z};
            if(g.obstacle(pos[i].x,pos[i].z)){pos[i].x=g.p.x;pos[i].z=g.p.z;}
            old[i]=pos[i]-v*h;
        };
        for(int i:{0,6}){
            float sign=i?1:-1;
            seed(i,.094f*sign,.936f,0);
            seed(i+1,.105f*sign,.52f,-.076f);
            seed(i+2,.129f*sign,.101f,0);
            seed(i+3,.20f*sign,1.383f,0);
            seed(i+4,.295f*sign,1.105f,.034f);
            seed(i+5,.37f*sign,.765f,-.14f);
        }
        seed(12,0,1.63f,-.025f);
        g.stop();
    }
    void simulate(Game &g){
        for(int i=0;i<13;i++){
            Vec p=pos[i];
            pos[i]=p+(p-old[i])*.995f+Vec{0,-9.81f*h*h,0};
            old[i]=p;
        }
        auto link=[&](int i,int j,float min,float max=0){
            Vec d=pos[i]-pos[j];
            float len=d.length();
            if(len<.000001f)return;
            Vec correction=d*(.5f*(1-std::clamp(len,min,max?max:min)/len));
            pos[i]=pos[i]-correction;
            pos[j]=pos[j]+correction;
        };
        for(int pass=0;pass<8;pass++){
            link(0,6,.188f);link(3,9,.40f);
            link(1,7,.16f,.74f);
            for(int i:{0,6}){
                link(i,i+3,.459f);link(i,9-i,.535f);
                link(i,12,.70f);link(i+3,12,.319f);
                link(i,i+1,.423f);link(i+1,i+2,.416f);
                link(i,i+2,.35f,.838f);
                link(i+3,i+4,.30f);link(i+4,i+5,.39f);
                link(i+3,i+5,.27f,.685f);
                link(i+4,i,.215f,.73f);
            }
            for(int i=0;i<13;i++){
                constexpr float radius[]={.143f,.077f,.10f,.15f,.07f,.05f};
                float floor=.04f+(i==12?.139f:radius[i%6]);
                Vec &p=pos[i];
                if(p.y<floor){
                    p.y=floor;
                    if(pass==7)old[i]=old[i]+(p-old[i])*.62f;
                    old[i].y=floor;
                }
                if(pass==7&&g.obstacle(p.x,p.z)){
                    p.x=old[i].x;p.z=old[i].z;
                }
            }
        }
        Vec centre=(pos[0]+pos[6])*.5f;
        if(g.footSpace(centre.x,centre.z)){g.p.x=centre.x;g.p.z=centre.z;}
    }
    void tick(Game &g,float dt){
        if(dt<=0)return;
        dt=std::min(dt,.1f);
        if(!fallen&&!g.driving&&g.mode==1&&g.hitX*g.hitX+g.hitZ*g.hitZ>36){
            // Carry tangential momentum, rebound from the blocked axis.
            g.walkX-=.48f*g.hitX;g.walkZ-=.48f*g.hitZ;
            trigger(g);
        }
        if(fallen){
            clock+=dt;
            while(clock>=h){simulate(g);clock-=h;}
            return;
        }
        Vec v{g.walkX,g.vertical,g.walkZ},a=(v-velocity)*(1/dt);
        velocity=v;
        float drive=std::clamp(a.x*sinf(g.p.yaw)-a.z*cosf(g.p.yaw),-24.f,24.f);
        float step=g.amount*sinf(2*g.phase);
        int n=int(ceilf(dt/h));
        for(int i=0;i<n;i++){
            float t=dt/n;
            spin+=t*(-145*sway-12*spin-drive*1.6f+24*step);
            sway=std::clamp(sway+t*spin,-.43f,.43f);
            lift+=t*(-275*bounce-17*lift-.15f*std::clamp(a.y,-30.f,40.f)+5*step);
            bounce=std::clamp(bounce+t*lift,-.032f,.032f);
        }
    }
    void drawExtras(const Game &g,int id)const{
        float phase=roundf(g.phase*24/6.2831853f)*6.2831853f/24;
        person(id,phase,g.amount<.2f?0:1,g.crouching,10,sway,bounce);
    }
    void draw(int id)const{
        Vec right=(pos[9]-pos[3]).unit();
        auto segment=[&](int part,Vec origin,Vec axis,Vec pivot,float angle=0){
            Vec y=axis.unit(),z=right.cross(y).unit(),x=y.cross(z);
            float m[]={x.x,x.y,x.z,0,y.x,y.y,y.z,0,z.x,z.y,z.z,0,origin.x,origin.y,origin.z,1};
            glPushMatrix();glMultMatrixf(m);
            glRotatef(-angle*57.29578f,1,0,0);
            glTranslatef(-pivot.x,-pivot.y,-pivot.z);
            person(id,0,0,0,part);
            glPopMatrix();
        };
        Vec hip=(pos[0]+pos[6])*.5f;
        segment(9,hip,(pos[3]+pos[9])*.5f-hip,{0,.936f,0});
        for(int i:{0,6}){
            float s=i?1:-1,w=id==0?.175f:id==1?.215f:.203f;
            int k=i?5:1;
            segment(k,pos[i],pos[i]-pos[i+1],{s*.094f,.936f,0});
            segment(k+1,pos[i+1],pos[i+1]-pos[i+2],{s*.094f,.513f,0});
            segment(k+2,pos[i+3],pos[i+3]-pos[i+4],{s*w,1.383f,0},-.1f);
            segment(k+3,pos[i+4],pos[i+4]-pos[i+5],{s*(w+.049f),1.383f-.296f*cosf(.1f),.296f*sinf(.1f)},.26f);
        }
    }
};

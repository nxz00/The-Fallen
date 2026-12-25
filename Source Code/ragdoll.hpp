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
    bool fallen=false,recovering=false;
    float rise=0;
    Vec down[13]{},standing[13]{};
    static float radius(int i){
        constexpr float sizes[]={.143f,.077f,.10f,.15f,.07f,.05f};
        return i==12?.139f:sizes[i%6];
    }
    // Project the joint onto the closest face of the oriented car footprint.
    static void carContact(const Game &g,Vec &p,int i,Vec *previous=nullptr){
        float c=cosf(g.vehicle.yaw),s=sinf(g.vehicle.yaw);
        float dx=p.x-g.vehicle.x,dz=p.z-g.vehicle.z;
        float x=c*dx+s*dz,z=c*dz-s*dx;
        float a=1.04f+radius(i)-fabsf(x),b=2.12f+radius(i)-fabsf(z);
        if(a<=0||b<=0)return;
        Vec normal=a<b?Vec{c,0,s}*copysignf(1.f,x):Vec{-s,0,c}*copysignf(1.f,z);
        Vec motion=previous?p-*previous:Vec{};
        p=p+normal*std::min(a,b);
        if(previous){
            // Correct penetration without launching the joint on the next Verlet step.
            float inward=std::min(0.f,motion.x*normal.x+motion.z*normal.z);
            Vec slide=motion-normal*inward;
            *previous=p-slide;
        }
    }
    float sway=0,bounce=0,spin=0,lift=0,clock=0;
    static constexpr float h=1.f/120;
    void trigger(Game &g){
        if(g.driving)return;
        if(recovering)return;
        if(fallen){
            BodyFX target;
            target.trigger(g);
            for(int i=0;i<13;i++){down[i]=pos[i];standing[i]=target.pos[i];}
            recovering=true;
            return;
        }
        fallen=true;
        float c=cosf(g.p.yaw),s=sinf(g.p.yaw);
        auto seed=[&](int i,float x,float y,float z){
            Vec v{g.walkX+s*y,g.vertical,g.walkZ-c*y};
            pos[i]={g.p.x+c*x-s*z,g.height+y+.04f,g.p.z+s*x+c*z};
            carContact(g,pos[i],i);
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
    // Apply a forward impulse and pitch about the hips. A second dive
    // kicks a loose body back up, even when it has landed on its side.
    void dive(Game &g){
        if(g.driving||recovering||g.mode!=1)return;
        if(!fallen)trigger(g);
        Vec forward{sinf(g.p.yaw),0,-cosf(g.p.yaw)};
        Vec hip=(pos[0]+pos[6])*.5f;
        for(int i=0;i<13;i++){
            Vec r=pos[i]-hip;
            Vec v=(pos[i]-old[i])*(1/h)+forward*(4.4f+4*r.y);
            v.y+=3.6f-4*(r.x*forward.x+r.z*forward.z);
            old[i]=pos[i]-v*(h*std::min(1.f,16.f/std::max(.01f,v.length())));
        }
    }
    float balance=0;
    // Relative inverse masses. A wrist yields more than a hip during a collision.
    static float mobility(int i){
        constexpr float weights[]={.45f,.85f,1.35f,.55f,1.25f,1.8f};
        return i==12?.8f:weights[i%6];
    }
    void separate(int i,int j,Vec error){
        float share=mobility(i)/(mobility(i)+mobility(j));
        pos[i]=pos[i]-error*share;
        pos[j]=pos[j]+error*(1-share);
    }
    void selfContact(){
        // Only distal limbs can hit the rest of the skeleton. Hips deliberately overlap.
        for(int i:{1,2,4,5,7,8,10,11}){
            for(int j=0;j<13;j++){
                if(j<=i&&j!=12&&j%3!=0)continue;
                Vec d=pos[i]-pos[j];
                float r=radius(i)+radius(j),d2=d.x*d.x+d.y*d.y+d.z*d.z;
                if(d2>=r*r)continue;
                if(d2<1e-10f){
                    d=old[i]-old[j];
                    if(d.length()<.00001f)d={i<6?-1.f:1.f,0,0};
                    separate(i,j,d.unit()*-r);
                }else separate(i,j,d*(1-r/sqrtf(d2)));
            }
        }
    }
    void constrain(){
        selfContact();
        auto link=[&](int i,int j,float min,float max=0){
            Vec d=pos[i]-pos[j];
            float len=d.length();
            if(len<.000001f)return;
            separate(i,j,d*(1-std::clamp(len,min,max?max:min)/len));
        };
        link(0,6,.188f);link(3,9,.40f);
        link(1,7,.16f,.74f);
        link(2,8,.20f,1.58f);
        link(4,10,.18f,.99f);
        for(int i:{0,6}){
            link(i,i+3,.459f);link(i,9-i,.535f);
            link(i,12,.70f);link(i+3,12,.319f);
            link(i,i+1,.423f);link(i+1,i+2,.416f);
            link(i,i+2,.35f,.838f);
            link(i+3,i+4,.30f);link(i+4,i+5,.39f);
            link(i+3,i+5,.27f,.685f);
            link(i+4,i,.215f,.73f);
        }
    }
    void simulate(Game &g){
        float incoming[13]{};
        for(int i=0;i<13;i++){
            Vec p=pos[i];
            pos[i]=p+(p-old[i])*.995f+Vec{0,-9.81f*h*h,0};
            // Reach out and plant the feet during the first instant of a fall.
            if(balance>0){
                float side=i<6?-1.f:1.f;
                Vec right{cosf(g.p.yaw),0,sinf(g.p.yaw)};
                if(i%6==5)pos[i]=pos[i]+(right*(side*22)+Vec{0,26,0})*(h*h);
                if(i%6==2)pos[i]=pos[i]+(pos[12]-p-Vec{0,1.8f,0})*(34*h*h);
            }
            // Capture velocity before joint projection and floor clamping.
            incoming[i]=std::max(0.f,p.y-pos[i].y);
            old[i]=p;
        }
        // Damp relative motion along connected joints, retaining centre-of-mass motion.
        for(int root:{0,6})for(int link:{0,1,3,4}){
            int i=root+link,j=i+1;
            Vec axis=(pos[i]-pos[j]).unit();
            Vec delta=(pos[i]-old[i])-(pos[j]-old[j]);
            float relative=axis.x*delta.x+axis.y*delta.y+axis.z*delta.z;
            Vec correction=axis*(relative*.12f);
            old[i]=old[i]+correction;
            old[j]=old[j]-correction;
        }
        for(int pass=0;pass<8;pass++){
            constrain();
            for(int i=0;i<13;i++){
                float floor=.04f+radius(i);
                Vec &p=pos[i];
                if(p.y<=floor){
                    p.y=floor;
                    if(pass==7){
                        // Preserve the incoming normal speed before applying tangential drag.
                        float drop=incoming[i];
                        float rebound=drop>1.6f*h?.18f*drop:0.f;
                        float slip=hypotf(p.x-old[i].x,p.z-old[i].z);
                        float friction=.68f*std::max(9.81f*h*h,drop+rebound);
                        if(slip>0)old[i]=old[i]+(p-old[i])*std::min(1.f,friction/slip);
                        old[i].y=floor-rebound;
                    }
                }
                carContact(g,p,i,&old[i]);
                if(pass==7&&g.obstacle(p.x,p.z)){
                    // Preserve tangential motion at walls, including concave corners.
                    if(!g.obstacle(old[i].x,p.z))p.x=old[i].x;
                    else if(!g.obstacle(p.x,old[i].z))p.z=old[i].z;
                    else {p.x=old[i].x;p.z=old[i].z;}
                }
            }
        }
        balance=std::max(0.f,balance-h);
        Vec centre=(pos[0]+pos[6])*.5f;
        if(g.footSpace(centre.x,centre.z)){g.p.x=centre.x;g.p.z=centre.z;}
    }
    void tick(Game &g,float dt){
        if(dt<=0)return;
        dt=std::min(dt,.1f);
        float impact=hypotf(g.hitX,g.hitZ);
        if(!fallen&&!g.driving&&g.mode==1&&impact>3.1f){
            if(impact<=6){
                // Catch a walking stumble with a short corrective step.
                g.walkX-=.36f*g.hitX;
                g.walkZ-=.36f*g.hitZ;
                spin+=2.8f;
                lift=-.55f;
            }else{
                Vec normal{-g.hitX/impact,0,-g.hitZ/impact};
                g.walkX-=.38f*g.hitX;g.walkZ-=.38f*g.hitZ;
                trigger(g);
                balance=.20f;
                for(int i=0;i<13;i++){
                    float y=pos[i].y-pos[0].y;
                    old[i]=old[i]-(normal*(impact*.48f*y)+Vec{0,1.25f,0})*h;
                }
            }
        }
        if(fallen){
            if(recovering){
                rise=std::min(1.f,rise+dt/.8f);
                float t=rise*rise*(3-2*rise);
                Vec forward{sinf(g.p.yaw),0,-cosf(g.p.yaw)};
                for(int i=0;i<13;i++){
                    // Bring feet underneath first, leaning over bent knees.
                    int part=i%6;
                    float blend=part==2?1-(1-t)*(1-t):t;
                    float lean=i==12?.30f:part==1?.24f:part>=3?.19f:0;
                    pos[i]=down[i]*(1-blend)+standing[i]*blend+forward*(4*t*(1-t)*lean);
                }
                for(int pass=0;pass<8;pass++){
                    constrain();
                    for(int i=0;i<13;i++){
                        Vec &p=pos[i];
                        p.y=std::max(p.y,.04f+radius(i));
                        carContact(g,p,i);
                        if(g.obstacle(p.x,p.z)){p.x=old[i].x;p.z=old[i].z;}
                        old[i]=p;
                    }
                }
                if(rise>=1){*this=BodyFX{};g.stop();}
                return;
            }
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
        float phase=roundf(g.phase*48/6.2831853f)*6.2831853f/48;
        person(id,phase,g.amount<.2f?0:hypotf(g.walkX,g.walkZ)>5?1.32f:1.f,g.crouching,10,sway,bounce);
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

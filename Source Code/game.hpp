#pragma once
#include <algorithm>
#include <cmath>

struct Pose { float x,z,yaw=0; };
struct Game {
    int mode=0,stage=0;
    Pose p{0,12},vehicle{3,5};
    bool driving=false,roam=false,handbrake=false,crouching=false;
    int selection=0;

    // SI units. World up is Y, local forward is -Z, yaw increases to the right.
    float speed=0,phase=0,amount=0,height=0,vertical=0;
    float roll=0,pitch=0,wheel=0,steering=0;
    float lateral=0,yawRate=0,rollRate=0,pitchRate=0;
    float walkX=0,walkZ=0,impact=0,hitX=0,hitZ=0;
    bool solid(float x,float z)const{return roam?germany::solid(x,z):blocked(x,z);}
    bool obstacle(float x,float z)const{return solid(x,z)||quay::parked(x,z,roam);}
    bool near()const{return hypotf(vehicle.x-p.x,vehicle.z-p.z)<3.2f;}
    void stop(){
        speed=lateral=yawRate=rollRate=pitchRate=roll=pitch=steering=impact=0;
        hitX=hitZ=walkX=walkZ=phase=amount=height=vertical=0;
        crouching=handbrake=false;
    }
    void travel(){
        auto h=germany::hubs[selection];
        p={256.f*h.i,256.f*h.j+12};
        vehicle=p;driving=true;stop();mode=1;
    }
    bool footSpace(float x,float z)const{
        float dx=x-vehicle.x,dz=z-vehicle.z,s=sinf(vehicle.yaw),c=cosf(vehicle.yaw);
        if(fabsf(dx*c+dz*s)<1.32f&&fabsf(dx*s-dz*c)<2.4f)return false;
        for(float a:{-.24f,.24f})for(float b:{-.24f,.24f})
            if(obstacle(x+a,z+b))return false;
        return true;
    }
    void enter(){
        if(driving){
            if(hypotf(speed,lateral)>=2)return;
            for(float side:{-1.8f,1.8f}){
                float x=p.x+side*cosf(p.yaw),z=p.z+side*sinf(p.yaw);
                if(footSpace(x,z)){p={x,z,p.yaw};driving=false;stop();return;}
            }
        }else if(near()&&height==0){driving=true;p=vehicle;stop();}
    }
    void jump(){
        if(mode==1&&!driving&&!crouching&&height==0&&vertical==0)vertical=4.64f;
    }
    void walk(float dt,float f,float r,bool sprint){
        const float input=hypotf(f,r),s=sinf(p.yaw),c=cosf(p.yaw);
        float target=(crouching?1.65f:sprint?7.4f:3.85f)/std::max(1.f,input);
        float ax=(s*f+c*r)*target-walkX,az=(s*r-c*f)*target-walkZ;
        float accel=height>0?3.5f:input>0?17.f:24.f;
        float blend=std::min(1.f,accel*dt/std::max(.0001f,hypotf(ax,az)));
        walkX+=ax*blend;walkZ+=az*blend;
        vertical-=9.81f*dt;height+=vertical*dt;
        if(height<=0){vertical=0;height=0;}
        hitX=hitZ=0;
        if(footSpace(p.x+walkX*dt,p.z))p.x+=walkX*dt;else {hitX=walkX;walkX=0;}
        if(footSpace(p.x,p.z+walkZ*dt))p.z+=walkZ*dt;else {hitZ=walkZ;walkZ=0;}
        float pace=height>0?0:hypotf(walkX,walkZ);
        phase=remainderf(phase+pace*dt*(crouching?4.f:2.65f),6.2831853f);
        amount+=(std::min(1.f,pace/3.5f)-amount)*dt*15;
    }
    // Sample the perimeter of the rotated coupe. Maximum step is under half
    // a metre at top speed, well below a parked car or a building's width.
    bool carSpace(float x,float z,float yaw)const{
        float c=cosf(yaw),s=sinf(yaw);
        for(float a:{-1.06f,1.06f})for(float b:{-2.12f,-1.06f,0.f,1.06f,2.12f})
            if(obstacle(x+c*a+s*b,z+s*a-c*b))return false;
        for(float b:{-2.12f,2.12f})if(obstacle(x+s*b,z-c*b))return false;
        return true;
    }
    static void spring(float &angle,float &rate,float target,float dt){
        rate+=dt*(152.f*(target-angle)-17.f*rate);
        angle=std::clamp(angle+dt*rate,-.09f,.09f);
    }
    void drive(float dt,float f,float r){
        constexpr float front=1.285f,rear=1.25f,mass=1430.f,inertia=2280.f;
        const float v=fabsf(speed),oldSpeed=speed;
        // Brake against the current direction before engaging reverse.
        bool braking=f*speed<0;
        float drive=braking?0:f*(f>0?7.4f/(1+.029f*v):3.8f);
        float drag=.0031f*v*v+.19f+(f==0?.45f:0);
        float decel=drag+(braking?10.3f:0)+(handbrake?5.8f:0);
        speed+=dt*(handbrake?0:drive);
        speed-=std::clamp(speed,-decel*dt,decel*dt);
        speed=std::clamp(speed,-10.f,54.f);
        float target=r*(.54f/(1+.008f*v*v)+.028f);
        steering+=std::clamp(target-steering,-dt*2.15f,dt*2.15f);

        // Bicycle model. Axle slip is measured perpendicular to each wheel.
        // Combined longitudinal and lateral demand is limited by tire grip.
        float accel=(speed-oldSpeed)/dt;
        float grip=mass*9.81f*1.07f;
        float frontWeight=std::clamp((rear-.48f*accel/9.81f)/(front+rear),.27f,.76f);
        float budget=sqrtf(std::max(.08f,1-accel*accel/115.f));
        float sf=sinf(steering),cf=cosf(steering);
        float slipF=(lateral+front*yawRate)*cf-speed*sf;
        float slipR=lateral-rear*yawRate;
        float limitF=grip*frontWeight*budget;
        float limitR=grip*(1-frontWeight)*(handbrake?.19f:budget);
        float gain=84000.f/std::max(v,4.f);
        float forceF=std::clamp(-gain*slipF,-limitF,limitF);
        float forceR=std::clamp(-gain*slipR*1.12f,-limitR,limitR);
        float sideAccel=(forceF*cf+forceR)/mass;
        float torque=front*forceF*cf-rear*forceR;
        yawRate+=dt*(torque/inertia-yawRate*.47f);
        // Blend to geometric steering at parking speeds to avoid tire chatter.
        float blend=std::clamp((5-v)*.33f,0.f,1.f);
        yawRate+=(speed*tanf(steering)/(front+rear)-yawRate)*blend;
        lateral+=sideAccel*dt;
        lateral+=(yawRate*rear-lateral)*blend;
        speed-=forceF*sf*dt/mass;
        float turn=dt*yawRate;
        if(!carSpace(p.x,p.z,p.yaw+turn)){turn=0;yawRate=0;}
        // Preserve world momentum while the chassis rotates underneath it.
        float c=cosf(p.yaw),s=sinf(p.yaw);
        float vx=s*speed+c*lateral,vz=-c*speed+s*lateral;
        p.yaw=remainderf(p.yaw+turn,6.2831853f);
        impact=std::max(0.f,impact-20*dt);
        auto resolve=[&](float &normal,float &tangent){
            impact=std::max(impact,fabsf(normal));
            tangent*=.88f;normal*=-.13f;yawRate*=.38f;
        };
        if(carSpace(p.x+vx*dt,p.z,p.yaw))p.x+=vx*dt;else resolve(vx,vz);
        if(carSpace(p.x,p.z+vz*dt,p.yaw))p.z+=vz*dt;else resolve(vz,vx);
        s=sinf(p.yaw);c=cosf(p.yaw);
        speed=vx*s-vz*c;lateral=vx*c+vz*s;
        wheel=remainderf(wheel+dt*speed/.322f,6.2831853f);
        spring(roll,rollRate,sideAccel*.006f,dt);
        spring(pitch,pitchRate,std::clamp((speed-oldSpeed)/dt,-25.f,25.f)*.004f,dt);
        vehicle=p;
    }
    void tick(float dt,float f,float r,bool sprint){
        if(mode!=1||dt<=0)return;
        // Bound integration error even for callers updating at 30 Hz.
        int steps=std::max(1,int(ceilf(dt*120.f)));
        for(int i=0;i<steps;i++){
            if(driving)drive(dt/steps,f,r);else walk(dt/steps,f,r,sprint);
            if(roam)continue;
            int next=advance(stage,p.x,p.z,driving);
            if(next==stage)continue;
            stage=next;
            if(stage==2||stage==4||stage==6){
                driving=false;stop();
                if(stage==2){p={32,60};vehicle={32,48};}
                if(stage==4){p={-32,12};vehicle={-35,5};}
                if(stage==6){mode=3;p={0,-94};vehicle={4,-96};}
                break;
            }
        }
    }
};

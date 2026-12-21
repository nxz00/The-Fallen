#pragma once
#include "range.hpp"
#include "armory.hpp"
#include "barrier.hpp"

// The first-person camera and the score test use the same eye and ray.
struct Practice {
    Range r;
    bool yard=false,armed=false,zoom=false,pressed=false;
    float pitch=0,aim=0,loadDuration=0;
    int firedWeapon=0;
    SDL_AudioDeviceID sound=0;
    float eye(const Game&g)const{return 1.59f+g.height-(g.crouching?.49f:0);}
    void play(){
        if(!sound){
            if(SDL_InitSubSystem(SDL_INIT_AUDIO))return;
            SDL_AudioSpec want{};want.freq=24000;want.format=AUDIO_F32SYS;want.channels=1;want.samples=512;
            sound=SDL_OpenAudioDevice(nullptr,0,&want,nullptr,0);
            if(!sound)return;
            SDL_PauseAudioDevice(sound,0);
        }
        float samples[7200],bass=0;
        unsigned seed=123+r.shots;
        for(int i=0;i<7200;i++){
            float t=i/24000.f;
            seed=seed*1664525u+1013904223u;
            float n=(seed>>16)/32768.f-1;
            bass+=.14f*(n-bass);
            float f=r.weapon==1?96:r.weapon==2?68:r.weapon==4?79:r.weapon==5?169:138;
            samples[i]=.32f*(n*expf(-t*58)+(bass+.45f*sinf(t*f*6.28f+4*sinf(t*30)))*expf(-t*f*.19f));
            if(r.hitTime>.17f&&i>650)samples[i]+=.043f*sinf(t*7600)*expf(-10*t);
        }
        SDL_ClearQueuedAudio(sound);
        SDL_QueueAudio(sound,samples,sizeof samples);
    }
    void close(){yard=armed=zoom=pressed=false;pitch=aim=loadDuration=0;firedWeapon=0;r.reset();}
    void start(Game&g){
        close();yard=armed=true;g=Game{};g.mode=1;g.p={0,3};g.vehicle={32,12};
    }
    void tick(Game&g,float dt,int forcedButtons=-1){
        if(!armed||g.mode!=1){pressed=zoom=false;aim=0;return;}
        loadDuration=std::max(loadDuration,r.reloadTime);
        r.update(dt);
        if(!r.reloadTime)loadDuration=0;
        Uint32 buttons=forcedButtons>=0?Uint32(forcedButtons):SDL_GetMouseState(nullptr,nullptr);
        zoom=(buttons&SDL_BUTTON_RMASK)&&!r.reloadTime;
        float rate=zoom?5.4f:7.5f;
        aim=std::clamp(aim+(zoom?rate:-rate)*std::max(dt,0.f),0.f,1.f);
        if(pressed||(r.automatic()&&(buttons&SDL_BUTTON_LMASK))){
            float y=eye(g);
            if(r.fire(g.p.x,y,g.p.z,sinf(g.p.yaw)*cosf(pitch),sinf(pitch),-cosf(g.p.yaw)*cosf(pitch),yard)){
                for(auto &t:r.traces)if(t.life>0){
                    float dx=t.x-g.p.x,dy=t.y-y,dz=t.z-g.p.z;
                    int count=int(sqrtf(dx*dx+dy*dy+dz*dz)*6)+1;
                    for(int i=1;i<count;i++){
                        float f=float(i)/count,x=g.p.x+dx*f,z=g.p.z+dz*f;
                        if(y+dy*f<.06f||(!yard&&g.obstacle(x,z))){
                            t.x=x;t.y=y+dy*f;t.z=z;break;
                        }
                    }
                }
                firedWeapon=r.weapon;
                play();
            }
        }
        pressed=false;
    }
    void targets(){
        using namespace fallen_mesh;
        for(float side:{-1.f,1.f})for(float z:{-3.f,-18.f,-33.f}){
            glPushMatrix();glTranslatef(side*5,.03,z);glRotatef(90,0,1,0);barrier::draw();glPopMatrix();
        }
        for(int i=-2;i<=2;i++){glPushMatrix();glTranslatef(i*2.4,.03,-43);barrier::draw();glPopMatrix();}
        for(auto t:r.targets){
            glPushMatrix();glTranslatef(t.x,0,t.z);
            begin();
            box({},0x2d3740,0,.105,0,.95,.18,.52);
            box({},0x555c66,0,t.y*.5f,-.044,.078,t.y,.08);
            end();
            glTranslatef(0,t.y,0);
            glRotatef(std::min(1.f,t.down*5)*-89,1,0,0);
            for(int j=0;j<5;j++){
                float a=t.radius*(1-.2f*j);
                int c=j==4?0xff5421:j%2?0xfef1cd:0x202534;
                glColor3ub(c>>16,c>>8,c);
                glBegin(GL_TRIANGLE_FAN);glVertex3f(0,0,j*.009f);
                for(int k=0;k<=48;k++)glVertex3f(a*cosf(k*.130899694f),a*sinf(k*.130899694f),j*.009f);
                glEnd();
            }
            glPopMatrix();
        }
    }
    void effects(const Game&g){
        glDisable(GL_FOG);
        glBegin(GL_LINES);
        for(auto t:r.traces)if(t.life>0){
            glColor4ub(255,169,72,16);glVertex3f(g.p.x+.23f*cosf(g.p.yaw),eye(g)-.18f,g.p.z+.23f*sinf(g.p.yaw));
            glColor4ub(255,227,138,210);glVertex3f(t.x,t.y,t.z);
        }
        glEnd();
    }
    void hands(const Game&g){
        using namespace fallen_mesh;
        if(r.weapon==1&&aim>.92f)return;
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(58,16./9,.025,4);
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();
        float ads=aim*aim*(3-2*aim);
        float bob=.009f*g.amount*sinf(g.phase*2)*(1-.9f*ads);
        float progress=loadDuration?1-r.reloadTime/loadDuration:0;
        float low=std::min(1.f,4*std::min(progress,1-progress));
        low=low*low*(3-2*low);
        float reach=low*sinf(progress*3.141593f);
        float kick=firedWeapon==r.weapon?r.recoil:0;
        float rest=r.weapon==3?-.19f:-.264f;
        float sight=r.weapon==1?-.216f:r.weapon==2?-.15f:r.weapon==3?-.121f:-.148f;
        glTranslatef(.17f*(1-ads)+.04f*low,rest+(sight-rest)*ads+bob-.107f*low,
                     (r.weapon==3?-.40f:-.46f)+kick*.057f-.05f*low);
        glRotatef(10*(1-ads)-13*reach,0,1,0);
        glRotatef(3*(1-ads)+(9-5*ads)*kick-18*low,1,0,0);
        glRotatef(low*39+kick*2,0,0,1);
        static GLuint mesh[6]={};
        GLuint &m=mesh[r.weapon];
        if(!m){
            m=glGenLists(1);glNewList(m,GL_COMPILE);
            if(r.weapon==3){begin();armory::grip(armory::teal);end();}
            else armory::draw(r.weapon,false);
            glEndList();
        }
        glCallList(m);
        float pump=0,lever=0;
        if(r.weapon==1){
            glPushMatrix();
            glTranslatef(0,.204f,.004f);
            glRotatef(-148*std::min(1.f,ads*1.6f),1,0,0);
            begin();
            armory::tube(armory::rubber,-.036f,.007f,0,.037f);
            armory::tube(armory::steel,-.036f,.008f,.007f,.030f);
            armory::tube(armory::dark,-.036f,.009f,.008f,.027f);
            box({},armory::amber,0,-.071f,.004f,.017f,.009f,.011f);
            box({},armory::steel,0,0,0,.038f,.009f,.011f);
            end();glPopMatrix();
        }else if(r.weapon==2&&firedWeapon==2){
            float cycle=std::clamp((.59f-r.cooldown)/.42f,0.f,1.f);
            pump=.086f*powf(sinf(3.141593f*cycle),2);
        }else if(r.weapon==3){
            float slide=r.ammo[3]==0?1.f:std::min(1.f,kick*2);
            glPushMatrix();glTranslatef(0,0,.038f*slide);
            begin();armory::pistol();end();glPopMatrix();
        }else if(r.weapon==4){
            float cycle=std::clamp((.55f-r.cooldown)/.47f,0.f,1.f);
            if(firedWeapon==4)lever=powf(sinf(3.141593f*cycle),2);
            begin();armory::action(lever);end();
        }else if(r.weapon==5){
            begin();armory::magazine(reach);
            box({},armory::steel,-.038f,.098f,-.134f+kick*.17f,.036f,.013f,.024f);
            end();
        }
        begin();
        if(r.weapon==2){
            box({},armory::dark,0,.04f,-.36f+pump,.086f,.073f,.22f);
            for(int j=0;j<10;j++)
                box({},armory::rubber,0,.04f,-.267f-.021f*j+pump,.091f,.078f,.012f);
        }
        for(float side:{-1.f,1.f}){
            bool left=side<0;
            float z=left?(r.weapon==1?-.31f:r.weapon==2?-.36f:r.weapon==4?-.31f:r.weapon==5?-.192f:-.046f):0;
            if(left)z+=pump+reach*(r.weapon==3?.05f:r.weapon==5?.084f:.19f);
            else z-=lever*.06f;
            Frame hand{{side*.039f-(left?.028f*reach:0),
                        (left&&r.weapon!=3?.031f:-.007f)-(left?.16f*reach:.069f*lever),z}};
            int glove=0x343338;
            oval(hand,glove,0,0,0,.035,.053,.061,12);
            for(int j=0;j<4;j++)oval(hand,0x484749,-side*.024f,-.035f+.019f*j,-.036f,.036,.012,.02);
            oval(hand,0x505054,0,.034f,.009,.023,.021,.044);
            int sleeve=g.stage==0?0x983925:g.stage==1?0x292a30:0x86705a;
            sculpt(hand,sleeve,{{-.38f,.085f,.11f,.22f,side*.18f},{-.13f,.069f,.076f,.09f,side*.055f},{-.06f,.053f,.055f,.034f,side*.017f},{-.034f,.047f,.05f,.018f}});
            sculpt(hand,0x23242b,{{-.08f,.055f,.059f,.04f,side*.02f},{-.039f,.05f,.055f,.02f}});
        }
        if(r.flash>0){
            float z=r.weapon==1?-.59f:r.weapon==2?-.71f:r.weapon==4?-.64f:r.weapon==5?-.34f:-.17f;
            oval({},0xffab3d,0,.085,z-.046,.043,.039,.096);
            oval({},0xfff8b2,0,.085,z-.055,.027,.059,.069);
        }
        end();
    }
};

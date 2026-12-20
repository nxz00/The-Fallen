#pragma once
#include "range.hpp"
#include "armory.hpp"
#include "barrier.hpp"

// The first-person camera and the score test use the same eye and ray.
struct Practice {
    Range r;
    bool yard=false,armed=false,zoom=false,pressed=false;
    float pitch=0;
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
            float f=r.weapon==1?96:r.weapon==2?68:138;
            samples[i]=.32f*(n*expf(-t*58)+(bass+.45f*sinf(t*f*6.28f+4*sinf(t*30)))*expf(-t*f*.19f));
            if(r.hitTime>.17f&&i>650)samples[i]+=.043f*sinf(t*7600)*expf(-10*t);
        }
        SDL_ClearQueuedAudio(sound);
        SDL_QueueAudio(sound,samples,sizeof samples);
    }
    void close(){yard=armed=zoom=pressed=false;pitch=0;r.reset();}
    void start(Game&g){
        close();yard=armed=true;g=Game{};g.mode=1;g.p={0,3};g.vehicle={32,12};
    }
    void tick(Game&g,float dt){
        if(!armed||g.mode!=1){pressed=false;return;}
        r.update(dt);
        auto buttons=SDL_GetMouseState(nullptr,nullptr);
        zoom=buttons&SDL_BUTTON_RMASK;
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
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(58,16./9,.025,4);
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();
        float bob=.009f*g.amount*sinf(g.phase*2);
        float low=std::min(1.f,r.reloadTime*3);
        glTranslatef(zoom?.033f:.17f,(zoom?-.209f:r.weapon==3?-.19f:-.264f)+bob-.2f*low,(r.weapon==3?-.40f:-.46f)+r.recoil*.057f);
        glRotatef(zoom?2:10,0,1,0);glRotatef(3+8*r.recoil-33*low,1,0,0);glRotatef(low*32,0,0,1);
        static GLuint mesh[4]={};
        GLuint &m=mesh[r.weapon];
        if(!m){m=glGenLists(1);glNewList(m,GL_COMPILE);armory::draw(r.weapon);glEndList();}
        glCallList(m);
        begin();
        for(float side:{-1.f,1.f}){
            bool left=side<0;
            float z=left?(r.weapon==1?-.31f:r.weapon==2?-.36f:-.046f):0;
            Frame hand{{side*.039f,left&&r.weapon!=3?.031f:-.007f,z}};
            int glove=0x343338;
            oval(hand,glove,0,0,0,.035,.053,.061,12);
            for(int j=0;j<4;j++)oval(hand,0x484749,-side*.024f,-.035f+.019f*j,-.036f,.036,.012,.02);
            oval(hand,0x505054,0,.034f,.009,.023,.021,.044);
            int sleeve=g.stage==0?0x983925:g.stage==1?0x292a30:0x86705a;
            sculpt(hand,sleeve,{{-.38f,.085f,.11f,.22f,side*.18f},{-.13f,.069f,.076f,.09f,side*.055f},{-.06f,.053f,.055f,.034f,side*.017f},{-.034f,.047f,.05f,.018f}});
            sculpt(hand,0x23242b,{{-.08f,.055f,.059f,.04f,side*.02f},{-.039f,.05f,.055f,.02f}});
        }
        if(r.flash>0){
            float z=r.weapon==1?-.59f:r.weapon==2?-.71f:-.17f;
            oval({},0xffab3d,0,.085,z-.046,.043,.039,.096);
            oval({},0xfff8b2,0,.085,z-.055,.027,.059,.069);
        }
        end();
    }
};

#pragma once
#include "evidence.hpp"
struct NightShift {
    float lid=0,hatch=0,entry=0,door=0,brake=0,blink=0,notice=0;
    bool opened=false,muted=false;
    int last=-1,found=0;
    SDL_AudioDeviceID device=0;
    Uint8* samples=nullptr;
    Uint32 length=0;
    struct Line {unsigned start=0,count=0;} lines[32]{};
    void load(){
        SDL_AudioSpec spec{};
        if(!SDL_LoadWAV("Audio/Dialogue.wav",&spec,&samples,&length))return;
        std::ifstream in("Audio/Dialogue.txt");int i;unsigned a,b;
        while(in>>i>>a>>b)if(i>=0&&i<32&&a<=length/2&&b<=length/2-a)lines[i]={a,b};
        if(!bridge.active&&SDL_InitSubSystem(SDL_INIT_AUDIO)==0){
            device=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);
            if(device)SDL_PauseAudioDevice(device,0);
        }
    }
    void release(){if(device)SDL_CloseAudioDevice(device);if(samples)SDL_FreeWAV(samples);}
    void speak(int id){
        if(device)SDL_ClearQueuedAudio(device);
        if(muted||id<0)return;
        bridge.cue(id);
        if(device&&lines[id].count)SDL_QueueAudio(device,samples+2*lines[id].start,2*lines[id].count);
    }
    void toggle(){muted=!muted;notice=2;if(muted)speak(-1);else last=-1;}
    void reset(){opened=false;hatch=lid=door=entry=brake=blink=0;found=0;last=-1;speak(-1);}
    bool closeTo(const Game&g)const{
        return !g.driving&&!body.fallen&&!practice.yard&&hypotf(g.vehicle.x-g.p.x,g.vehicle.z-g.p.z)<4.4f;
    }
    void use(Game&g){
        if(!closeTo(g)||g.mode!=1)return;
        opened=!opened;blink=1.15f;
        if(opened)practice.armed=false;
    }
    void interact(Game&g){
        if(opened&&lid>.9f&&closeTo(g)&&!episode.active()&&g.stage==0&&!g.roam){
            found=1;g.mode=13;practice.armed=false;
        }else episode.inspect(g);
    }
    void tick(Game&g,float dt){
        notice=std::max(0.f,notice-dt);
        if(device)SDL_PauseAudioDevice(device,g.mode==2||g.mode==7);
        if(g.mode==2||g.mode==7)return;
        if(g.mode==1){
            if(!closeTo(g))opened=false;
            hatch=std::clamp(hatch+(opened?1:-1)*dt*1.35f,0.f,1.f);
            lid=hatch*hatch*(3-2*hatch);
            entry=std::max(0.f,entry-dt);
            door=sinf(entry*3.14159265f);
            blink=std::max(0.f,blink-dt);
        }
        int id=-1;
        if(g.mode==1&&!g.roam&&!practice.yard)id=g.stage;
        if(g.mode==3)id=6;
        if(g.mode==4||g.mode==5)id=g.mode+3;
        if(g.mode==12)id=10+(episode.beat?episode.beat+1:episode.branch);
        if(g.mode>=9&&g.mode<=11)id=g.mode+9;
        if(g.mode==13||g.mode==14)id=g.mode+8;
        if(id==0&&last>=21)last=0;
        if(id!=last){if(id>=0||!g.mode)speak(id);last=id;}
    }
    void overlay(const Game&g,float time){
        using namespace fallen_hud;
        static Font f;
        auto label=[&](float x,float y,float size,std::string s,unsigned c=ivory){f.text(x,y,size,s,c,0);};
        if(g.mode==1&&practice.armed&&practice.r.weapon==1&&practice.aim>.02f){
            float a=practice.aim;
            glBegin(GL_QUAD_STRIP);
            for(int i=0;i<=96;i++){
                float u=i*.06544985f;
                color(0x05080a,a*.95f);glVertex2f(640+cosf(u)*860,360+sinf(u)*860);
                glVertex2f(640+cosf(u)*289,360+sinf(u)*289);
            }
            glEnd();
            rect(352,359,576,2,ink,a);rect(639,72,2,576,ink,a);
            for(int i=-5;i<=5;i++)if(i){rect(639+i*36,353,2,14,ink,a);rect(633,359+i*36,14,2,ink,a);}
            rect(637,357,6,6,0xff5322,a);
        }
        if(g.mode==1&&closeTo(g)&&!practice.armed){
            rect(433,551,414,40,ink,.88);
            label(449,578,17,opened&&lid>.9f&&!g.roam&&!g.stage?"X    Play tape                 J    Close trunk":opened?"J    Close trunk":"J    Open trunk",orange);
        }
        if(found==2&&(g.mode==10||g.mode==11)){
            rect(68,544,1110,81,ink,.88);
            label(83,573,16,"SIDE B    /    BONUS LEAD",orange);
            label(83,605,20,g.mode==10?"The Bremen payment clears. Mara gets a text from her mother: I got them out.":"The accountant used her mother's number. Mara circles his name on the duplicate tag.");
        }
        if(g.mode==13||g.mode==14){
            rect(0,0,1280,720,ink,.86);
            label(75,153,18,"HAMBURG    /    PERSONAL EFFECTS     04",orange);
            label(72,235,48,g.mode==13?"Side B":"The lining");
            if(g.mode==13){
                label(75,310,23,"Mara: Mom?");
                label(75,356,21,"Mara, if you found this, don't come looking for me.");
                label(75,390,21,"Check the lining of the bag.");
                label(75,532,20,"ENTER    Search the lining",orange);
            }else{
                label(75,310,22,"It's her clock number. She was on that shift.");
                label(75,363,20,"The same number appears twice on the payroll.");
                label(75,397,20,"One payment went to a woman in Bremen.");
                label(75,532,20,"ENTER    Keep the tag and return",orange);
            }
            glClear(GL_DEPTH_BUFFER_BIT);glEnable(GL_DEPTH_TEST);
            glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-640,640,-360,360,-900,900);
            glMatrixMode(GL_MODELVIEW);glLoadIdentity();glTranslatef(340,6,0);
            glScalef(765,765,765);glRotatef(69+8*sinf(time),1,0,0);glRotatef(10*sinf(time*.7f),0,1,0);
            evidence::draw();screen();
        }
        if(notice>0){rect(520,25,240,40,ink,.94);label(544,52,17,muted?"F6    Voices off":"F6    Voices on",orange);}
    }
};
inline NightShift night;

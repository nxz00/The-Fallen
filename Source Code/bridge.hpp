#pragma once
#include <sstream>
#include <iostream>
#include <fstream>
#include <array>
// Local test protocol. Only enabled by --bridge. No network listener.
struct Bridge {
    bool active=false;
    int count=0,frame=0,buttons=0;
    std::array<Uint8,SDL_NUM_SCANCODES> keys{};
    std::ofstream video,log;
    void start(){
        active=true;
        log.open(".build/cues.txt");
        if(getenv("FALLEN_CAPTURE"))video.open(".build/game.rgb",std::ios::binary);
    }
    void cue(int id){if(active)log<<frame<<" "<<id<<std::endl;}
    bool next(){
        if(count)return true;
        std::string line,list,key;
        if(!std::getline(std::cin,line))return false;
        int dx,dy,b;
        std::istringstream input(line);
        if(!(input>>count>>list>>dx>>dy>>b)||count<1||count>240)return false;
        std::istringstream names(list);
        auto old=keys;keys.fill(0);
        while(std::getline(names,key,',')){
            if(key=="-")continue;
            SDL_Scancode code=key=="lshift"?SDL_SCANCODE_LSHIFT:SDL_GetScancodeFromName(key.c_str());
            if(!code)continue;
            keys[code]=1;
            if(!old[code]){
                SDL_Event e{};e.type=SDL_KEYDOWN;e.key.keysym.sym=key.size()==1?SDL_Keycode(key[0]):SDL_GetKeyFromScancode(code);
                e.key.keysym.scancode=code;SDL_PushEvent(&e);
            }
        }
        if(dx||dy){SDL_Event e{};e.type=SDL_MOUSEMOTION;e.motion.xrel=dx;e.motion.yrel=dy;SDL_PushEvent(&e);}
        if((b&1)&&!(buttons&1)){SDL_Event e{};e.type=SDL_MOUSEBUTTONDOWN;e.button.button=SDL_BUTTON_LEFT;SDL_PushEvent(&e);}
        buttons=b;return true;
    }
    void finish(int w,int h,Game &g,float lid,int room,int clues){
        ++frame;--count;
        if(count&&!video.is_open())return;
        std::vector<unsigned char> data(3*w*h);
        glPixelStorei(GL_PACK_ALIGNMENT,1);
        glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,data.data());
        if(video.is_open())video.write((char*)data.data(),data.size());
        if(count)return;
        if(video.is_open())video.flush();
        auto surf=SDL_CreateRGBSurfaceWithFormat(0,w,h,24,SDL_PIXELFORMAT_RGB24);
        for(int i=0;i<h;i++)memcpy((char*)surf->pixels+i*surf->pitch,data.data()+3*w*(h-i-1),3*w);
        SDL_SaveBMP(surf,".build/browser.bmp");SDL_FreeSurface(surf);
        printf("STATE {\"mode\":%d,\"z\":%f,\"x\":%f,\"stage\":%d,\"fallen\":%s,\"trunk\":%f,\"aim\":%f,\"shots\":%d,\"score\":%d,\"frame\":%d,\"driving\":%d,\"vehicle\":%d,\"weapon\":%d,\"room\":%d,\"clues\":%d,\"shift\":%d,\"locks\":%d,\"aligned\":%d,\"cargo\":%.3f,\"city\":%d,\"speed\":%.3f,\"beam\":%.3f,\"runner\":%.3f}\n",
            g.mode,g.p.z,g.p.x,g.stage,body.fallen?"true":"false",lid,practice.aim,practice.r.shots,practice.r.score,frame,g.driving,g.variant,practice.r.weapon,room,clues,int(shift.phase),shift.locks,int(shift.aligned()),shift.cargo(),g.selection,g.speed,shift.beam(),shift.runner);
        fflush(stdout);
    }
};
inline Bridge bridge;

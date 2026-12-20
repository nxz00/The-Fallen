#define GL_GLEXT_PROTOTYPES
#include <SDL.h>
#include <GL/glu.h>
#include <cstdio>
#include <string>
#include <vector>
#include "city.hpp"
#include "models.hpp"
#include "world.hpp"
#include "hud.hpp"
#include "light.hpp"
#include "props.hpp"

struct Goal { float x,z; int hero; };
extern "C" Goal goal(size_t);
extern "C" size_t advance(size_t,float,float,bool);
constexpr float deg=57.29578f;
struct Pose { float x,z,yaw=0; };
struct Game {
    int mode=0,stage=0;
    Pose p{0,12}, vehicle{3,5};
    bool driving=false,roam=false;
    int selection=0;
    bool solid(float x,float z)const{return roam?germany::solid(x,z):blocked(x,z);}
    void travel(){
        auto h=germany::hubs[selection];
        p={256.f*h.i,256.f*h.j+12};
        vehicle=p;driving=true;speed=0;mode=1;
    }
    float speed=0,phase=0,amount=0;
    bool near() const { return hypotf(vehicle.x-p.x,vehicle.z-p.z)<3.2f; }
    void enter(){
        if(driving){
            for(float side:{-1.8f,1.8f}){
                float x=p.x+side*cosf(p.yaw),z=p.z+side*sinf(p.yaw);
                if(!solid(x,z)&&!quay::parked(x,z,roam)){p={x,z,p.yaw}; driving=false;speed=0;break;}
            }
        }else if(near()){ driving=true;p=vehicle; }
    }
    void tick(float dt,float f,float r,bool sprint){
        if(mode!=1)return;
        float dx,dz;
        if(driving){
            speed=std::clamp(speed+dt*(f*14-speed*(f==0?2.3f:.63f)),-8.f,23.f);
            p.yaw+=dt*1.95f*r*std::clamp(speed*.36f,-1.f,1.f);
            dx=speed*dt*sinf(p.yaw);dz=-speed*dt*cosf(p.yaw);
        }else{
            float scale=dt*(sprint?8:4)/std::max(1.f,hypotf(f,r));
            dx=scale*(f*sinf(p.yaw)+r*cosf(p.yaw));
            dz=scale*(r*sinf(p.yaw)-f*cosf(p.yaw));
            phase+=hypotf(dx,dz)*2.65f;
            amount+=(std::min(1.f,hypotf(f,r))-amount)*std::min(1.f,dt*15);
        }
        auto clear=[&](float x,float z){
            float d=driving?1.55f:.25f;
            for(float a:{-d,d})for(float b:{-d,d})if(solid(x+a,z+b)||quay::parked(x+a,z+b,roam))return false;
            return true;
        };
        if(clear(p.x+dx,p.z))p.x+=dx;else if(fabs(dx)>fabs(dz))speed=0;
        if(clear(p.x,p.z+dz))p.z+=dz;else if(fabs(dz)>fabs(dx))speed=0;
        if(driving)vehicle=p;
        if(roam)return;
        int next=advance(stage,p.x,p.z,driving);
        if(next!=stage){
            stage=next;
            if(stage==2||stage==4||stage==6){
                driving=false;speed=amount=0;
                if(stage==2){p={32,60};vehicle={32,48};}
                if(stage==4){p={-32,12};vehicle={-35,5};}
                if(stage==6){mode=3;p={0,-94};vehicle={4,-96};}
            }
        }
    }
};
void screen(){
    glDisable(GL_FOG);glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(0,1280,720,0,-1,1);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
}
void sky(float yaw){
    screen();
    glBegin(GL_QUADS);
    glColor3ub(73,132,180);glVertex2i(0,0);glVertex2i(1280,0);
    glColor3ub(255,187,136);glVertex2i(1280,310);glVertex2i(0,310);
    glVertex2i(0,310);glVertex2i(1280,310);glVertex2i(1280,720);glVertex2i(0,720);
    glEnd();
    float x=804-660*remainderf(yaw,6.283185f);
    glBegin(GL_QUADS);
    for(int i=0;i<42;i++){
        float l=fmodf(77*i-yaw*642+12800,1460)-120,y=23+(i*47)%149;
        float w=24+(i*37)%199;
        glColor4ub(255,221,186,60);
        glVertex2f(l,y);glVertex2f(l+w*.38f,y-2-i%7);
        glColor4ub(255,207,174,10);
        glVertex2f(l+w,y-2);glVertex2f(l+w*.58f,y+i%6);
    }
    glEnd();
    for(int k=16;k>=0;k--){
        glColor4ub(255,241,175,k?9:255);
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x,131);
        for(int i=0;i<=80;i++)glVertex2f(x+(38+k*8)*cosf(i*.07854f),131+(38+k*8)*sinf(i*.07854f));
        glEnd();
    }
}
void place(Pose q,bool autoModel,int id,float phase=0,float amount=0){
    glPushMatrix();glTranslatef(q.x,.04,q.z);glRotatef(-deg*q.yaw,0,1,0);
    glColor4ub(31,20,51,110);
    glBegin(GL_TRIANGLE_FAN);
    for(int i=0;i<=32;i++)glVertex3f((autoModel?1.37:.55)*cosf(i*.19635),.014,(autoModel?2.48:.37)*sinf(i*.19635));
    glEnd();
    if(autoModel){
        static GLuint bodies[3]={};
        if(!bodies[id]){
            bodies[id]=glGenLists(1);
            glNewList(bodies[id],GL_COMPILE);car(id);glEndList();
        }
        glCallList(bodies[id]);
    }else person(id,phase,amount);
    glPopMatrix();
}
void draw(Game &g,bool high,int fps,float t){
    auto p=g.p;
    Goal a=goal(g.stage);
    if(g.roam)a.hero=g.stage;
    bool title=g.mode==0;
    float d=g.driving?8:4.7;
    float sx=sinf(p.yaw),cz=cosf(p.yaw);
    while(d>.8f&&g.solid(p.x-d*sx,p.z+d*cz))d-=.2f;
    auto environment=[&](){
        static GLuint lists[2]={};
        GLuint &list=lists[high];
        if(!list){list=glGenLists(1);glNewList(list,GL_COMPILE);city(high);glEndList();}
        if(g.roam)germany::draw(p.x,p.z,high);else glCallList(list);
    };
    auto actors=[&](){
        place(g.vehicle,true,a.hero);
        if(!g.driving)place(p,false,a.hero,g.phase,g.amount);
        if(g.stage==6){place({-1.3,-95,2.1},false,0);place({1.3,-95,-2.1},false,1);}
    };
    static evening::Sun sun;
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    sky(p.yaw);
    sun.project(p.x,p.z,high,g.roam,[&](){
        environment();
        quay::street(p.x,p.z,high,g.roam);
    },actors);

    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(60,16./9,.12,320);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
    if(title)gluLookAt(-6,11,26,10,3,-12,0,1,0);
    else gluLookAt(p.x-d*sx,1.75+d*.28,p.z+d*cz,p.x+sx*3,1.25,p.z-cz*3,0,1,0);
    GLfloat fog[]={1,.74,.57,1};
    glEnable(GL_FOG);glFogi(GL_FOG_MODE,GL_LINEAR);glFogfv(GL_FOG_COLOR,fog);
    glFogf(GL_FOG_START,high?26:14);glFogf(GL_FOG_END,high?200:136);
    sun.start(high);
    environment();
    quay::street(p.x,p.z,high,g.roam);
    actors();
    sun.stop();
    if(g.stage<6&&!title&&!g.roam){
        glColor4ub(255,213,74,210);
        glBegin(GL_QUAD_STRIP);
        for(int i=0;i<=64;++i)for(float r:{2.2f,2.47f})
            glVertex3f(a.x+r*cosf(i*.098175f),.14,a.z+r*sinf(i*.098175f));
        glEnd();
        glPushMatrix();glTranslatef(a.x,2.6+.18*sin(t*3),a.z);glRotatef(t*64,0,1,0);
        glBegin(GL_TRIANGLES);
        for(int i=0;i<4;i++)for(int s:{-1,1}){
            glColor3ub(255,180+i*20,s==1?101:23);
            glVertex3f(0,s*.73,0);
            for(int j:{i,i+1})glVertex3f(.45*cos(j*1.5708),0,.45*sin(j*1.5708));
        }
        glEnd();glPopMatrix();
    }
    screen();
    hud(g.mode,g.stage,p.x,p.z,p.yaw,a.x,a.z,g.driving,g.near(),high,fps,g.speed,t,g.roam,g.selection);
}
int main(int argc,char**argv){
    bool bench=false,high=false;
    for(int i=1;i<argc;i++){
        std::string arg=argv[i];bench|=arg=="--benchmark";high|=arg=="--plus";
    }
    if(argc>1&&std::string(argv[1])=="--test"){
        Game test;test.mode=1;
        for(int i=0;i<12000&&test.mode==1;i++){
            if(test.stage==2&&test.near())test.enter();
            test.tick(1.f/120,1,0,true);
        }
        if(test.mode!=3)return 1;
        for(auto h:germany::hubs){
            for(int x=0;x!=256*h.i;x+=h.i>0?1:-1)if(germany::solid(x,0))return 2;
            for(int z=0;z!=256*h.j;z+=h.j>0?1:-1)if(germany::solid(h.i*256,z))return 3;
        }
        puts("Prolog und 16 Routen frei");return 0;
    }
    if(SDL_Init(SDL_INIT_VIDEO)){puts(SDL_GetError());return 1;}
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
    SDL_Window *w=SDL_CreateWindow("The Fallen | Nullfracht",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
        high?1280:960,high?720:540,SDL_WINDOW_OPENGL|(bench?SDL_WINDOW_HIDDEN:0));
    if(!w||!SDL_GL_CreateContext(w)){puts(SDL_GetError());return 1;}
    printf("GPU %s\n",glGetString(GL_RENDERER));
    SDL_GL_SetSwapInterval(bench?0:1);
    glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    Game g;
    bool run=true;
    int frames=0,fps=0,lastMode=0;
    auto now=[](){return double(SDL_GetPerformanceCounter())/SDL_GetPerformanceFrequency();};
    double last=now(),start=last,stamp=last;
    std::vector<double> times;
    while(run){
        double current=now();
        float dt=std::min(.12,current-last),t=current-start;last=current;
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT)run=false;
            if(e.type==SDL_MOUSEMOTION&&g.mode==1&&!g.driving)g.p.yaw+=e.motion.xrel*.003f;
            if(e.type!=SDL_KEYDOWN||e.key.repeat)continue;
            switch(e.key.keysym.sym){
                case SDLK_f: if(!g.mode){g.roam=true;g.travel();}break;
                case SDLK_m: if(g.roam&&(g.mode==1||g.mode==6))g.mode=g.mode==1?6:1;break;
                case SDLK_LEFT: case SDLK_RIGHT:
                    if(g.mode==6)g.selection=(g.selection+(e.key.keysym.sym==SDLK_LEFT?15:1))%16;
                    break;
                case SDLK_ESCAPE: if(g.mode==6){g.mode=1;break;} if(!g.mode)run=false;else if(g.mode<3)g.mode=3-g.mode;break;
                case SDLK_q: if(g.mode!=1)run=false;break;
                case SDLK_RETURN: if(g.mode==6){g.travel();break;}if(g.mode>=4)g=Game{};if(g.mode!=3)g.mode=1;break;
                case SDLK_e: if(g.mode==1)g.enter();break;
                case SDLK_r: g=Game{};g.mode=1;break;
                case SDLK_1: case SDLK_2: case SDLK_3:{
                    int id=e.key.keysym.sym-SDLK_1;
                    if(g.roam&&g.mode==1)g.stage=id;
                    else if(g.mode==3&&id<2)g.mode=4+id;
                    break;
                }
                case SDLK_F2: high=!high;SDL_SetWindowSize(w,high?1280:960,high?720:540);break;
            }
        }
        auto k=SDL_GetKeyboardState(nullptr);
        if(!bench){
            if(g.mode==1&&!g.driving)g.p.yaw+=(k[SDL_SCANCODE_RIGHT]-k[SDL_SCANCODE_LEFT])*dt*2;
            while(dt>0){
                float step=std::min(dt,1.f/120);
                g.tick(step,k[SDL_SCANCODE_W]-k[SDL_SCANCODE_S],k[SDL_SCANCODE_D]-k[SDL_SCANCODE_A],k[SDL_SCANCODE_LSHIFT]);
                dt-=step;
            }
            if(lastMode!=g.mode){lastMode=g.mode;SDL_SetRelativeMouseMode(g.mode==1?SDL_TRUE:SDL_FALSE);}
        }else if(frames>=1){
            g.mode=1;g.tick(1.f/60,1,0,true);
        }
        int width,height;SDL_GL_GetDrawableSize(w,&width,&height);glViewport(0,0,width,height);
        if(bench&&frames==191){g=Game{};g.roam=true;g.travel();}
        if(bench&&frames==192)g.mode=6;
        if(bench&&frames==193){g.mode=1;g.p.z=167;}
        if(bench&&frames==194){g=Game{};g.stage=6;g.mode=3;}
        if(bench&&frames>=195&&frames<=196)g.mode=frames-191;
        if(bench&&frames==197){g=Game{};g.mode=1;g.p={1,8,.35};}
        if(bench&&frames==198){g=Game{};g.mode=1;g.p={-3,-11,-.37};}
        if(bench&&frames==199){g=Game{};g.mode=1;g.p={0,-83};}
        draw(g,high,fps,t);
        if(bench){
            glFinish();
            if(frames==0||frames==45||frames>=191){
                auto surf=SDL_CreateRGBSurfaceWithFormat(0,width,height,24,SDL_PIXELFORMAT_RGB24);
                glReadPixels(0,0,width,height,GL_RGB,GL_UNSIGNED_BYTE,surf->pixels);
                std::string path=".build/"+std::to_string(frames)+".bmp";
                SDL_SaveBMP(surf,path.c_str());SDL_FreeSurface(surf);
            }
            if(glGetError()!=GL_NO_ERROR)return 2;
            if(frames>10&&frames!=45&&frames<=190)times.push_back(now()-current);
            if(frames>=199)run=false;
        }
        SDL_GL_SwapWindow(w);frames++;
        if(!bench&&current-stamp>1){fps=round(frames/(current-stamp));stamp=current;frames=0;}
        if(!bench&&now()-current<.005)SDL_Delay(4);
    }
    if(bench){
        double total=0;for(auto v:times)total+=v;
        std::sort(times.begin(),times.end());
        printf("%s render %.1f FPS, p95 %.2f ms\n",high?"Plus":"Lite",times.size()/total,1000*times[times.size()*95/100]);
    }
    SDL_Quit();
}

#define GL_GLEXT_PROTOTYPES
#include <SDL.h>
#include <GL/glu.h>
#include <cstdio>
#include <string>
#include <vector>
#include "city.hpp"
#include "models.hpp"
#include "world.hpp"

#include "light.hpp"
#include "props.hpp"

struct Goal { float x,z; int hero; };
extern "C" Goal goal(size_t);
extern "C" size_t advance(size_t,float,float,bool);
constexpr float deg=57.29578f;
#include "game.hpp"
#include "ragdoll.hpp"
#include "case.hpp"
BodyFX body;
Episode episode;
#include "practice.hpp"
Practice practice;
#include "hud.hpp"
#include "shift.hpp"
#include "shift_view.hpp"
Shift shift;
#include "bridge.hpp"
void screen();
#include "nightshift.hpp"
struct View {
    bool hidden=false,lights=false,back=false,blue=false;
    int camera=0,previous=0;
    float lift=0,orbit=0;
} look;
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
void place(Pose q,bool autoModel,int id,float phase=0,float amount=0,const Game* active=nullptr){
    glPushMatrix();glTranslatef(q.x,.04,q.z);glRotatef(-deg*q.yaw,0,1,0);
    glColor4ub(31,20,51,110);
    glBegin(GL_TRIANGLE_FAN);
    for(int i=0;i<=32;i++)glVertex3f((autoModel?1.37:.55)*cosf(i*.19635),.014,(autoModel?2.48:.37)*sinf(i*.19635));
    glEnd();
    if(active && autoModel && (active->driving||active->variant||night.lid>0||night.door>0||night.blink>0)){
        car(id,active->wheel,active->steering,active->pitch,active->roll,night.lid,night.door,night.brake,night.blink>0&&fmodf(night.blink,.55f)>.24f,active->variant);
    }else if(autoModel){
        static GLuint bodies[3]={};
        if(!bodies[id]){
            bodies[id]=glGenLists(1);
            glNewList(bodies[id],GL_COMPILE);car(id);glEndList();
        }
        glCallList(bodies[id]);
    }else {
        if(active)glTranslatef(0,active->height,0);
        // Cache 48 phases for the active walker, plus standing and crouched idle poses.
        static GLuint poses[3][5][49]{};

        int bent=active&&active->crouching;

        bool sprint=active&&!bent&&hypotf(active->walkX,active->walkZ)>5;
        int frame=amount<.2f?48:(int(roundf(phase*48/6.2831853f))%48+48)%48;
        GLuint &slot=poses[id][sprint?4:bent+(active?2:0)][frame];
        if(!slot){
            slot=glGenLists(1);glNewList(slot,GL_COMPILE);
            if(active)person(id,frame*6.2831853f/48,frame==48?0:sprint?1.32f:1.f,bent,-1);
            else person(id,frame*6.2831853f/48,frame==48?0:sprint?1.32f:1.f,bent);
            glEndList();
        }
        glCallList(slot);
        if(active)body.drawExtras(*active,id);
    }
    glPopMatrix();
}
#include "interior.hpp"
void draw(Game &g,bool high,int fps,float t){
    if(interior.inside()){interior.draw(t,high);return;}
    bool dock=g.mode==15;
    auto p=dock?Pose{0,0}:g.p;
    Goal a=goal(g.stage);
    if(g.roam)a.hero=g.stage;
    if(episode.active())a=episode.target(g);
    bool title=g.mode==0;
    bool gallery=g.mode==8;
    if(gallery)p={0,10,3.14159265f};
    bool fpsView=practice.armed&&g.mode!=8;
    float yaw=gallery?p.yaw:p.yaw+(look.back&&!fpsView?3.14159265f:0);

    float d=gallery?4.75f:(g.driving?7.2f:4.1f)*(look.camera==0?1.f:look.camera==1?.59f:1.55f);
    float sx=sinf(yaw),cz=cosf(yaw);
    if(!title&&!gallery)for(float r=.6f;r<=d+.19f;r+=.2f){
        if(g.solid(p.x-r*sx,p.z+r*cz)){d=std::max(.45f,r-.22f);break;}
    }
    auto environment=[&](bool shadows=false){
        if(dock){dockScene();return;}
        if(g.roam){germany::draw(p.x,p.z,high);return;}
        // Preserve the deterministic block sequence. Cull blocks entirely behind the camera.
        static GLuint base[2]={};
        GLuint &first=base[high];
        if(!first){
            first=glGenLists(37);
            fallen_port::Port port{high};
            int n=0;
            for(int i=-80;i<=80;i+=32)for(int j=-80;j<=80;j+=32){
                glNewList(first+1+n++,GL_COMPILE);glBegin(GL_TRIANGLES);
                port.x=i;port.z=j;port.block();glEnd();glEndList();
            }
            // The port fits in the final list by appending it to the base geometry.
            port.x=port.z=0;port.side=0;
            glNewList(first,GL_COMPILE);glBegin(GL_TRIANGLES);
            port.roads(-1,false);port.harbour();glEnd();glEndList();
        }
        int n=0;
        for(int i=-80;i<=80;i+=32)for(int j=-80;j<=80;j+=32){
            ++n;
            float dx=i-p.x,dz=j-p.z;
            float forward=dx*sx-dz*cz+d,across=fabs(dx*cz+dz*sx);
            if(!title&&!shadows&&(forward< -17||across>std::max(0.f,forward)*1.23f+27))continue;
            glCallList(first+n);
        }
        glCallList(first);
    };
    auto actors=[&](evening::Sun *lighting=nullptr){
        if(dock){dockMotion(shift,t);return;}
        if(gallery){
            for(int j=0;j<3;j++)place({(j-1)*1.48f,10,-look.orbit},false,j);
            return;
        }
        if(practice.yard){practice.targets();return;}
        if(lighting)lighting->paint(true);
        place(g.vehicle,true,a.hero,0,0,&g);
        if(lighting)lighting->paint(false);
        if(body.fallen)body.draw(a.hero);
        else if(!g.driving&&!fpsView)place(p,false,a.hero,g.phase,g.amount,&g);
        if(g.stage==6){place({-1.3,-95,2.1},false,0);place({1.3,-95,-2.1},false,1);}
    };
    static evening::Sun sun;
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glDisable(GL_TEXTURE_2D);
    bool skyReady=sun.prepare(high);
    if(!skyReady)sky(yaw);
    sun.project(p.x,p.z,high,dock?2:int(g.roam),[&](){
        environment(true);
        if(!dock)quay::street(p.x,p.z,high,g.roam);
    },actors);

    glEnable(GL_DEPTH_TEST);
    float fov=gallery?38:fpsView?(66-29*practice.aim):55+std::min(10.f,fabsf(g.speed)*.23f);
    glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(fov,16./9,.085,320);
    glMatrixMode(GL_MODELVIEW);glLoadIdentity();
    if(dock)gluLookAt(2.1*sin(t*.17),7.4,15.8,0,4.05,0,0,1,0);
    else if(title)gluLookAt(-6,11,26,10,3,-12,0,1,0);
    else if(fpsView){
        float y=practice.eye(g);
        gluLookAt(p.x,y,p.z,p.x+sx,y+tanf(practice.pitch),p.z-cz,0,1,0);
    }
    else if(gallery)gluLookAt(p.x-d*sx,1.18,p.z+d*cz,p.x,.84,p.z,0,1,0);
    else {
        float up=body.fallen?-.83f*(1-body.rise):g.height*.68f-(g.crouching?.38f:0);
        float lift=std::max(look.lift,-.21f);
        float tilt=std::max(0.f,-look.lift-.21f);
        // Blend to a rear three-quarter inspection when the hatch opens.
        float a=night.lid,cs=cosf(g.vehicle.yaw),sn=sinf(g.vehicle.yaw);
        float cx=g.vehicle.x-2.32f*cs-3.32f*sn,czRear=g.vehicle.z-2.32f*sn+3.32f*cs;
        if(g.solid(cx,czRear)||g.driving||body.fallen)a=0;
        auto mix=[&](float x,float y){return x+(y-x)*a;};
        gluLookAt(mix(p.x-d*sx,cx),mix(std::max(.35f,1.51f+d*(.26f+lift)+up-tilt*2),1.96f),mix(p.z+d*cz,czRear),
                  mix(p.x+sx*2,g.vehicle.x-1.6f*sn),mix(1.12f+up+tilt*(d+2),.84f),mix(p.z-cz*2,g.vehicle.z+1.6f*cs),0,1,0);
    }
    GLfloat viewMatrix[16];glGetFloatv(GL_MODELVIEW_MATRIX,viewMatrix);
    sun.skyPitch=asinf(std::clamp(-viewMatrix[6],-1.f,1.f));
    sun.skyScale=tanf(fov*.5f/deg);
    yaw=atan2f(-viewMatrix[2],viewMatrix[10]);
    GLfloat fog[]={1,.74,.57,1};
    glEnable(GL_FOG);glFogi(GL_FOG_MODE,GL_LINEAR);glFogfv(GL_FOG_COLOR,fog);
    glFogf(GL_FOG_START,high?26:14);glFogf(GL_FOG_END,high?200:136);
    sun.start(high,look.blue,look.lights,g.driving?p.x:g.vehicle.x,g.driving?p.z:g.vehicle.z,g.vehicle.yaw);
    if(sun.shader){
        glUniform1f(glGetUniformLocation(sun.shader,"tide"),t);
        glUniform1f(glGetUniformLocation(sun.shader,"searchX"),dock&&shift.phase==Shift::Escape?shift.beam():1000.f);
    }
    environment();
    if(!dock)quay::street(p.x,p.z,high,g.roam);
    sun.subject(true);
    actors(&sun);
    sun.stop();
    if(g.mode==1&&!practice.yard&&(!g.roam||episode.active())&&!look.hidden){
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
    if(skyReady)sun.pass(high?sun.clouds:sun.cheap,sun.noise,yaw,look.blue,t,true);
    if(fpsView){practice.effects(g);practice.hands(g);}
    sun.finish(high,look.blue);
    screen();
    if(dock){dockHud(shift,t);return;}
    if(g.mode==1&&look.hidden)return;
    if(g.mode!=13&&g.mode!=14)hud(g.mode,g.stage,p.x,p.z,p.yaw,a.x,a.z,g.driving,g.near(),high,fps,g.speed,t,g.roam,g.selection);
    night.overlay(g,t);
    if(g.mode==1&&!practice.yard&&!look.hidden){
        using namespace fallen_hud;
        static Font hints;
        if(g.roam&&!episode.active()&&germany::town(roundf(p.x/256),roundf(p.z/256))>=16){
            rect(473,103,333,42,ink,.94f);hints.text(492,131,18,"N    Start night shift at this port",orange);
        }
        int door=interior.entrance(g);
        if(door>=0){
            rect(442,489,395,42,ink,.93f);
            hints.text(469,517,17,door?"I    Enter radio workshop":"I    Enter the dock flat",orange,0);
        }
        if(g.roam&&!episode.active()&&g.driving){
            rect(493,34,398,41,ink,.86f);
            hints.text(513,61,16,g.variant==0?"MISTRAL    /    K   Change car at rest":g.variant==1?"FJORD    /    K   Change car at rest":"VIOLET    /    K   Change car at rest",ivory,0);
        }
    }
}
int main(int argc,char**argv){
    bool bench=false,high=false,fastDisplay=false,fullscreen=false,displayTest=false;
    for(int i=1;i<argc;i++){
        std::string arg=argv[i];displayTest|=arg=="--test-display";fullscreen|=arg=="--fullscreen"||displayTest;fastDisplay|=arg=="--fast-display";bench|=arg=="--benchmark";high|=arg=="--plus";if(arg=="--bridge")bridge.start();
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
        if(!sites::assets.good)return 4;
        for(int sold=0;sold<2;sold++){
            Episode c;c.start(test,sold);
            for(int k=0;k<8;k++){
                if(c.beat!=k||test.driving||test.selection!=(k<4?15:3))return 5;
                Goal t=c.target(test);
                if(!test.footSpace(t.x,t.z))return 6;
                test.p={t.x,t.z};c.inspect(test);
                if(k<7){if(test.mode!=12)return 10;c.advance(test);}
            }
            if(test.mode!=9)return 7;
        }
        test=Game{};test.roam=true;test.travel();Episode race;race.trial(test);
        for(int k=0;k<6;k++){
            auto t=race.target(test);test.p={t.x,t.z};race.tick(test,1);
        }
        if(race.race()||race.record!=6)return 8;
        puts("Prolog, beide Zweige, 18 Routen, Blender-Import und 6 Tore geprüft");return 0;
    }
    if(SDL_Init(SDL_INIT_VIDEO)){puts(SDL_GetError());return 1;}
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
    int center=SDL_WINDOWPOS_CENTERED;
    if(fastDisplay){
        int best=0,hz=0;
        for(int i=0;i<SDL_GetNumVideoDisplays();++i){
            SDL_DisplayMode m{};
            if(SDL_GetCurrentDisplayMode(i,&m)==0 && m.refresh_rate>hz){
                best=i;hz=m.refresh_rate;
            }
        }
        center=SDL_WINDOWPOS_CENTERED_DISPLAY(best);
        printf("Selected display %d (%d Hz) via %s\n",best,hz,SDL_GetCurrentVideoDriver());
    }
    SDL_Window *w=SDL_CreateWindow("The Fallen | Zero Cargo",center,center,
        high?1280:864,high?720:486,SDL_WINDOW_OPENGL|((bench||bridge.active)?SDL_WINDOW_HIDDEN:0));
    if(w&&fullscreen&&!bench&&!bridge.active&&SDL_SetWindowFullscreen(w,SDL_WINDOW_FULLSCREEN_DESKTOP)!=0)
        fprintf(stderr,"Fullscreen unavailable: %s\n",SDL_GetError());
    if(!w||!SDL_GL_CreateContext(w)){puts(SDL_GetError());return 1;}
    printf("GPU %s\n",glGetString(GL_RENDERER));
    if(displayTest){
        bool full=SDL_GetWindowFlags(w)&SDL_WINDOW_FULLSCREEN;
        bool windowed=SDL_SetWindowFullscreen(w,0)==0&&!(SDL_GetWindowFlags(w)&SDL_WINDOW_FULLSCREEN);
        printf("SDL fullscreen %d, windowed %d\n",full,windowed);
        SDL_GL_DeleteContext(SDL_GL_GetCurrentContext());
        SDL_DestroyWindow(w);SDL_Quit();
        return full&&windowed?0:1;
    }
    if(!loadRoomMaps()){fputs("The Fallen 0.10 requires the private game data pack.\n",stderr);return 9;}
    SDL_GL_SetSwapInterval(bench||bridge.active?0:1);
    if(!bench)night.load();
    glNormal3f(0,0,0);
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
        if(bridge.active){
            if(!bridge.next())break;
            t=bridge.frame/24.f;dt=1.f/24;
        }
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type==SDL_QUIT)run=false;
            if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_F11){
                if(!e.key.repeat&&!bridge.active){
                    bool full=SDL_GetWindowFlags(w)&SDL_WINDOW_FULLSCREEN;
                    if(SDL_SetWindowFullscreen(w,full?0:SDL_WINDOW_FULLSCREEN_DESKTOP)!=0)
                        fprintf(stderr,"Fullscreen switch failed: %s\n",SDL_GetError());
                }
                continue;
            }
            if(interior.inside()){
                if(e.type==SDL_MOUSEMOTION){
                    interior.yaw+=e.motion.xrel*.003f;
                    interior.pitch=std::clamp(interior.pitch-e.motion.yrel*.0025f,-1.28f,1.28f);
                }
                if(e.type==SDL_KEYDOWN&&!e.key.repeat){
                    auto key=e.key.keysym.sym;
                    if(key==SDLK_i||key==SDLK_ESCAPE)interior.kind=-1;
                    if(key==SDLK_x)interior.listen();
                    if(key==SDLK_F6)night.toggle();
                    if(key==SDLK_F3)look.hidden=!look.hidden;
                }
                continue;
            }
            if(e.type==SDL_MOUSEBUTTONDOWN&&g.mode==1&&practice.armed&&e.button.button==SDL_BUTTON_LEFT)practice.pressed=true;
            if(e.type==SDL_MOUSEMOTION&&g.mode==1&&practice.armed){
                float scale=practice.zoom?.0011f:.0025f;
                g.p.yaw+=e.motion.xrel*scale;
                practice.pitch=std::clamp(practice.pitch-e.motion.yrel*scale,-1.34f,1.34f);
                continue;
            }
            if(e.type==SDL_MOUSEMOTION&&g.mode==1){
                if(!g.driving)g.p.yaw+=e.motion.xrel*.003f;
                look.lift=std::clamp(look.lift+e.motion.yrel*.0018f,-.65f,.54f);
            }
            if(e.type!=SDL_KEYDOWN||e.key.repeat)continue;
            auto key=e.key.keysym.sym;
            if(key==SDLK_F6){night.toggle();continue;}
            if((g.mode==13||g.mode==14)&&key!=SDLK_F2){
                if(key==SDLK_RETURN){
                    if(g.mode==13){g.mode=14;night.found=2;}
                    else{g.mode=1;night.opened=false;}
                }else if(key==SDLK_ESCAPE)g.mode=1;
                continue;
            }
            if(bridge.active&&key==SDLK_F2)continue;
            if(key==SDLK_n && (!g.mode || (g.mode==1&&g.roam&&!episode.active()&&
               germany::town(roundf(g.p.x/256),roundf(g.p.z/256))>=16))){
                int town=germany::town(roundf(g.p.x/256),roundf(g.p.z/256));
                shift.start(town==17);practice.close();body=BodyFX{};look=View{};
                night.reset();g=Game{};g.mode=15;continue;
            }
            if(g.mode==15){
                if(key==SDLK_ESCAPE){g=Game{};continue;}
                if(key==SDLK_r){shift.start(shift.east);continue;}
                if(shift.phase==Shift::Intercept){
                    shift.channel=(shift.channel+10+(key==SDLK_d)-(key==SDLK_a))%10;
                    shift.gain=std::clamp(shift.gain+(key==SDLK_w)-(key==SDLK_s),0,4);
                }
                if(key==SDLK_SPACE)shift.action();
                else if(shift.phase==Shift::Decide&&(key==SDLK_1||key==SDLK_2))
                    shift.phase=key==SDLK_1?Shift::Published:Shift::Sheltered;
                else if((shift.phase==Shift::Published||shift.phase==Shift::Sheltered||shift.phase==Shift::Lost)&&key==SDLK_RETURN)shift.start(!shift.east);
                continue;
            }
            if(key==SDLK_F4){look.blue=!look.blue;continue;}
            if(key==SDLK_F2){high=!high;SDL_SetWindowSize(w,high?1280:864,high?720:486);continue;}
            if(g.mode==7||g.mode==8){
                if(key==SDLK_ESCAPE||key==SDLK_RETURN||key==SDLK_F1||key==SDLK_g)g.mode=look.previous;
                continue;
            }
            if(key==SDLK_F1||(key==SDLK_g&&!g.mode)){
                look.previous=g.mode;look.orbit=0;g.mode=key==SDLK_g?8:7;continue;
            }
            if(!g.mode&&key==SDLK_p){look=View{};body=BodyFX{};episode=Episode{};practice.start(g);continue;}
            if(g.mode==1){
                if(key==SDLK_q&&!practice.yard&&!g.driving&&!body.fallen){
                    practice.armed=!practice.armed;practice.pitch=0;practice.pressed=false;continue;
                }
                if(key>=SDLK_4&&key<=SDLK_8&&!g.driving&&!body.fallen){
                    practice.armed=true;practice.r.select(key-SDLK_4+1);continue;
                }
                if(practice.armed&&key==SDLK_r){practice.r.reload();continue;}
                if(practice.yard){
                    if(key==SDLK_t)practice.r.start();
                    if(key==SDLK_p)practice.r.reset();
                    if(key==SDLK_F3)look.hidden=!look.hidden;
                    if(key!=SDLK_ESCAPE)continue;
                }
            }
            if((g.mode==0&&key==SDLK_b)||((g.mode==4||g.mode==5)&&key==SDLK_RETURN)){
                body=BodyFX{};episode.start(g,g.mode==5);continue;
            }
            if(g.mode==12){
                if(key==SDLK_RETURN||key==SDLK_x)episode.advance(g);
                continue;
            }
            if(g.mode==9){
                if(key==SDLK_1||key==SDLK_2)g.mode=key==SDLK_1?10:11;
                continue;
            }
            if(g.mode==10||g.mode==11){
                if(key==SDLK_RETURN||key==SDLK_ESCAPE){
                    episode=Episode{};g.mode=1;g.roam=true;
                }
                continue;
            }
            if(g.mode==1){
                if(key==SDLK_x&&!body.fallen)night.interact(g);
                if(key==SDLK_j)night.use(g);
                if(key==SDLK_g&&!g.driving&&!body.fallen)body.dive(g);
                if(key==SDLK_i&&interior.entrance(g)>=0){g.stop();interior.enter(interior.entrance(g));continue;}
                if(key==SDLK_k&&g.roam&&g.driving&&!episode.active()&&hypotf(g.speed,g.lateral)<.6f){
                    g.stop();g.variant=(g.variant+1)%3;night.blink=1.2f;
                }
                if(key==SDLK_t&&!body.fallen)episode.trial(g);
                if(key==SDLK_z&&!g.driving)body.trigger(g);
                if(key==SDLK_SPACE&&!body.fallen&&!g.driving)g.jump();
                if(key==SDLK_v)look.camera=(look.camera+1)%3;
                if(key==SDLK_l)look.lights=!look.lights;
                if(key==SDLK_F3)look.hidden=!look.hidden;
                if(key==SDLK_HOME)look.lift=0;
            }
            if(g.mode==2&&key==SDLK_h){interior=Interior{};night.reset();practice.close();g=Game{};look=View{};episode=Episode{};body=BodyFX{};continue;}
            switch(key){
                case SDLK_f: if(!g.mode){g.roam=true;g.travel();}break;
                case SDLK_m: if(!episode.active()&&!body.fallen&&g.roam&&(g.mode==1||g.mode==6))g.mode=g.mode==1?6:1;break;
                case SDLK_LEFT: case SDLK_RIGHT:
                    if(g.mode==6)g.selection=(g.selection+(e.key.keysym.sym==SDLK_LEFT?germany::count-1:1))%germany::count;
                    break;
                case SDLK_ESCAPE: if(g.mode==6){g.mode=1;break;} if(!g.mode)run=false;else if(g.mode<3)g.mode=3-g.mode;break;
                case SDLK_q: if(g.mode!=1)run=false;break;
                case SDLK_RETURN: if(g.mode==6){g.travel();break;}if(g.mode>=4)g=Game{};if(g.mode!=3)g.mode=1;break;
                case SDLK_e:
                    if(g.mode==1&&!body.fallen){
                        bool was=g.driving;g.enter();
                        if(was!=g.driving){night.entry=1;night.opened=false;night.blink=1.15f;}
                    }
                    break;
                case SDLK_r: interior=Interior{};night.reset();practice.close();body=BodyFX{};episode=Episode{};g=Game{};g.mode=1;break;
                case SDLK_1: case SDLK_2: case SDLK_3:{
                    int id=e.key.keysym.sym-SDLK_1;
                    if(g.roam&&!episode.active()&&!body.fallen&&g.mode==1)g.stage=id;
                    else if(g.mode==3&&id<2)g.mode=4+id;
                    break;
                }

            }
        }
        auto k=bridge.active?bridge.keys.data():SDL_GetKeyboardState(nullptr);
        float elapsed=dt;
        if(g.mode==15)shift.tick(dt,k[SDL_SCANCODE_D]-k[SDL_SCANCODE_A]);
        if(interior.inside())interior.update(k,dt);
        else if(!bench){
            look.back=g.mode==1&&k[SDL_SCANCODE_C];
            if(g.mode==8)look.orbit+=(k[SDL_SCANCODE_RIGHT]-k[SDL_SCANCODE_LEFT])*dt*1.7f;
            g.handbrake=g.driving&&k[SDL_SCANCODE_SPACE];
            g.crouching=!g.driving&&(k[SDL_SCANCODE_LCTRL]||k[SDL_SCANCODE_RCTRL]);
            if(g.mode==1&&!g.driving)g.p.yaw+=(k[SDL_SCANCODE_RIGHT]-k[SDL_SCANCODE_LEFT])*dt*2;
            if(g.mode==1){
                if(g.driving||body.fallen)practice.armed=false;
                int before=practice.r.shots;
                practice.tick(g,dt,bridge.active?bridge.buttons:-1);
                if(practice.r.shots>before)bridge.cue(30+practice.r.weapon);
                night.brake=g.driving&&(k[SDL_SCANCODE_S]||g.handbrake);
                episode.tick(g,dt);
            }
            while(dt>0&&!practice.yard){
                float step=std::min(dt,1.f/120);
                if(!body.fallen)g.tick(step,(k[SDL_SCANCODE_W]||k[SDL_SCANCODE_UP])-(k[SDL_SCANCODE_S]||k[SDL_SCANCODE_DOWN]),
                       (k[SDL_SCANCODE_D]||(g.driving&&k[SDL_SCANCODE_RIGHT]))-(k[SDL_SCANCODE_A]||(g.driving&&k[SDL_SCANCODE_LEFT])),
                       k[SDL_SCANCODE_LSHIFT]||k[SDL_SCANCODE_RSHIFT]);
                if(g.mode==1)body.tick(g,step);
                if(body.fallen||g.driving||g.mode==3)practice.armed=false;
                dt-=step;
            }
            night.tick(g,elapsed);
            if(!bridge.active&&lastMode!=g.mode){lastMode=g.mode;SDL_SetRelativeMouseMode(g.mode==1?SDL_TRUE:SDL_FALSE);}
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
        if(bench&&frames==200){g=Game{};g.mode=8;}
        if(bench&&frames==201){g.mode=7;}
        if(bench&&frames==202){g.mode=1;look.blue=true;look.lights=true;}
        if(bench&&frames==204){g=Game{};g.roam=true;g.travel();g.p.z=820;g.vehicle=g.p;}
        if(bench&&frames==205){g=Game{};g.mode=1;g.crouching=true;}
        if(bench&&frames==206){g=Game{};g.roam=true;g.travel();g.steering=.46f;g.roll=.055f;g.pitch=.04f;g.wheel=.4f;}
        if(bench&&frames==203){g=Game{};g.roam=true;g.selection=8;g.travel();look.blue=false;}
        if(bench&&frames==207){episode.start(g,false);episode.beat=1;g.p={-10240,6401,-.76};look.lift=-.43f;}
        if(bench&&frames==208){episode.beat=5;g.selection=3;g.travel();g.enter();g.stage=2;g.p={25600,19200,-.78};look.lift=-.55f;look.blue=true;}
        if(bench&&frames==209){episode=Episode{};g=Game{};g.mode=1;look=View{};g.walkX=3.5f;body.trigger(g);
            for(int i=0;i<190;i++)body.tick(g,1.f/120);
            g.p.yaw=1.25f;}
        if(bench&&frames==210){body=BodyFX{};g=Game{};g.roam=true;g.travel();episode.trial(g);}
        if(bench&&frames==211){episode=Episode{};g.mode=9;}
        if(bench&&frames==212){episode.start(g,false);episode.beat=2;g.mode=12;}
        if(bench&&frames>=213){
            look=View{};episode=Episode{};practice.start(g);
            practice.r.select(frames-212);
            if(frames==214){practice.r.start();practice.r.fire(0,1.59,3,0,0,-1);}
        }
        if(bridge.active&&bridge.count>1&&!bridge.video.is_open()){--bridge.count;++bridge.frame;continue;}
        draw(g,high,fps,t);
        if(bridge.active)bridge.finish(width,height,g,night.lid,interior.kind,interior.clues);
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
            if(frames>=215)run=false;
        }
        SDL_GL_SwapWindow(w);frames++;
        if(!bench&&!bridge.active&&current-stamp>1){fps=round(frames/(current-stamp));stamp=current;frames=0;}
        if(!bench&&!bridge.active&&now()-current<.005)SDL_Delay(4);
    }
    if(bench){
        double total=0;for(auto v:times)total+=v;
        std::sort(times.begin(),times.end());
        printf("%s render %.1f FPS, p95 %.2f ms\n",high?"Plus":"Lite",times.size()/total,1000*times[times.size()*95/100]);
    }
    if(practice.sound)SDL_CloseAudioDevice(practice.sound);
    night.release();
    SDL_Quit();
}

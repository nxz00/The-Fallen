#pragma once
#include "rooms.hpp"
struct Interior {
    int kind=-1, clues=0;
    float x=0,z=4,yaw=0,pitch=0,phase=0,message=0;
    bool inside()const{return kind>=0;}
    bool radio()const{return hypotf(x,z+4)<1.9f;}
    int entrance(const Game&g)const{
        if(g.mode!=1||g.driving||body.fallen||practice.yard||episode.race()||g.height>0)return -1;
        float u=g.roam?remainderf(g.p.x,256):g.p.x;
        float v=g.roam?remainderf(g.p.z,256):g.p.z;
        if(g.roam&&germany::town(roundf(g.p.x/256),roundf(g.p.z/256))<0)return -1;
        if(hypotf(fabsf(u)-6.9f,v-12)>2.35f)return -1;
        return u<0?0:1;
    }
    void enter(int k){
        kind=k;x=pitch=yaw=phase=message=0;z=4;practice.armed=false;night.opened=false;
    }
    void listen(){
        if(!radio())return;
        clues|=1<<kind;message=6;
        night.speak(kind==0?21:14);
    }
    void update(const Uint8 *keys,float dt){
        message=std::max(0.f,message-dt);
        yaw+=dt*1.9f*(keys[SDL_SCANCODE_RIGHT]-keys[SDL_SCANCODE_LEFT]);
        float f=keys[SDL_SCANCODE_W]-keys[SDL_SCANCODE_S],r=keys[SDL_SCANCODE_D]-keys[SDL_SCANCODE_A];
        float d=2.7f*dt/std::max(1.f,hypotf(f,r));
        float dx=(sinf(yaw)*f+cosf(yaw)*r)*d,dz=(-cosf(yaw)*f+sinf(yaw)*r)*d;
        if(!rooms::blocked(x+dx,z,kind))x+=dx;
        if(!rooms::blocked(x,z+dz,kind))z+=dz;
        phase+=hypotf(dx,dz)*3.3f;
    }
    static GLuint fixture(){
        static bool tried=false;static GLuint program=0;
        if(tried)return program;
        tried=true;
        if(!SDL_GL_GetProcAddress("glCreateShader"))return 0;
        evening::Sun compiler;
        GLuint vertex=compiler.compile(GL_VERTEX_SHADER,R"(#version 120
          varying vec3 pos;
          void main(){pos=gl_Vertex.xyz;gl_Position=ftransform();gl_FrontColor=gl_Color;})");
        GLuint fragment=compiler.compile(GL_FRAGMENT_SHADER,R"(#version 120
          varying vec3 pos;
          uniform float workshop;
          void main(){
            vec3 normal=normalize(cross(dFdx(pos),dFdy(pos)));
            vec3 base=gl_Color.rgb;
            float edge=min(5.-abs(pos.x),6.-abs(pos.z));
            float ao=mix(.55,1.,smoothstep(0.,.76,max(0.,edge)+max(0.,pos.y)));
            vec3 light=mix(vec3(.46,.395,.36),vec3(.31,.43,.48),workshop);
            for(int i=-1;i<=1;i++){
              vec3 delta=vec3(float(i)*3.65,2.88,i==0?-3.2:.66)-pos;
              float lambert=max(0.,dot(normal,normalize(delta)));
              light+=vec3(1.,.72,.43)*(.26+lambert)*3.3/(1.6+dot(delta,delta));
            }
            float side=exp(-.39*(5.-abs(pos.x)))*smoothstep(.0,.87,pos.y);
            light+=vec3(.27,.44,.67)*side;
            vec3 col=base*light*ao;
            if(base.r>.89&&base.g>.64)col+=base*.41;
            float detail=fract(sin(dot(floor(pos*380.),vec3(32.17,43.32,14.18)))*1257.);
            gl_FragColor=vec4(col+(.5-detail)*.025,1.);
          })");
        if(!vertex||!fragment)return 0;
        program=glCreateProgram();glAttachShader(program,vertex);glAttachShader(program,fragment);glLinkProgram(program);
        GLint ok;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok)program=0;
        return program;
    }
    void draw(float t,bool high){
        glClearColor(.15,.16,.17,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_FOG);
        glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(68,16./9,.05,30);
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();
        float eye=1.57f+.025f*sinf(phase);
        gluLookAt(x,eye,z,x+sinf(yaw),eye+tanf(pitch),z-cosf(yaw),0,1,0);
        auto light=high?fixture():0;
        if(light){glUseProgram(light);glUniform1f(glGetUniformLocation(light,"workshop"),kind);}
        rooms::draw(kind);
        if(light)glUseProgram(0);
        static GLuint photo=evening::Sun::material("Modelle/Hafenbild.png");
        if(photo){
            glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,photo);glColor3f(1,.93,.84);
            glBegin(GL_QUADS);
            glTexCoord2f(0,0);glVertex3f(-1.48,3.15,-5.945);
            glTexCoord2f(1,0);glVertex3f(1.48,3.15,-5.945);
            glTexCoord2f(1,1);glVertex3f(1.48,1.18,-5.945);
            glTexCoord2f(0,1);glVertex3f(-1.48,1.18,-5.945);glEnd();
            glBindTexture(GL_TEXTURE_2D,0);glDisable(GL_TEXTURE_2D);
        }
        screen();using namespace fallen_hud;
        if(look.hidden)return;
        static Font f;
        rect(35,32,418,89,ink,.91f);rect(35,32,4,89,orange);
        f.text(54,65,17,kind?"02   /   RADIO WORKSHOP":"01   /   THE DOCK FLAT",orange,1);
        f.text(54,100,16,clues==3?"Both recordings found. Follow Channel 09.":"Find the radio under the harbour print.",ivory,0);
        rect(795,32,448,45,ink,.87f);
        f.text(814,62,16,"WASD   Move      Mouse   Look      I   Leave",ivory,0);
        if(radio()||message>0){
            rect(172,585,936,80,ink,.93f);
            f.text(198,618,19,kind?"RELAY 09    /    Berlin":"CASSETTE    /    The lining",orange,0);
            f.text(198,648,17,message>0?(kind?"Anton: If you hear this, shut down the small transmitter in Berlin.":"Mara, if you found this, don't come looking for me. Check the lining of the bag."):"X    Play recording",ivory,0);
            for(int i=0;i<14;i++){
                float h=message>0?12+9*sinf(13*t+i*.72f):2;
                rect(959+8*i,617-h,5,h,orange);
            }
        }
    }
};
inline Interior interior;

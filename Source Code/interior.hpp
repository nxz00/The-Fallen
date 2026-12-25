#pragma once
#include "materials.hpp"
#include "rooms.hpp"
struct Interior {
    int kind=-1, clues=0;
    float x=0,z=4,yaw=0,pitch=0,phase=0,message=0,entryHint=0;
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
        kind=k;entryHint=4;x=pitch=yaw=phase=message=0;z=4;practice.armed=false;night.opened=false;
    }
    void listen(){
        if(!radio())return;
        clues|=1<<kind;message=6;
        night.speak(kind==0?21:14);
    }
    void update(const Uint8 *keys,float dt){
        message=std::max(0.f,message-dt);
        entryHint=std::max(0.f,entryHint-dt);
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
          varying vec3 pos; varying float surface;
          void main(){surface=gl_MultiTexCoord1.x;pos=gl_Vertex.xyz;gl_Position=ftransform();gl_FrontColor=gl_Color;})");
        GLuint fragment=compiler.compile(GL_FRAGMENT_SHADER,R"(#version 120
          varying vec3 pos; varying float surface;
          uniform vec3 camera; uniform float workshop; uniform sampler2D finish;
          void main(){
            vec3 normal=normalize(cross(dFdx(pos),dFdy(pos)));
            vec3 base=gl_Color.rgb;
            vec3 viewDir=normalize(camera-pos);
            float polish=0.;
            float shininess=18.;
            if(surface>.5){
                vec3 n=abs(normal);
                vec2 uv=n.y>.7?pos.xz:(n.x>.7?pos.zy:pos.xy);
                vec3 tex=texture2D(finish,uv*vec2(.62,.85)).rgb;
                base*=max(vec3(.24),1.+(tex-.805)*1.76);
                // Brushed steel, sealed floorboards and matte plaster reflect differently.
                float grain=dot(tex,vec3(.3,.6,.1));
                polish=(surface>2.5?.47:(surface<1.5?.23:.045))*(.4+.7*grain);
                shininess=surface>2.5?54.:24.;
                if(pos.y<.012&&normal.y>.95){
                    // Project sunset through the west casements, including their mullions.
                    vec2 pane=vec2(abs(pos.z+.28*(pos.x+5.))-2.6,.34*(pos.x+5.)-1.51);
                    float penumbra=.025+.018*(pos.x+5.);
                    float aperture=(1.-smoothstep(1.86-penumbra,1.86+penumbra,abs(pane.x)))*
                                   (1.-smoothstep(.49-penumbra,.49+penumbra,abs(pane.y)));
                    float bar=abs(mod(pane.x+.47,.94)-.47);
                    float frame=smoothstep(.0,.055+penumbra,min(bar,abs(pane.y)));
                    base+=base*vec3(.83,.48,.21)*aperture*(.18+.82*frame);
                }
            }
            float edge=min(5.-abs(pos.x),6.-abs(pos.z));
            float ao=mix(.55,1.,smoothstep(0.,.76,max(0.,edge)+max(0.,pos.y)));
            vec3 light=mix(vec3(.46,.395,.36),vec3(.31,.43,.48),workshop);
            for(int i=-1;i<=1;i++){
              vec3 delta=vec3(float(i)*3.65,2.88,i==0?-3.2:.66)-pos;
              float lambert=max(0.,dot(normal,normalize(delta)));
              vec3 halfway=normalize(viewDir+normalize(delta));
              float highlight=pow(max(0.,dot(normal,halfway)),shininess);
              light+=vec3(1.,.84,.62)*polish*highlight*lambert*9./(1.+dot(delta,delta));
              light+=vec3(1.,.72,.43)*(.26+lambert)*3.3/(1.6+dot(delta,delta));
            }
            float side=exp(-.39*(5.-abs(pos.x)))*smoothstep(.0,.87,pos.y);
            light+=vec3(.27,.44,.67)*side;
            vec3 lamp=vec3(.82,1.42,-4.22)-pos;
            vec3 wash=vec3(0.,3.21,-5.65)-pos;
            light+=vec3(1.,.63,.32)*(.35/(.25+dot(lamp,lamp))+.44/(.35+dot(wash,wash)));
            vec3 col=base*light*ao;
            if(base.r>.89&&base.g>.64)col+=base*.41;
            float detail=fract(sin(dot(floor(pos*380.),vec3(32.17,43.32,14.18)))*1257.);
            gl_FragColor=vec4(col+(.5-detail)*.025,gl_Color.a);
          })");
        if(!vertex||!fragment)return 0;
        program=glCreateProgram();glAttachShader(program,vertex);glAttachShader(program,fragment);glLinkProgram(program);
        GLint ok;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok)program=0;
        return program;
    }
    void draw(float /* time */,bool high){
        glClearColor(.15,.16,.17,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);glDisable(GL_TEXTURE_2D);glDisable(GL_FOG);
        glMatrixMode(GL_PROJECTION);glLoadIdentity();gluPerspective(68,16./9,.05,30);
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();
        float eye=1.57f+.025f*sinf(phase);
        gluLookAt(x,eye,z,x+sinf(yaw),eye+tanf(pitch),z-cosf(yaw),0,1,0);
        auto light=high?fixture():0;
        if(light){glUseProgram(light);glUniform3f(glGetUniformLocation(light,"camera"),x,eye,z);glUniform1f(glGetUniformLocation(light,"workshop"),kind);}
        glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
        rooms::draw(kind);
        roomMaterial(0);glDisable(GL_BLEND);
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
        screen();glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);using namespace fallen_hud;
        if(look.hidden)return;
        static Font f;
        if(message>0){
            // During playback leave the room unobstructed above the two-line caption.
            const char *line1=kind?"If you hear this, shut down":"Mara, if you found this, don't come looking for me.";
            const char *line2=kind?"the small transmitter in Berlin.":"Check the lining of the bag.";
            float size=27;
            float widest=std::max(f.width(size,line1),f.width(size,line2));
            if(widest>1100)size*=1100/widest;
            const float w1=f.width(size,line1), w2=f.width(size,line2);
            const float left=640-std::max(w1,w2)*.5f-26;
            rect(left,560,1280-2*left,122,0x080c11,.84f);
            const char *source=kind?"ANTON   /   RELAY 09":"MOTHER   /   CASSETTE";
            f.text(640-f.width(16,source)*.5f,588,16,source,orange);
            f.text(640-w1*.5f,626,size,line1);
            f.text(640-w2*.5f,661,size,line2);
            return;
        }
        const char *goal=clues==3?"Follow Channel 09.":(clues&(1<<kind))?"Find the other recording.":"Find the radio under the harbour print.";
        const char *room=kind?"02   /   RADIO WORKSHOP":"01   /   THE DOCK FLAT";
        const bool showRoom=entryHint>0;
        if(!radio()||showRoom){
            float width=std::max(f.width(18,goal),showRoom?f.width(15,room):0.f)+36;
            rect(36,32,width,showRoom?74:44,ink,.76f);
            rect(36,32,3,showRoom?74:44,orange);
            if(showRoom)f.text(54,58,15,room,orange);
            f.text(54,showRoom?89:61,18,goal);
        }
        const char *controls=showRoom?"WASD   Move     Mouse   Look     I   Leave":"I   Leave";
        float w=f.width(16,controls);
        rect(1212-w,32,w+32,40,ink,.68f);
        f.text(1228-w,58,16,controls);
        if(radio()){
            const char *prompt=(clues&(1<<kind))?"X    Replay recording":"X    Play recording";
            float half=f.width(20,prompt)*.5f;
            rect(620-half,621,2*half+40,48,ink,.81f);
            f.text(640-half,652,20,prompt,orange);
        }
    }
};
inline Interior interior;

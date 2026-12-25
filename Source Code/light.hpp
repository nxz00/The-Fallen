#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <GL/glu.h>
#include "atmosphere.hpp"
#include <png.h>
#include <vector>

// Compatibility GLSL, with the original fixed-function renderer as fallback.
namespace evening {
constexpr const char* vert=R"(#version 120
uniform mat4 view,light;
varying vec3 world,shadow,soft;

void main(){
    vec4 eye=gl_ModelViewMatrix*gl_Vertex;
    world=(eye.xyz-view[3].xyz)*mat3(view);
    shadow=(light*vec4(world,1.)).xyz*.5+.5;

    soft=(gl_NormalMatrix*gl_Normal)*mat3(view);
    gl_Position=gl_ProjectionMatrix*eye;
    gl_FrontColor=gl_Color;
})";
constexpr const char* frag=R"(#version 120
uniform sampler2DShadow depth;
uniform sampler2D grain,road,brick,skyMap;
uniform float scans,tide,searchX;
vec3 reflectSky(vec3 r){
    vec2 st=vec2(.565+atan(r.x,-r.z)*.159155,.51-asin(clamp(r.y,0.,1.))*.31831);
    return texture2D(skyMap,st,2.).rgb;
}
uniform float farClip;
uniform vec3 camera;
uniform float blue,actor,vehicle;
uniform vec4 lamps;
varying vec3 world,shadow,soft;

void main(){
    vec3 n=normalize(cross(dFdx(world),dFdy(world)));
    if(actor>.5 && dot(soft,soft)>.01)n=normalize(soft);
    vec3 sun=normalize(vec3(.26,.64,-1.));
    float nd=dot(n,sun);
    float edge=max(abs(shadow.x-.5),abs(shadow.y-.5));
    float light=shadow2D(depth,shadow-vec3(0.,0.,.00044)).r;
    if(edge<.49 && distance(camera,world)<36.){
        // Filter the solar penumbra at contact edges.
        for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
            light+=shadow2D(depth,shadow+vec3(float(i)*.0008,float(j)*.0008,-.00044)).r;
        light*=.2;
    }
    light=mix(light,1.,smoothstep(.425,.495,edge));
    vec3 c=gl_Color.rgb;
    vec3 v=normalize(camera-world);
    if(world.y<-.55 && world.y>-.62 && n.y>.95 && scans>.5){
        vec2 st=world.xz*vec2(.031,.14);
        vec2 ripple=texture2D(grain,st*.079+vec2(.009,-.016)*tide).rg-.5;
        ripple+=.42*(texture2D(grain,st*.19+vec2(-.017,.012)*tide).rg-.5);
        vec3 r=reflect(-v,normalize(vec3(.09*ripple.x,1.,.17*ripple.y)));
        float glimmer=pow(max(0.,dot(r,normalize(vec3(.12,.19,-1.)))),95.);
        c=mix(c,reflectSky(r),.22+.54*pow(1.-abs(v.y),3.))+vec3(1.,.55,.18)*glimmer;
    }
    float lit=light*max(nd,0.);
    vec3 hue=mix(vec3(.72,.79,.96),vec3(1.13,1.025,.94),min(1.,light*.38+lit));
    if(abs(world.y)<.006 && abs(n.y)>.94 && c.b>c.g){
        // Fine aggregate, oil-dark wheel tracks and broad highlights on damp asphalt.
        vec2 uv=world.xz;
        float g=texture2D(grain,uv*.17).r-.5;
        float wet=texture2D(grain,uv*.002).g;
        vec2 axis=abs(mod(uv+16.,32.)-16.);
        float lane=min(axis.x,axis.y);
        float tire=1.-smoothstep(.07,.46,abs(abs(lane-2.7)-.84));
        c=vec3(.245,.264,.321)+g*.094+wet*.065-tire*.035;
        if(scans>.5){
            float bed=texture2D(road,uv*.26).r;
            float stain=texture2D(road,uv*.038).r;
            float water=smoothstep(.47,.67,stain+.18*wet-.14*tire);
            vec3 reflected=reflectSky(reflect(-v,n)+vec3(0.,(bed-.5)*.084,0.));
            c=vec3(.195,.22,.254)*(.47+bed+stain*.37)-tire*.031;
            c=mix(c,reflected*(.44+.56*light),(.07+.61*water)*pow(1.-abs(v.y),2.));
        }
        float glint=pow(max(0.,dot(reflect(-v,n),sun)),9.);
        c+=vec3(1.,.62,.31)*light*glint*(.16+.42*wet+g*.16);
    }else if(world.y>3.1 && abs(n.y)<.1 && c.b>c.r*1.25 && c.b>.28){
        vec3 r=reflect(-v,n);
        c=mix(c,reflectSky(r)*vec3(.62,.72,.81),scans*(.38+.44*pow(1.-abs(dot(v,n)),3.)));
        c+=vec3(.08,.09,.11)*max(0.,r.y);
    }
    float z=1./gl_FragCoord.w;
    vec2 planar=vec2(dot(world.xz,abs(n.zx)),world.y);
    float speck=texture2D(grain,planar*.27).g-.5;
    if(actor<.5 && abs(n.y)<.06 && c.r>c.g*1.13 && world.y>.22 && z<48.){
        if(scans>.5){
            vec3 tile=texture2D(brick,planar*vec2(.42,-.42)).rgb;
            c=mix(c,c*(.31+tile*1.41),.92-.6*smoothstep(29.,48.,z));
        }else{
        // Staggered courses of weathered clinker brick with filtered mortar.
        vec2 st=planar*vec2(3.2,9.);
        st.x+=mod(floor(st.y),2.)*.5;
        vec2 seam=abs(fract(st)-.5);
        float mortar=smoothstep(.42,.485,max(seam.x-.03,seam.y));
        float patch=texture2D(grain,floor(st)/256.).b;
        c=mix(c*(.7+patch*.26),vec3(.59,.51,.435),mortar*.52*(1.-smoothstep(8.,34.,z)));
        }
    }
    if(actor<.5&&abs(n.y)>.9&&world.y>.08&&world.y<.12){
        vec2 slab=fract(world.xz*1.6);
        c*=.77+.13*smoothstep(.0,.034,min(slab.x,slab.y));
    }
    if(actor<.5 && c.g>c.b*1.17 && c.g>c.r*.93){
        vec2 leaf=world.xz+world.y*vec2(.51,.91);
        float clump=texture2D(grain,leaf*.016).b;
        float fleck=texture2D(grain,leaf*.08).r;
        c*=.43+.64*clump+.47*fleck;
        if(world.y<.01)c*=.9+.19*sin(leaf.x*6.);
    }
    float lum=dot(c,vec3(.25,.62,.13));
    c=mix(vec3(lum),c,mix(.64,.87,actor));
    c+=speck*mix(.047,.031,actor);
    vec3 col=c*mix(vec3(.48,.56,.67),vec3(1.19,1.005,.81),min(1.,light*.24+lit));
    float spec=pow(max(0.,dot(reflect(-v,n),sun)),28.);
    col+=vec3(1.,.74,.44)*(.105*lit+spec*light*.17);
    if(searchX<10.)col+=vec3(.92,.56,.14)*(1.-smoothstep(.77,1.22,length(world.xz-vec2(searchX,2.4))));
    col*=mix(vec3(1.),vec3(.39,.55,.81),blue);
    float glass=step(.24,c.b)*step(c.r*1.23,c.b)*step(abs(n.y),.52);
    col+=glass*vec3(.085,.109,.13)*max(.0,reflect(-v,n).y);
    if(actor>.5){
        float rim=pow(1.-clamp(dot(n,v),0.,1.),3.);
        col+=vec3(.13,.085,.044)*rim*light+c*.13;
    }
    if(vehicle>.5 && scans>.5){
        vec3 r=reflect(-v,n);
        float edgeLight=pow(1.-clamp(abs(dot(n,v)),0.,1.),4.);
        vec3 env=reflectSky(r)*mix(vec3(1.,.92,.8),vec3(.27,.39,.61),blue);
        float skyVisibility=smoothstep(-.14,.47,r.y);
        float gloss=smoothstep(.15,.43,lum);
        float window=step(c.r*1.25,c.b)*step(.1,c.b);
        col=mix(col,env,(.09+.47*edgeLight+.16*window)*skyVisibility*max(window,gloss));
        col+=vec3(1.,.86,.68)*pow(max(0.,dot(r,sun)),98.)*light*.49*gloss;
        if(c.r>.65 && c.g<.19)col+=vec3(.42,.033,.008);
    }
    if(c.r>.62 && c.r>c.b*1.35 && world.y>1.3 && actor<.5)
        col+=vec3(.41,.234,.088)*blue*smoothstep(.55,.9,lum);
    vec2 delta=world.xz-lamps.xy;
    float ahead=dot(delta,lamps.zw);
    if(ahead>1.7 && ahead<33.){
        float lateral=abs(dot(delta,vec2(lamps.w,-lamps.z)));
        float beam=1.-smoothstep(.05,.29,length(vec2(lateral-.63,world.y-.5))/ahead);
        col+=beam*vec3(.97,.88,.69)*(.2+c)*(1.-smoothstep(1.,31.,ahead));
    }
    float glow=pow(max(0.,dot(-v,normalize(vec3(.22,.15,-1.)))),12.);
    vec3 haze=mix(vec3(.67,.68,.67)+vec3(.39,.156,.014)*glow,vec3(.21,.298,.38),blue);
    float fog=1.-exp(-z*(.006+glow*.005+blue*.006));
    fog=max(fog,smoothstep(farClip*.48,farClip,z));
    gl_FragColor=vec4(mix(col,haze,fog),gl_Color.a);
})";
struct Sun {
    GLuint surfaces[3]={};
    static GLuint material(const char *file){
        png_image p{};p.version=PNG_IMAGE_VERSION;
        if(!png_image_begin_read_from_file(&p,file))return 0;
        if(p.width>4096||p.height>2048){png_image_free(&p);return 0;}
        p.format=PNG_FORMAT_RGB;
        std::vector<unsigned char> data(PNG_IMAGE_SIZE(p));
        if(!png_image_finish_read(&p,nullptr,data.data(),0,nullptr))return 0;
        GLuint id;glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);
        glPixelStorei(GL_UNPACK_ALIGNMENT,1);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,p.width,p.height,0,GL_RGB,GL_UNSIGNED_BYTE,data.data());
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        return id;
    }
    GLuint full=0,lite=0,shader=0,depth=0,noise=0,fbo=0,cache=0;
    float matrix[16]{};
    bool attempted=false;
    GLuint compile(GLenum type,const char* src){
        GLuint id=glCreateShader(type);
        glShaderSource(id,1,&src,nullptr);glCompileShader(id);
        GLint ok;glGetShaderiv(id,GL_COMPILE_STATUS,&ok);
        if(!ok){char msg[2048];glGetShaderInfoLog(id,sizeof msg,nullptr,msg);fprintf(stderr,"%s\n",msg);return 0;}
        return id;
    }
    void init(){
        if(attempted)return;
        attempted=true;
        if(!SDL_GL_GetProcAddress("glGenFramebuffers")||!SDL_GL_GetProcAddress("glCreateShader"))return;
        auto vs=compile(GL_VERTEX_SHADER,vert),fs=compile(GL_FRAGMENT_SHADER,frag);
        if(!vs||!fs)return;
        auto p=glCreateProgram();glAttachShader(p,vs);glAttachShader(p,fs);glLinkProgram(p);
        GLint ok;glGetProgramiv(p,GL_LINK_STATUS,&ok);if(!ok)return;
        surfaces[2]=material("Modelle/CC0/Himmel.png");
        glGenTextures(1,&noise);glBindTexture(GL_TEXTURE_2D,noise);
        unsigned char data[256*256*3];unsigned seed=1729;
        for(auto &b:data){seed=seed*1664525u+1013904223u;b=seed>>24;}
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,256,256,0,GL_RGB,GL_UNSIGNED_BYTE,data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        glGenTextures(1,&depth);glBindTexture(GL_TEXTURE_2D,depth);
        glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,1024,1024,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_R_TO_TEXTURE);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glGenFramebuffers(1,&fbo);glBindFramebuffer(GL_FRAMEBUFFER,fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,depth,0);
        glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
        if(glCheckFramebufferStatus(GL_FRAMEBUFFER)==GL_FRAMEBUFFER_COMPLETE)shader=p;
        if(SDL_GL_GetProcAddress("glBlitFramebuffer")){
            GLuint buffer;
            glGenRenderbuffers(1,&buffer);
            glBindRenderbuffer(GL_RENDERBUFFER,buffer);
            glRenderbufferStorage(GL_RENDERBUFFER,GL_DEPTH_COMPONENT24,1024,1024);
            glGenFramebuffers(1,&cache);glBindFramebuffer(GL_FRAMEBUFFER,cache);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_RENDERBUFFER,buffer);
            glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
            if(glCheckFramebufferStatus(GL_FRAMEBUFFER)!=GL_FRAMEBUFFER_COMPLETE)cache=0;
        }
        glBindFramebuffer(GL_FRAMEBUFFER,0);glBindTexture(GL_TEXTURE_2D,0);
        full=shader;
        if(full){
            auto low=compile(GL_FRAGMENT_SHADER,liteFragment);
            if(low){
                auto q=glCreateProgram();glAttachShader(q,vs);glAttachShader(q,low);glLinkProgram(q);
                glGetProgramiv(q,GL_LINK_STATUS,&ok);if(ok)lite=q;
            }
        }
        printf("Abendlicht: %s\n",shader?"aktiv":"Fallback");
    }
    template<class Scene,class Actors> void project(float x,float z,bool high,int roam,Scene render,Actors actors){
        init();if(!shader)return;
        // Retain static depth across frames. Plus composites moving silhouettes separately.
        int u=std::round(x/16),w=std::round(z/16);
        static int oldU=999,oldW=999;static bool oldHigh=false;static int oldRoam=-1;
        bool refresh=oldU!=u||oldW!=w||roam!=oldRoam||high!=oldHigh;
        if(!high&&!refresh)return;
        oldU=u;oldW=w;oldRoam=roam;oldHigh=high;
        x=u*16;z=w*16;
        GLint vp[4];glGetIntegerv(GL_VIEWPORT,vp);
        glBindFramebuffer(GL_FRAMEBUFFER,fbo);glViewport(0,0,1024,1024);
        glEnable(GL_DEPTH_TEST);
        glMatrixMode(GL_PROJECTION);glLoadIdentity();glOrtho(-42,42,-42,42,1,222);
        gluLookAt(x+23.4,57.6,z-90,x,0,z,0,1,0);
        glGetFloatv(GL_PROJECTION_MATRIX,matrix);
        glMatrixMode(GL_MODELVIEW);glLoadIdentity();
        glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(1.6f,2);
        if(refresh||!cache){
            if(high&&cache)glBindFramebuffer(GL_FRAMEBUFFER,cache);
            glClear(GL_DEPTH_BUFFER_BIT);
            render();
        }
        if(high){
            if(cache){
                glBindFramebuffer(GL_READ_FRAMEBUFFER,cache);
                glBindFramebuffer(GL_DRAW_FRAMEBUFFER,fbo);
                glBlitFramebuffer(0,0,1024,1024,0,0,1024,1024,GL_DEPTH_BUFFER_BIT,GL_NEAREST);
            }
            actors();
        }
        glDisable(GL_POLYGON_OFFSET_FILL);
        glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(vp[0],vp[1],vp[2],vp[3]);
    }
    GLuint clouds=0,cheap=0,film=0,frame=0;
    GLuint program(const char* fs){
        auto v=compile(GL_VERTEX_SHADER,flatVertex),f=compile(GL_FRAGMENT_SHADER,fs);
        if(!v||!f)return 0;
        GLuint p=glCreateProgram();glAttachShader(p,v);glAttachShader(p,f);glLinkProgram(p);
        GLint ok;glGetProgramiv(p,GL_LINK_STATUS,&ok);return ok?p:0;
    }
    float skyPitch=0,skyScale=.52f;
    void pass(GLuint id,GLuint tex,float x,float y,float z,bool sky=false){
        if(sky){glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LEQUAL);glDepthMask(GL_FALSE);}
        else glDisable(GL_DEPTH_TEST);
        glDisable(GL_FOG);
        glUseProgram(id);glBindTexture(GL_TEXTURE_2D,tex);
        if(sky){
            glActiveTexture(GL_TEXTURE2);glBindTexture(GL_TEXTURE_2D,surfaces[2]);
            glUniform1i(glGetUniformLocation(id,"panorama"),2);
            glUniform3f(glGetUniformLocation(id,"lens"),skyPitch,skyScale,surfaces[2]!=0);
            glActiveTexture(GL_TEXTURE0);
        }
        glUniform3f(glGetUniformLocation(id,"settings"),x,y,z);
        glBegin(GL_QUADS);glVertex3f(-1,-1,1);glVertex3f(1,-1,1);glVertex3f(1,1,1);glVertex3f(-1,1,1);glEnd();
        if(sky){glDepthFunc(GL_LESS);glDepthMask(GL_TRUE);}
        glUseProgram(0);glBindTexture(GL_TEXTURE_2D,0);
    }
    bool prepare(bool high){
        init();if(!shader)return false;
        shader=(!high&&lite)?lite:full;
        static bool loaded=false;
        if(high&&!loaded){
            surfaces[0]=material("Modelle/CC0/Asphalt.png");
            surfaces[1]=material("Modelle/CC0/Klinker.png");
            loaded=true;
            printf("Fotomaterialien: %s\n",surfaces[0]&&surfaces[1]&&surfaces[2]?"aktiv":"Fallback");
        }
        auto &skyPass=high?clouds:cheap;
        if(!skyPass)skyPass=program(high?cloudFragment:simpleSky);
        return skyPass!=0;
    }
    void finish(bool high,bool blue){
        if(!shader||!high)return;
        if(!film)film=program(filmFragment);
        if(!film)return;
        GLint vp[4];glGetIntegerv(GL_VIEWPORT,vp);
        if(!vp[2]||!vp[3])return;
        if(!frame)glGenTextures(1,&frame);
        glBindTexture(GL_TEXTURE_2D,frame);
        static int width=0,height=0;
        if(width!=vp[2]||height!=vp[3]){
            width=vp[2];height=vp[3];
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA8,width,height,0,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
        }
        glCopyTexSubImage2D(GL_TEXTURE_2D,0,0,0,0,0,width,height);
        pass(film,frame,1.f/width,1.f/height,blue);
    }
    void paint(bool on){if(shader&&shader==full)glUniform1f(glGetUniformLocation(shader,"vehicle"),on);}
    void subject(bool on){if(shader)glUniform1f(glGetUniformLocation(shader,"actor"),on);}
    void start(bool high,bool blue,bool lamps,float x,float z,float yaw){
        if(!shader)return;
        float m[16];glGetFloatv(GL_MODELVIEW_MATRIX,m);
        auto eye=[&](int i){return -m[i]*m[12]-m[i+1]*m[13]-m[i+2]*m[14];};
        glUseProgram(shader);subject(false);
        glUniform1f(glGetUniformLocation(shader,"blue"),blue);
        glUniform4f(glGetUniformLocation(shader,"lamps"),x,z,lamps?sinf(yaw):0,lamps?-cosf(yaw):0);
        glUniformMatrix4fv(glGetUniformLocation(shader,"view"),1,GL_FALSE,m);
        glUniformMatrix4fv(glGetUniformLocation(shader,"light"),1,GL_FALSE,matrix);
        glUniform3f(glGetUniformLocation(shader,"camera"),eye(0),eye(4),eye(8));
        glUniform1f(glGetUniformLocation(shader,"farClip"),high?174:127);
        if(high){
            static const char *names[]={"road","brick","skyMap"};
            for(int i=0;i<3;i++){
                glActiveTexture(GL_TEXTURE2+i);glBindTexture(GL_TEXTURE_2D,surfaces[i]);
                glUniform1i(glGetUniformLocation(shader,names[i]),2+i);
            }
            glUniform1f(glGetUniformLocation(shader,"scans"),surfaces[0]&&surfaces[1]&&surfaces[2]);
        }
        glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,noise);
        glUniform1i(glGetUniformLocation(shader,"grain"),1);
        glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,depth);
        glUniform1i(glGetUniformLocation(shader,"depth"),0);
    }
    void stop(){if(shader){glUseProgram(0);glBindTexture(GL_TEXTURE_2D,0);}}
};
}

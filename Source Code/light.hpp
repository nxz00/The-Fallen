#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <GL/glu.h>

// Compatibility GLSL, with the original fixed-function renderer as fallback.
namespace evening {
constexpr const char* vert=R"(#version 120
uniform mat4 view,light;
varying vec3 world,shadow;

void main(){
    vec4 eye=gl_ModelViewMatrix*gl_Vertex;
    world=(eye.xyz-view[3].xyz)*mat3(view);
    shadow=(light*vec4(world,1.)).xyz*.5+.5;

    gl_Position=gl_ProjectionMatrix*eye;
    gl_FrontColor=gl_Color;
})";
constexpr const char* frag=R"(#version 120
uniform sampler2DShadow depth;
uniform sampler2D grain;
uniform float farClip;
uniform vec3 camera;
varying vec3 world,shadow;

void main(){
    vec3 n=normalize(cross(dFdx(world),dFdy(world)));
    vec3 sun=normalize(vec3(.26,.64,-1.));
    float nd=dot(n,sun);
    float edge=max(abs(shadow.x-.5),abs(shadow.y-.5));
    float light=shadow2D(depth,shadow-vec3(0.,0.,.00044)).r;
    light=mix(light,1.,smoothstep(.425,.495,edge));
    vec3 c=gl_Color.rgb;
    vec3 v=normalize(camera-world);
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
        float glint=pow(max(0.,dot(reflect(-v,n),sun)),9.);
        c+=vec3(1.,.62,.31)*light*glint*(.16+.42*wet+g*.16);
    }else if(world.y>3.1 && abs(n.y)<.1 && c.b>c.r*1.25 && c.b>.28){
        c+=vec3(.18,.18,.21)*max(0.,reflect(-v,n).y);
    }
    vec3 col=c*hue+vec3(.11,.053,.019)*lit;
    float fog=smoothstep(8.,farClip,1./gl_FragCoord.w);
    gl_FragColor=vec4(mix(col,vec3(1.,.735,.56),fog),gl_Color.a);
})";
struct Sun {
    GLuint shader=0,depth=0,noise=0,fbo=0,cache=0;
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
        printf("Abendlicht: %s\n",shader?"aktiv":"Fallback");
    }
    template<class Scene,class Actors> void project(float x,float z,bool high,bool roam,Scene render,Actors actors){
        init();if(!shader)return;
        // Retain static depth across frames. Plus composites moving silhouettes separately.
        int u=std::round(x/16),w=std::round(z/16);
        static int oldU=999,oldW=999;static bool oldHigh=false,oldRoam=false;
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
    void start(bool high){
        if(!shader)return;
        float m[16];glGetFloatv(GL_MODELVIEW_MATRIX,m);
        auto eye=[&](int i){return -m[i]*m[12]-m[i+1]*m[13]-m[i+2]*m[14];};
        glUseProgram(shader);
        glUniformMatrix4fv(glGetUniformLocation(shader,"view"),1,GL_FALSE,m);
        glUniformMatrix4fv(glGetUniformLocation(shader,"light"),1,GL_FALSE,matrix);
        glUniform3f(glGetUniformLocation(shader,"camera"),eye(0),eye(4),eye(8));
        glUniform1f(glGetUniformLocation(shader,"farClip"),high?174:127);
        glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,noise);
        glUniform1i(glGetUniformLocation(shader,"grain"),1);
        glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,depth);
        glUniform1i(glGetUniformLocation(shader,"depth"),0);
    }
    void stop(){if(shader){glUseProgram(0);glBindTexture(GL_TEXTURE_2D,0);}}
};
}

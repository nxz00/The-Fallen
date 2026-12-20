#pragma once
#include "../.build/lantern.inc"
namespace quay {
inline bool parked(float x,float z,bool roam){
    if(roam){
        if(germany::town(roundf(x/256),roundf(z/256))<0)return false;
        x=remainderf(x,256);z=remainderf(z,256);
    }
    int u=roundf(x/32)*32,v=floorf(z/32)*32+16;
    int side=((u+v+144)/32)%2?1:-1;
    return abs(u)<=64&&abs(v)<=80&&(u/32+(v+16)/32)%3!=0&&
        fabs(x-u+side*4.54f)<1.02f&&fabs(z-v)<2.06f;
}
inline void lamp(){
    using namespace fallen_port;
    Port p{true};
    glBegin(GL_TRIANGLES);
    p.box(0x282938,-.13,.13,0,.24,-.13,.13);
    p.box(0x343448,-.052,.052,.23,1.58,-.052,.052);
    p.box(0xbb8353,-.17,.17,1.54,1.62,-.17,.17);
    for(auto &face:lampFaces){
        auto point=[](int i){auto v=lampPoints[i];return V{v[0]*1.65f,v[1]*1.65f+1.62f,v[2]*1.65f};};
        V a=point(face[0]),b=point(face[1]),c=point(face[2]);
        float y=(a.y+b.y+c.y)/3;
        float k=.75f+1.25f*(a.x-a.z);
        p.tri(y>1.82&&y<2.17?0xffdb83:shade(0x926042,k),a,b,c);
    }
    glEnd();
}
inline void street(float x,float z,bool high,bool roam){
    int i=roam?roundf(x/256):0,j=roam?roundf(z/256):0;
    if(roam&&germany::town(i,j)<0)return;
    glPushMatrix();glTranslatef(i*256,0,j*256);
    x-=i*256;z-=j*256;
    static GLuint lamps=0;
    if(!lamps){lamps=glGenLists(1);glNewList(lamps,GL_COMPILE);lamp();glEndList();}
    for(int u=-64;u<=64;u+=32){
        if(fabs(x-u)>40)continue;
        for(int v=-80;v<=80;v+=32){
            if(fabs(z-v)>42)continue;
            int side=((u+v+144)/32)%2?1:-1;
            if(high&&hypotf(x-u,z-v)<29){
                glPushMatrix();glTranslatef(u+side*6.28f,.1f,v+5);glCallList(lamps);glPopMatrix();
            }
            if((u/32+(v+16)/32)%3==0)continue;
            if(hypotf(x-u,z-v)>(high?40:27))continue;
            static GLuint cars[4]={};
            int style=(u/32+(v+80)/32+8)%4;
            if(!cars[style]){cars[style]=glGenLists(1);glNewList(cars[style],GL_COMPILE);car(style);glEndList();}
            glPushMatrix();glTranslatef(u-side*4.54f,.04,v);
            if(side>0)glRotatef(180,0,1,0);
            glCallList(cars[style]);glPopMatrix();
        }
    }
    glPopMatrix();
}
}

#pragma once
#include "city.hpp"
#include <array>
namespace germany {
// Deliberately compressed, hand-placed hubs. Grid cells are 256 m across.
struct Hub { const char *name; int i,j; };
constexpr std::array<Hub,16> hubs{{
    {"Hamburg",0,0},{"Kiel",0,-2},{"Schwerin",2,0},{"Berlin",5,3},
    {"Potsdam",4,3},{"Dresden",5,7},{"Magdeburg",2,4},{"Erfurt",1,7},
    {"München",3,14},{"Stuttgart",-2,12},{"Saarbrücken",-6,11},{"Mainz",-4,9},
    {"Wiesbaden",-4,8},{"Düsseldorf",-6,6},{"Hannover",0,3},{"Bremen",-2,1}
}};
constexpr int count=hubs.size();
inline int nearest(float x,float z){
    float best=1e10f;int result=0;
    for(int n=0;n<count;n++){
        auto h=hubs[n];float d=hypotf(h.i*256-x,h.j*256-z);
        if(d<best){best=d;result=n;}
    }
    return result;
}
inline int town(int i,int j){
    for(int n=0;n<count;n++)if(hubs[n].i==i&&hubs[n].j==j)return n;
    return -1;
}
inline bool solid(float x,float z){
    int i=roundf(x/256),j=roundf(z/256);
    if(i < -7||i>6||j < -3||j>15)return true;
    float u=std::abs(x-i*256),v=std::abs(z-j*256);
    if(town(i,j)>=0&&u<96&&v<96)return blocked(u,v);
    return u>7&&v>7;
}
inline void tile(int i,int j,bool high){
    using namespace fallen_port;
    Port p{high};
    p.seed=uint32_t(i+13)*47329u+uint32_t(j+8)*10991u;
    int n=town(i,j);
    if(n>=0){
        if(!n){p.seed=912391;glBegin(GL_TRIANGLES);p.roads();glEnd();}
        else{
            glBegin(GL_TRIANGLES);
            p.roads();glEnd();
        }
    }
    glBegin(GL_TRIANGLES);
    p.flat(j>9?0x86a578:0x9aaa69,-128,128,-.06,-128,128);
    for(int k=0;k<4;k++){
        p.side=k;
        float start=n<0?0:104;
        p.flat(0x544f68,-6,6,0,start,128);
        for(int m=n<0?8:104;m<128;m+=8)p.flat(0xffedc4,-.085,.085,.02,m,m+4);
        for(float s:{-5.6f,5.6f})p.flat(0xffffff,s,s+.1f,.01,start,128);
        if(n>=0)continue;
        for(int r=0;r<4;r++){
            Color colors[]={0xcab15a,0x82944f,0x678442,0x9ab569};
            p.flat(colors[p.randn(4)],8,128,-.04,8+r*30,38+r*30);
        }
        for(int m=0;m<(high?42:19);m++){
            float x=10+p.randn(115),z=10+p.randn(115),h=4+p.randn(8);
            p.box(0x67463b,x-.23,x+.23,0,2,z-.23,z+.23);
            V top{x,h,z};
            for(int s=0;s<4;s++){
                auto point=[&](int a){return V{x+2.6f*cosf(a*1.5708f),1.6f,z+2.6f*sinf(a*1.5708f)};};
                p.tri(s%2?0x246256:0x388367,point(s),point(s+1),top);
            }
        }
        if(p.randn(3)==0){
            p.box(0xe4c3a0,14,26,0,5,21,30);
            p.box(0xb7533c,13,27,5,6,20,31);
            p.face(0x563c44,16,20,0,4,30.05);
        }
    }
    glEnd();
}
inline void draw(float x,float z,bool high){
    // Retain just the nearest nine tiles. No loading screen between cities.
    struct Slot {int i=999,j=999;bool high=false;GLuint list=0;};
    static Slot cache[9];
    int a=roundf(x/256),b=roundf(z/256);
    for(int i=a-1;i<=a+1;i++)for(int j=b-1;j<=b+1;j++){
        if(i < -7||i>6||j < -3||j>15)continue;
        float dx=std::max(0.f,fabsf(x-i*256)-128),dz=std::max(0.f,fabsf(z-j*256)-128);
        if(hypotf(dx,dz)> (high?205:140))continue;
        Slot &s=cache[((i+9)%3)*3+(j+6)%3];
        if(s.i!=i||s.j!=j||s.high!=high){
            if(!s.list)s.list=glGenLists(1);
            s={i,j,high,s.list};
            glNewList(s.list,GL_COMPILE);tile(i,j,high);glEndList();
        }
        glPushMatrix();glTranslatef(i*256,0,j*256);glCallList(s.list);glPopMatrix();
    }
}
}

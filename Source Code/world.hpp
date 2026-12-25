#pragma once
#include "city.hpp"
#include <array>
#include <chrono>
namespace germany {
// Deliberately compressed, hand-placed hubs. Grid cells are 256 m across.
// Northern freight corridor. Only the nearby 3 x 3 cells are resident.
constexpr int minI=-169, maxI=150, minJ=-112, maxJ=387;
constexpr bool inside(int i,int j){return i>=minI && i<=maxI && j>=minJ && j<=maxJ;}
constexpr int cacheIndex(int i,int j){return ((i-minI)%3)*3+(j-minJ)%3;}
struct Hub {
    const char *name;
    int i,j;
    constexpr Hub(const char *n,int east,int south):name(n),i(east*20),j(south*25){}
};
constexpr std::array<Hub,18> hubs{{
    {"Hamburg",0,0},{"Kiel",0,-2},{"Schwerin",2,0},{"Berlin",5,3},
    {"Potsdam",4,3},{"Dresden",5,7},{"Magdeburg",2,4},{"Erfurt",1,7},
    {"München",3,14},{"Stuttgart",-2,12},{"Saarbrücken",-6,11},{"Mainz",-4,9},
    {"Wiesbaden",-4,8},{"Düsseldorf",-6,6},{"Hannover",0,3},{"Bremen",-2,1},
    {"Nordhafen",-3,-4},{"Osthafen",6,-3}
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
    if(!inside(i,j))return true;
    float u=std::abs(x-i*256),v=std::abs(z-j*256);
    if(town(i,j)>=0){
        if(u<=99&&v<=99)return blocked(u,v);
        return u>7&&v>7;
    }
    // Grass verge beyond the tarmac. The fields are scenery, not extra roads.
    return u>9 && v>9;
}
namespace countryside {
using namespace fallen_port;
inline uint32_t hash(int i,int j){
    uint32_t h=uint32_t(i)*0x9e3779b9u^uint32_t(j)*0x85ebca6bu^0x75aff3u;
    h=(h^(h>>16))*0x7feb352du;
    return h^(h>>15);
}
inline bool wind(int i,int j){return j<90 && hash(i,j)%6==0 && town(i,j)<0;}
inline void turbine(Port &p){
    // Tapered, faceted pylon, observation band and generator pod.
    for(int k=0;k<10;k++){
        auto point=[](int n,float y){
            float a=n*.62831853f,r=1.85f-y*.016f;
            return V{52+r*std::cos(a),y,62+r*std::sin(a)};
        };
        for(int band=0;band<3;band++){
            const float levels[]={-.08f,29,32,54};
            float a=levels[band],b=levels[band+1];
            p.quad(shade(band==1?0xab4938:0xe9e5d9,.84f+.13f*std::cos(k*.6283f)),
                   point(k,a),point(k+1,a),point(k+1,b),point(k,b));
        }
    }
    p.box(0xdcd9cf,50.7f,53.3f,52.7f,55.3f,59.6f,65.6f);
}
inline void rotor(float x,float z,float angle){
    glPushMatrix();glTranslatef(x+52,54,z+59);
    glRotatef(angle,0,0,1);
    Port p{false};
    for(int blade=0;blade<3;blade++){
        glRotatef(120,0,0,1);
        glBegin(GL_TRIANGLES);
        p.quad(0xe4e1d7,{-.58f,0,0},{.58f,0,0},{1.31f,6,0},{-.9f,6,-.38f});
        p.quad(0xfff8ea,{-.9f,6,-.38f},{1.31f,6,0},{.06f,22,0},{-1,22,0});
        p.quad(0xb83424,{-1,22,0},{.06f,22,0},{-.55f,26,0},{-1,26,0});
        p.tri(0xfff8ea,{-1,26,0},{-.55f,26,0},{-1.08f,30,0});
        glEnd();
    }
    glPopMatrix();
}
// Softly irregular overlapping crowns, each with a darker underside.
inline void tree(Port &p,V base,float h,Color leaf){
    float r=h*.021f;
    p.box(0x584638,base.x-r,base.x+r,base.y-.48f,base.y+h*.77f,base.z-r,base.z+r);
    for(int layer=0;layer<(p.high?4:2);layer++){
        float a=layer*2.0944f+h, radius=h*(layer?.203f:.313f);
        V c=base+V{layer?.207f*h*std::cos(a):0,h*(layer?.57f:.765f),layer?.207f*h*std::sin(a):0};
        V rim[3][9];
        int segments=p.high?9:6;
        for(int k=0;k<3;k++)for(int m=0;m<segments;m++){
            float theta=a+(m+.41f*k)*6.283185f/segments;
            float size=radius*(k==1?1.f:.74f)*(1.f+.17f*std::sin(theta*3.1f+h+k));
            rim[k][m]=c+V{std::cos(theta)*size,((k-1)*.635f+.14f*std::sin(theta*5))*radius,std::sin(theta)*size};
        }
        for(int m=0;m<segments;m++){
            int next=(m+1)%segments;
            float tint=.92f+std::sin(a+m)*.14f;
            p.tri(shade(leaf,.55f),rim[0][m],c+V{0,-radius*.93f,0},rim[0][next]);
            for(int k=0;k<2;k++)
                p.quad(shade(leaf,tint*(.72f+.29f*k)),rim[k][m],rim[k][next],rim[k+1][next],rim[k+1][m]);
            p.tri(shade(leaf,tint*1.16f),rim[2][m],rim[2][next],c+V{.11f*radius,radius,.1f*radius});
        }
    }
}
inline void farmhouse(Port &p,int region){
    Color plaster=region==0?0xab6952:region==1?0xc2b7a3:0xeee7d8;
    Color roof=region==0?0x514b49:0x944e36;
    p.box(plaster,17,29,-.06f,5,21,39);
    p.box(0x695a4c,16.9f,29.1f,2.52f,2.76f,20.9f,39.1f);
    for(float z:{21.f,39.f})p.tri(plaster,{17,5,z},{29,5,z},{23,9,z});
    for(float x:{16.2f,29.8f})p.quad(roof,{x,4.91f,20},{x,4.91f,40},{23,9.24f,40},{23,9.24f,20});
    p.box(0x8e5847,24,25,7.3f,10,32,33);
    for(int row=0;row<2;row++)for(int col=0;col<5;col++){
        float y=.73f+2.56f*row,z=22.3f+3.46f*col;
        if(!row&&col==2){p.box(0x41352e,16.92f,17,0,2.15f,z,z+1.5f);continue;}
        p.box(0x383f42,16.93f,17,y,y+1.37f,z,z+1.45f);
        if(p.high){
            p.box(0xe0d4c2,16.88f,16.95f,y,y+1.37f,z+.68f,z+.76f);
            p.box(0xb1a596,16.78f,17,y-.1f,y,z-.12f,z+1.57f);
        }
    }
    p.flat(0x989081,6,17,-.017f,27,34);
}
inline void landscape(Port &p,int i,int j){
    int region=j<90?0:j<260?1:2;
    bool mill=!p.side&&wind(i,j);
    bool village=p.randn(6)==0;
    bool woodland=!mill&&p.randn(5)<(region==0?1:2);
    Color fields[]={0x8e925d,0x939761,0x7f8758,0xb7a06c,0x887457,0x939749};
    Color crop=woodland?0x58613f:fields[p.randn(6)];
    float amplitude=mill?0.f:(region==0?2.f:region==1?10.f:24.f)+p.randn(8)*.55f;
    auto height=[&](float x,float z){
        float u=std::max(0.f,(x-38)/90),v=std::max(0.f,(z-38)/90);
        return -.04f+amplitude*std::sin(u*3.14159f)*std::sin(v*3.14159f);
    };
    for(int u=8;u<128;u+=10)for(int v=8;v<128;v+=10){
        auto pt=[&](float x,float z){return V{x,height(x,z),z};};
        p.quad(shade(crop,1.f+(v%20==8?.025f:-.025f)),pt(u,v),pt(u+10,v),pt(u+10,v+10),pt(u,v+10));
    }
    // Roadside brush, clustered seed heads and poppies on both verges.
    if(p.high){
        uint32_t saved=p.seed;
        for(int k=0;k<780;k++){
            float x=6.25f+p.randn(585)*.01f,z=8+p.randn(11990)*.01f;
            float h=.16f+.33f*(.5f+.5f*std::sin(z*1.2f))+p.randn(26)*.01f;
            Color stem=shade(k%3?0x8c853c:0xb9975a,.6f+.005f*p.randn(100));
            for(int axis=0;axis<2;axis++){
                auto point=[&](float a,float b,float y){return axis?V{b,y,a}:V{a,y,b};};
                p.tri(stem,point(x-.064f,z,-.065f),point(x+.071f,z+.034f,-.065f),point(x+.13f,z+.074f,h));
                p.tri(shade(stem,.82),point(x,z-.048f,-.065f),point(x,z+.075f,-.065f),point(x-.085f,z-.094f,h*.8f));
                if(k%17==0)p.tri(0xc03c21,point(x+.066f,z+.018f,h+.044f),point(x+.16f,z+.045f,h-.04f),point(x+.22f,z+.05f,h+.071f));
            }
        }
        p.seed=saved;
    }
    if(village)farmhouse(p,region);
    if(mill)turbine(p);
    for(int m=0;m<(woodland?42:15);m++){
        float x=12+p.randn(109),z=12+p.randn(109);
        if(!woodland){if(m%2)x=12+p.randn(5);else z=12+p.randn(5);}
        if((village&&x<34&&z>16&&z<44)||(mill&&x>42&&x<62&&z>52&&z<72))continue;
        Color leaves[]={0x61703e,0x5c6e45,0x455b43,0x818141,0x697341};
        float h=5+p.randn(8);
        tree(p,{x,height(x,z),z},h,leaves[p.randn(5)]);
    }
}
}
inline void tile(int i,int j,bool high){
    using namespace fallen_port;
    Port p{high};
    p.seed=countryside::hash(i,j);
    int n=town(i,j);
    glBegin(GL_TRIANGLES);
    if(n>=0){
        if(n==0)p.seed=912391;
        p.roads(n>=16?2:n==15?0:n==3?1:-1);
    }
    p.flat(0x788056,-128,128,-.06f,-128,128);
    if(n<0)p.flat(0x544f68,-6,6,0,-6,6);
    for(int k=0;k<4;k++){
        p.side=k;
        float start=n<0?6:104;
        p.flat(0x544f68,-6,6,0,start,128);
        for(int m=n<0?8:104;m<128;m+=8)p.flat(0xdcdacb,-.085,.085,.02,m,m+4);
        for(float s:{-5.6f,5.6f}){
            p.flat(0xedebdf,s,s+.1f,.01,start,128);
            if(n>=0)continue;
            for(int m=16;m<128;m+=32){
                float x=s*1.21f;
                p.box(0xdedbc8,x-.07f,x+.07f,-.08f,.96f,m,m+.14f);
                p.box(0x212327,x-.08f,x+.08f,.58f,.81f,m-.01f,m+.15f);
            }
        }
        if(n<0)countryside::landscape(p,i,j);
    }
    glEnd();
}
inline void draw(float x,float z,bool high){
    // Retain just the nearest nine tiles. No loading screen between cities.
    struct Slot {int i=999,j=999;bool high=false;GLuint list=0;};
    static Slot cache[9];
    using Clock=std::chrono::steady_clock;
    static const auto epoch=Clock::now();
    float angle=std::chrono::duration<float>(Clock::now()-epoch).count()*52.f;
    int a=roundf(x/256),b=roundf(z/256);
    for(int i=a-1;i<=a+1;i++)for(int j=b-1;j<=b+1;j++){
        if(!inside(i,j))continue;
        float dx=std::max(0.f,fabsf(x-i*256)-128),dz=std::max(0.f,fabsf(z-j*256)-128);
        if(hypotf(dx,dz)> (high?205:140))continue;
        Slot &s=cache[cacheIndex(i,j)];
        if(s.i!=i||s.j!=j||s.high!=high){
            if(!s.list)s.list=glGenLists(1);
            s={i,j,high,s.list};
            glNewList(s.list,GL_COMPILE);tile(i,j,high);glEndList();
        }
        glPushMatrix();glTranslatef(i*256,0,j*256);glCallList(s.list);glPopMatrix();
        if(countryside::wind(i,j))countryside::rotor(i*256,j*256,angle);
    }
}
}

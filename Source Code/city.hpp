#pragma once
#include <GL/gl.h>
#include <cmath>
#include <algorithm>
#include <cstdint>

// All static geometry shares one triangle stream. Compile once per preset.
namespace fallen_port {
struct V {
    float x,y,z;
    V operator+(V v) const {return {x+v.x,y+v.y,z+v.z};}
    V operator*(float s) const {return {x*s,y*s,z*s};}
};
using Color=unsigned;
inline Color shade(Color c,float k){
    auto scale=[k](unsigned b){return std::min(255u,unsigned(k*(b&255)));};
    return scale(c>>16)*65536+scale(c>>8)*256+scale(c);
}
struct Port{
    bool high;
    uint32_t seed=912391;
    int side=0;
    float x=0,z=0;
    int randn(int n){seed=1664525u*seed+1013904223u;return (seed>>8)%n;}
    void v(V p) const {
        switch(side){
            case 1: glVertex3f(x+p.z,p.y,z-p.x); break;
            case 2: glVertex3f(x-p.x,p.y,z-p.z); break;
            case 3: glVertex3f(x-p.z,p.y,z+p.x); break;
            default:glVertex3f(x+p.x,p.y,z+p.z);
        }
    }
    void tri(Color c,V a,V b,V d) const{
        glColor3ub(c>>16,c>>8,c);v(a);v(b);v(d);
    }
    void quad(Color c,V a,V b,V d,V e) const{
        tri(c,a,b,d);v(a);v(d);v(e);
    }
    void flat(Color c,float l,float w,float y,float a,float b) const{
        quad(c,{l,y,a},{l,y,b},{w,y,b},{w,y,a});
    }
    void face(Color c,float l,float r,float a,float b,float depth) const{
        quad(c,{l,a,depth},{r,a,depth},{r,b,depth},{l,b,depth});
    }
    void box(Color c,float l,float r,float a,float b,float f,float g) const{
        flat(shade(c,1.12f),l,r,b,f,g);
        face(shade(c,.81f),l,r,a,b,g);
        face(c,r,l,a,b,f);
        quad(shade(c,.73f),{r,a,f},{r,b,f},{r,b,g},{r,a,g});
        quad(shade(c,.93f),{l,a,f},{l,a,g},{l,b,g},{l,b,f});
    }
    void linden(float u,float d,float h){
        box(0x664149,u-.17f,u+.17f,.08f,h-.85f,d-.17f,d+.17f);
        int n=high?9:6;
        for(int i=0;i<n;i++){
            float a=6.283185f*i/n,b=6.283185f*(i+1)/n;
            V p{std::cos(a),0,std::sin(a)},q{std::cos(b),0,std::sin(b)};
            V top{u,h+1.5f,d},lo{u,h-2.5f,d},mid{u,h-.96f,d},upper{u,h+.64f,d};
            V l=mid+p*1.72f,r=mid+q*1.72f,m=upper+p*1.25f,o=upper+q*1.25f;
            tri(0x244b48,lo,l,r);
            quad(i%3==1?0x38694e:0x527b48,l,r,o,m);
            tri(i%3==2?0xa9ab50:0x869b4a,m,o,top);
        }
    }
    void warehouse(float start,float h){
        float u=start+4.25f;
        tri(0xa14132,{start,h,8.52f},{u,h+3.45f,8.52f},{start+8.5f,h,8.52f});
        for(int s:{-1,1}){
            float e=u+s*4.28f;
            quad(s<0?0x506575:0x314454,{u,h+3.5f,8.68f},{e,h+.29f,8.68f},{e,h+.29f,4.0f},{u,h+3.5f,4.0f});
        }
        face(0x4c313d,u-.63f,u+.63f,h+.46f,h+1.94f,8.58f);
        for(float y=3.25f;y<h;y+=3){
            face(0x753038,start,start+8.5f,y-.22f,y+.05f,8.54f);
            face(0xe09b74,start,start+8.5f,y+.05f,y+.13f,8.54f);
            if(high)for(int j=0;j<12;j++){
                float l=start+j*.7f;
                face(0xc96143,l,l+.64f,y+.14f,y+.28f,8.56f);
            }
        }
        for(float e:{start+.03f,start+8.19f})box(0xb04831,e,e+.28f,.1f,h,8.5f,8.65f);
    }
    void facade(float start,int floors,Color trim,Color accent,int kind){
        float u=start+4.25f;
        face(trim,u-3.97f,u+3.97f,.15f,3.04f,8.52f);
        face(0x263346,u-3.69f,u+3.69f,.2f,2.77f,8.55f);
        if(kind==0){
            for(int i=0;i<8;i++)
                face(0x526074,u-3.5f,u+3.5f,.29f+.3f*i,.53f+.3f*i,8.57f);
        }else{
            for(int i=0;i<5;i++){
                float l=u-3.54f+i*1.46f;
                face(i==2?0x486074:0xc57156,l,l+1.26f,i==2?.29f:.69f,2.48f,8.58f);
                if(high){
                    face(0xffcd86,l,l+1.26f,1.87f,2.48f,8.60f);
                    face(0x493651,l,l+1.26f,.76f,1.42f,8.60f);
                }
            }
            int stripes=(kind==1)?12:1;
            for(int i=0;i<stripes;i++){
                float l=u-3.92f+7.84f*i/stripes,r=l+7.84f/stripes;
                Color c=i%2?0xffdfae:accent;
                quad(c,{l,3,8.6f},{r,3,8.6f},{r,2.52f,9.43f},{l,2.52f,9.43f});
                face(shade(c,.75f),l,r,2.28f,2.52f,9.43f);
            }
        }
        for(int j=0;j<floors;j++){
            float y=3.73f+j*3;
            for(int i=0;i<3;i++){
                float l=u-3.38f+2.67f*i;
                Color glass=(i+j+kind)%5==0?0xffbc74:0x34445b;
                face(trim,l-.14f,l+1.54f,y-.14f,y+2,8.53f);
                face(glass,l,l+1.4f,y,y+1.86f,8.56f);
                if(high){
                    face(shade(glass,1.32f),l,l+1.4f,y+1.18f,y+1.74f,8.58f);
                    face(trim,l+.65f,l+.75f,y,y+1.85f,8.61f);
                    face(trim,l-.23f,l+1.63f,y-.21f,y-.07f,8.62f);
                }
            }
            if(kind==2 || (high&&j==0)){
                box(trim,u-3.78f,u+3.78f,y-.33f,y-.13f,8.5f,9.22f);
                face(0x343448,u-3.78f,u+3.78f,y+.51f,y+.61f,9.21f);
                for(int i=0;i<=10;i++){
                    float l=u-3.78f+i*.75f;
                    face(0x343448,l,l+.055f,y-.13f,y+.51f,9.21f);
                }
            }
        }
    }
    void block(){
        constexpr Color walls[]={0xc05538,0xe68c60,0xe4c89d,0x84b0a8,0xc45c40,0xe3bd98,0x90a7bf,0x9d4240};
        constexpr Color accents[]={0xcf3742,0x167978,0xf89531,0x344561};
        int floor[4],style[4]; Color accent[4];
        side=0;
        box(0xe4b89d,-10,10,0,.09f,-10,10);
        flat(0x756678,-8.5f,8.5f,.012f,10,14.4f);
        quad(0x756678,{8.5f,.012f,10},{10,.012f,10},{10.7f,.012f,14.4f},{8.5f,.012f,14.4f});
        for(int k=0;k<4;k++){
            side=k;
            floor[k]=1+randn(z<-70?2:4);
            style[k]=randn(3);
            accent[k]=accents[randn(4)];
            float h=3.3f+floor[k]*3;
            Color wall=walls[randn(8)];
            if(z<-40){wall=0xc25033;style[k]=0;}
            box(wall,0,8.5f,.09f,h,0,8.5f);
            box(0xffe6c6,-.04f,8.66f,h,h+.33f,-.04f,8.66f);
            if(high && z>=-40){
                box(0xc87c60,1,7,h+.33f,h+.46f,1,7);
                box(wall,2,5,h+.46f,h+1.83f,3,6);
                box(0x463d4a,3,3.08f,h+1.83f,h+3.5f,4,4.08f);
            }
        }
        for(int k=0;k<4;k++){
            side=k;
            int adjacent=(k+3)%4;
            Color trim=k==0||k==1?0xdfb9a2:0xffe1b8;
            if(z<-40){
                warehouse(0,3.3f+floor[k]*3);
                warehouse(-8.5f,3.3f+floor[adjacent]*3);
            }
            facade(0,floor[k],trim,accent[k],style[k]);
            facade(-8.5f,floor[adjacent],trim,accent[adjacent],style[adjacent]);
            flat(0xffe0b0,-10,10,.103f,9.73f,10);
            if(high)for(int i=-4;i<=4;i++)flat(0xb78e7e,2*i,2*i+.024f,.11f,8.5f,9.71f);
            linden(8.99f,9.15f,5.6f+randn(30)*.1f);
            if(high || !(k%2)){
                box(0x42405a,-.06f,.06f,.09f,4.5f,9.51f,9.63f);
                box(0x42405a,-.09f,.09f,4.43f,4.57f,9.48f,10.84f);
                box(0xffdb8a,-.21f,.21f,4.28f,4.44f,10.35f,10.95f);
            }
        }
    }
    void roads(){
        flat(0x544f68,-104,104,0,-104,104);
        for(int k=0;k<2;k++){
            side=k;
            for(int i=-96;i<=96;i+=32)for(int j=-96;j<96;j+=32){
                for(float dx:{-.16f,.16f})flat(0xf4b969,i+dx-.06f,i+dx+.06f,.019f,j+6,j+26);
                for(int s:{-1,1}){
                    float l=i+s*5.22f;
                    flat(0xffdfb1,l,l+.1f,.019f,j+6,j+26);
                    for(int n=0;n<11;n++)
                        flat(0xffdfc4,i-4.25f+n*.8f,i-3.85f+n*.8f,.019f,j+16+s*9.1f,j+17.2f+s*9.1f);
                }
            }
        }
        for(int i=-80;i<=80;i+=32)for(int j=-80;j<=80;j+=32){
            x=i;z=j;block();
        }
        x=z=0;side=0;
    }
    void harbour(){
        flat(0x449297,-360,360,-.56f,-360,360);
        for(int i=0;i<160;i++){
            float p=randn(300)-150,d=-106-randn(66);
            flat(i%3?0x88c6b7:0xffca8a,p,p+randn(6)+1,-.54f,d,d+.39f);
        }
        for(int k=0;k<4;k++){
            side=k;
            // Copper church steeples above the quays.
            for(int i=-210;i<=210;i+=15){
                float a=i,b=-185-randn(27),h=7+randn(14);
                box(0xb57870,a,a+15,-2,h,b,b+10);
                if(i==15||i==-75||i==105){
                    box(0x92545d,a,a+8,h,33,b,b+9);
                    box(0x4a606a,a-.8f,a+8.8f,33,36,b-1,b+10);
                    face(0xffc16a,a+2,a+6,26,30,b+9.1f);
                    tri(0x42606a,{a-1,36,b+10},{a+4,58,b+4},{a+9,36,b+10});
                    tri(0x617b7a,{a-1,36,b+10},{a+4,58,b+4},{a-1,36,b-1});
                    tri(0x39505c,{a+9,36,b+10},{a+4,58,b+4},{a+9,36,b-1});
                }
            }
            if(k==0){
                box(0x39435c,-164,164,9,10.6f,-165,-161);
                for(int i=-160;i<160;i+=40){
                    float l=i;
                    box(0x5e5565,l-1,l+1,-1,9,-165,-161);
                    for(int j=0;j<8;j++){
                        float a=l+j*5,b=a+5;
                        float c=12+8*std::sin(.392699f*j),d=12+8*std::sin(.392699f*(j+1));
                        quad(0x375363,{a,c,-161},{a,c+1,-161},{b,d+1,-161},{b,d,-161});
                        face(0x375363,a,a+.38f,10,c,-161);
                        quad(0x375363,{a,c,-161},{a+.5f,c,-161},{b+.5f,10,-161},{b,10,-161});
                    }
                }
            }
            if(k!=0){
                for(int i=-135;i<=135;i+=11){
                    float h=6+randn(40);
                    box(0x926e84,i,i+10,-1,h,-149,-134);
                    if(high)for(int j=2;j<h;j+=3)face(0xd69187,i+1,i+9,j-1,j,-133.9f);
                }
            }
        }
        side=0;
        box(0x393e58,-32,45,-.55f,2,-143,-133);
        box(0xd65847,-32,45,-.56f,.62f,-144,-132.9f);
        box(0xffdbac,31,40,2,9,-142,-134);
        box(0x2a4256,30,41,7,8,-142,-133);
        for(int i=-30;i<28;i+=7)for(int j=0;j<2;j++)
            box((i+j)%2?0xd96645:0x237078,i,i+6.85f,2+j*2.4f,4.34f+j*2.4f,-140,-134);
        for(int i:{-60,-43,61,83}){
            float p=i;
            box(0x824653,p-6,p+6,-.56f,1,-127,-106);
            box(0xef7042,p-1,p+1,1,25,-118,-116);
            box(0xef7042,p-12,p+9,19,20,-119,-115);
            face(0x4f4658,p-9,p-8.85f,9,19,-115);
            box(0x35445b,p-10,p-8,8,9,-116,-114);
            quad(0x704552,{p-12,20,-116},{p,25,-116},{p,25.22f,-116},{p-12,20.22f,-116});
        }
    }
};
}
inline void city(bool high){
    fallen_port::Port port{high};
    glBegin(GL_TRIANGLES);
    port.roads();
    port.harbour();
    glEnd();
    glColor3f(1,1,1);
}
inline bool blocked(float x,float z){
    if(std::abs(x)>99 || std::abs(z)>99)return true;
    return std::abs(std::remainder(x,32.f))>7.5f &&
           std::abs(std::remainder(z,32.f))>7.5f;
}

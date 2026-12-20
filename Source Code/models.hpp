#pragma once
#include <cmath>
#include <initializer_list>
#ifndef FALLEN_EXPORT
#include <GL/gl.h>
#endif

namespace fallen_mesh {
struct V {float x,y,z;};
struct Frame {
    V p{};
    float c=1,s=0;
    bool wheel=false;
    V apply(V v) const {
        if(wheel) return {p.x+v.y,p.y-v.x,p.z+v.z};
        return {p.x+v.x,p.y+v.y*c-v.z*s,p.z+v.z*c+v.y*s};
    }
    Frame joint(V v,float angle) const {
        float a=std::cos(angle),b=std::sin(angle);
        return {apply(v),c*a-s*b,s*a+c*b};
    }
};
#ifdef FALLEN_EXPORT
void emit(int rgb,V a,V b,V c);
inline void begin(){}
inline void end(){}
#else
inline void begin(){glBegin(GL_TRIANGLES);}
inline void end(){glEnd();}
inline void emit(int rgb,V a,V b,V c){
    glColor3ub(rgb>>16,(rgb>>8)&255,rgb&255);
    for(auto p:{a,b,c}) glVertex3f(p.x,p.y,p.z);
}
#endif
inline int shade(int rgb,float k){
    return (int((rgb>>16)*k)<<16)|(int(((rgb>>8)&255)*k)<<8)|int((rgb&255)*k);
}
// Cross-sections are listed from sole to crown. w and d are half-extents.
struct Ring {float y,w,d,z=0;};
inline void loft(Frame f,int color,std::initializer_list<Ring> rings,float bevel=.62f){
    V old[8]{},v[8];
    float x[]={1,bevel,-bevel,-1,-1,-bevel,bevel,1};
    float z[]={bevel,1,1,bevel,-bevel,-1,-1,-bevel};
    float light[]={.88f,.76f,.67f,.64f,.74f,.85f,.95f,.99f};
    bool first=true;
    for(auto r:rings){
        for(int i=0;i<8;i++) v[i]=f.apply({x[i]*r.w,r.y,z[i]*r.d+r.z});
        if(first){
            for(int i=1;i<7;i++) emit(shade(color,.55f),v[0],v[i],v[i+1]);
            first=false;
        }else for(int i=0;i<8;i++){
            int j=(i+1)%8,k=shade(color,light[i]);
            emit(k,old[i],v[i],v[j]); emit(k,old[i],v[j],old[j]);
        }
        for(int i=0;i<8;i++) old[i]=v[i];
    }
    for(int i=1;i<7;i++) emit(color,v[0],v[i+1],v[i]);
}
inline void box(Frame f,int color,float x,float y,float z,float w,float h,float d){
    f.p=f.apply({x,y,z});
    loft(f,color,{{-h/2,w/2,d/2},{h/2,w/2,d/2}},.9f);
}
constexpr int ink=0x202235,gold=0xffc767,white=0xfff1d2;
}
inline void person(int id,float phase,float amount){
    using namespace fallen_mesh;
    begin();
    const int coat=id==0?0xff642a:id==1?0x287ae7:0xfff8e6;
    const int trim=id==0?gold:id==1?0x51f3e7:0x9f314a;
    const int skin=id==0?0xd88158:id==1?0x9f543b:0xecaa7e;
    const int hair=id==0?0x552238:id==1?0x251e30:0x493940;
    const int jeans=id==0?0x313355:id==1?0x28334d:0x463546;
    const float step=std::sin(phase)*amount;
    Frame f{{0,-.066f*std::abs(step),0}};
    for(int side:{-1,1}){
        float t=side*step;
        Frame leg=f.joint({side*.102f,.91f,0},-.53f*t+.105f*amount);
        loft(leg,jeans,{{-.46,.08,.08},{-.22,.099,.106},{.025,.104,.115}});
        Frame shin=leg.joint({0,-.43f,0},-.21f*amount-.65f*std::fmax(0.f,-side*std::cos(phase)*amount));
        loft(shin,jeans,{{-.39,.067,.067},{-.18,.084,.093,.01},{.025,.08,.084}});
        loft(shin,ink,{{-.46,.082,.14,-.048},{-.42,.08,.141,-.048},{-.35,.072,.077}});
        box(shin,id==2?ink:white,0,-.46,-.05,.17,.04,.293);
        box(shin,trim,0,-.41,.08,.09,.028,.012);
        Frame arm=f.joint({side*(id==0?.207f:.24f),1.354f,0},.55f*t);
        loft(arm,coat,{{-.307,.072,.085},{-.06,.09,.106},{.05,.065,.076}});
        box(arm,trim,0,-.186,0,.18,.04,.203);
        Frame elbow=arm.joint({0,-.29f,0},.16f+.79f*amount);
        loft(elbow,coat,{{-.252,.057,.063},{.024,.076,.085}});
        box(elbow,ink,0,-.25,0,.117,.045,.134);
        box(elbow,skin,0,-.335,0,.103,.131,.118);
        if(side==1&&id==2) box(elbow,gold,0,-.28,0,.136,.032,.144);
    }
    loft(f,jeans,{{.837,.18,.102},{.945,.207,.136},{1.015,.17,.099}});
    loft(f,coat,{{.93,.204,.137},{1.07,.172,.112},{1.32,.224,.15},{1.405,id==0?.19f:.237f,.106},{1.445,.1,.085}});
    box(f,ink,0,1.18,-.134,.034,.435,.047);
    box(f,skin,0,1.465,0,.15,.154,.144);
    if(id==0){
        box(f,ink,0,1.20,.153,.326,.348,.142);
        box(f,0xac4734,0,1.157,.227,.303,.186,.042);
        box(f,gold,0,1.237,.257,.27,.021,.022);
        box(f,white,0,1.153,.257,.071,.061,.024);
    }else if(id==1){
        loft(f,0x2353ad,{{1.196,.128,.09,.106},{1.36,.196,.12,.10},{1.451,.16,.113,.067}});
        box(f,trim,0,1.074,.133,.295,.03,.021);
    }else{
        box(f,trim,0,1.268,-.159,.062,.28,.024);
        box(f,ink,-.248,.649,0,.124,.296,.456);
        box(f,gold,-.318,.682,0,.019,.02,.4);
    }
    loft(f,skin,{{1.493,.082,.097,-.044},{1.603,.138,.145,-.013},{1.733,.126,.136}});
    loft(f,hair,{{1.525,.119,.084,.081},{1.68,.15,.16,.013},{1.773,.139,.149},{1.805,.092,.084}});
    for(int s:{-1,1}){
        box(f,skin,.135*s,1.609,0,.033,.071,.044);
        box(f,ink,.061*s,1.638,-.161,id==2?.108:.028,id==2?.051:.038,.022);
        box(f,hair,.061*s,1.674,-.16,.071,.013,.018);
        if(!id) box(f,gold,.143*s,1.574,0,.028,.043,.027);
        if(id==2) box(f,0xb7afa4,.134*s,1.689,.02,.034,.063,.151);
    }
    box(f,0x803836,0,1.55,-.155,.054,.012,.017);
    if(!id){
        box(f,gold,0,1.704,.166,.094,.069,.083);
        loft(f,hair,{{1.41,.05,.06,.324},{1.625,.085,.075,.259},{1.75,.071,.069,.215}});
    }else if(id==1){
        box(f,ink,0,1.726,0,.312,.08,.335);
        box(f,0x2868c8,0,1.702,.17,.261,.027,.17);
        box(f,trim,0,1.743,.168,.061,.038,.015);
    }
    end();
}
inline void car(int id){
    using namespace fallen_mesh;
    begin();
    int paint=id==0?0xff542c:id==1?0x25cad1:id==2?0xffe6bc:0xf2bc34;
    Frame f;
    loft(f,ink,{{.138,.88,1.93},{.306,.969,1.99}},.89f);
    loft(f,paint,{{.235,.914,1.942},{.548,.982,1.98},{.69,.931,1.912},{.788,.82,1.48,.21}},.86f);
    loft(f,0x23415a,{{.749,.866,1.255,.16},{1.197,.687,.622,.221}},.84f);
    loft(f,paint,{{1.173,.716,.671,.219},{1.242,.649,.569,.217}},.86f);
    box(f,ink,0,.49,1.97,1.577,.215,.052);
    box(f,0xff293a,0,.551,2.001,1.47,.038,.016);
    box(f,white,0,.404,2.003,.39,.105,.017);
    box(f,ink,0,.34,-1.983,.865,.176,.04);
    box(f,ink,0,.815,1.789,1.732,.049,.218);
    for(int s:{-1,1}){
        box(f,paint,.56*s,.745,1.795,.065,.141,.129);
        box(f,white,.591*s,.573,-1.971,.46,.085,.045);
        box(f,0xff2437,.564*s,.486,2.003,.331,.049,.016);
        box(f,0x788292,.574*s,.224,1.982,.211,.105,.09);
        box(f,ink,.959*s,.212,0,.08,.096,1.654);
        box(f,paint,.938*s,.857,-.557,.234,.104,.171);
        box(f,ink,.938*s,.657,.49,.032,.041,.201);
        Frame pillar{{s*.864f,.77f,.262f}}; pillar.wheel=true; loft(pillar,ink,{{-.023,.034,.054},{.023,.034,.054}});
        for(float axle:{-1.285f,1.25f}){
            Frame w{{s*.905f,.325f,axle},1,0,true};
            loft(w,0x181724,{{-.106,.325,.325},{.106,.325,.325}},.4142f);
            loft(w,0xc0c7ca,{{-.116,.218,.218},{.116,.218,.218}},.4142f);
            loft(w,ink,{{-.12,.17,.17},{.12,.17,.17}},.4142f);
            for(int k=0;k<5;k++){
                float a=k*1.256637f;
                Frame spoke=Frame{{s*1.026f,.325f,axle}}.joint({},a);
                box(spoke,0xe6d6c1,0,.108,0,.014,.196,.044);
            }
            loft(w,gold,{{-.137,.057,.057},{.137,.057,.057}},.4142f);
        }
    }
    end();
}

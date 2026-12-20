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
    // Thin appliqués follow the underlying panels without adding closed meshes.
    auto panel=[](Frame f,int color,V a,V b,V c,V d){
        emit(color,f.apply(a),f.apply(b),f.apply(c));
        emit(color,f.apply(a),f.apply(c),f.apply(d));
    };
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
        loft(shin,id==2?0x452a29:ink,{{-.46,.082,.14,-.048},{-.42,.08,.141,-.048},{-.39,.079,.102,-.019},{-.335,.072,.077}});
        loft(shin,shade(jeans,.73f),{{-.347,.074,.08},{-.31,.078,.081}});
        for(int i=0;i<3;i++)
            box(shin,id==2?ink:white,0,-.394+i*.012,-.127+i*.017,.084,.009,.019);
        // Seam and folded cargo pocket.
        box(leg,shade(jeans,.69f),side*.086,-.194,.01,.024,.219,.097);
        if(id!=2){
            box(leg,shade(jeans,.89f),side*.097,-.238,.01,.043,.15,.142);
            box(leg,shade(jeans,.68f),side*.108,-.19,.01,.038,.049,.153);
            box(leg,trim,side*.114,-.194,.087,.022,.03,.004);
            box(shin,trim,0,-.37,.078,.037,.036,.009);
        }
        box(shin,id==2?ink:white,0,-.46,-.05,.17,.04,.293);
        box(shin,trim,0,-.41,.08,.09,.028,.012);
        bool carrying=id==2&&side==-1;
        Frame arm=f.joint({side*(id==0?.216f:.24f),1.354f,0},carrying?.11f*t:.55f*t);
        loft(arm,coat,{{-.307,.072,.085},{-.06,.09,.106},{.05,.065,.076}});
        if(id!=2){
            loft(arm,trim,{{-.206,.085,.102},{-.166,.088,.103}});
            loft(arm,ink,{{-.153,.089,.104},{-.14,.089,.104}});
            box(arm,ink,0,-.083,.102,.072,.071,.016);
            box(arm,trim,0,-.083,.112,.033,.031,.009);
        }
        Frame elbow=arm.joint({0,-.29f,0},carrying?.045f:.16f+.79f*amount);
        loft(elbow,coat,{{-.252,.057,.063},{.024,.076,.085}});
        box(elbow,ink,0,-.25,0,.117,.045,.134);
        loft(elbow,skin,{{-.349,.043,.054},{-.305,.046,.056},{-.269,.037,.046}});
        for(int j=0;j<4;j++){
            float z=-.04f+.0265f*j;
            box(elbow,skin,-side*.006,-.361,z,.059,.082-.007*j,.024);
        }
        box(elbow,skin,-side*.029,-.33,-.055,.047,.067,.039);
        if(carrying){
            Frame caseFrame=elbow.joint({-.047,-.36,0},-.045f-.11f*t);
            box(caseFrame,ink,0,0,0,.035,.025,.173);
            for(float z:{-.076f,.076f})box(caseFrame,gold,0,-.032,z,.028,.062,.025);
            box(caseFrame,0x552d2b,0,-.203,0,.134,.296,.456);
            box(caseFrame,ink,0,-.111,0,.14,.118,.461);
            for(float z:{-.137f,.137f}){
                box(caseFrame,0x362134,0,-.203,z,.149,.297,.036);
                box(caseFrame,gold,0,-.17,z,.155,.05,.043);
            }
        }
        if(side==1&&id==2) box(elbow,gold,0,-.28,0,.136,.032,.144);
    }
    loft(f,jeans,{{.837,.18,.102},{.945,.207,.136},{1.015,.17,.099}});
    loft(f,coat,{{.93,.204,.137},{1.07,.172,.112},{1.32,.224,.15},{1.405,id==0?.19f:.237f,.106},{1.445,.1,.085}});
    box(f,ink,0,1.18,-.134,.034,.435,.047);
    box(f,skin,0,1.465,0,.15,.154,.144);
    if(id==0){
        for(float side:{-1.f,1.f}){
            Frame strap=f.joint({.123f*side,0,0},0);
            loft(strap,ink,{{1.11,.025,.136},{1.31,.026,.153},{1.417,.031,.093}});
            box(strap,gold,0,1.284,-.15,.048,.045,.02);
        }
        loft(f,ink,{{1.016,.138,.059,.16},{1.047,.17,.08,.16},{1.332,.17,.08,.16},{1.378,.131,.062,.16}},.8);
        loft(f,0x99432c,{{1.25,.148,.055,.207},{1.327,.16,.052,.203},{1.355,.13,.05,.195}});
        for(float side:{-1.f,1.f}){
            box(f,0x39263b,.094*side,1.19,.263,.035,.278,.021);
            box(f,white,.094*side,1.253,.28,.044,.052,.017);
            box(f,ink,.094*side,1.253,.289,.027,.027,.01);
            box(f,0x99432c,.169*side,1.112,.153,.046,.14,.102);
        }
        box(f,0xac4734,0,1.157,.227,.303,.186,.042);
        box(f,gold,0,1.237,.257,.27,.021,.022);
        box(f,white,0,1.153,.26,.092,.057,.024);
        for(float x:{-.023f,0.f,.023f})box(f,ink,x,1.153,.274,.009,.034,.006);
        loft(f,0xcb3221,{{.924,.207,.142},{.977,.2,.137}});
    }else if(id==1){
        loft(f,0x2353ad,{{1.196,.128,.09,.106},{1.36,.196,.12,.10},{1.451,.16,.113,.067}});
        loft(f,ink,{{.926,.208,.14},{.984,.199,.139}});
        for(float k:{-1.f,1.f}){
            panel(f,trim,{0,1.021,.138},{.154f*k,1.115,.123},{.143f*k,1.154,.128},{0,1.067,.14});
            panel(f,0x173f92,{0,1.082,.141},{.124f*k,1.165,.134},{.096f*k,1.184,.137},{0,1.122,.145});
            box(f,white,k*.058,1.311,-.161,.012,.171,.011);
            box(f,ink,k*.058,1.223,-.161,.016,.036,.015);
        }
        loft(f,0x184396,{{1.328,.177,.104,.131},{1.39,.194,.095,.135},{1.43,.167,.089,.119}});
        box(f,trim,0,1.31,.229,.035,.053,.012);
    }else{
        box(f,trim,0,1.268,-.159,.062,.28,.024);
        loft(f,coat,{{.807,.218,.153},{.949,.207,.143},{1.092,.179,.119}});
        for(float k:{-1.f,1.f}){
            panel(f,0xddcdb5,{0,1.122,-.153},{k*.138f,1.349,-.151},{k*.087f,1.42,-.128},{0,1.191,-.159});
            panel(f,0xb7a894,{k*.111f,.818,.154},{k*.113f,1.05,.132},{k*.108f,1.05,.132},{k*.106f,.818,.154});
        }
        loft(f,white,{{1.387,.162,.126},{1.443,.135,.112},{1.471,.101,.094}});
        box(f,gold,0,1.097,-.138,.022,.022,.019);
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
    loft(f,skin,{{1.583,.023,.022,-.159},{1.6,.019,.028,-.158},{1.652,.012,.009,-.15}});
    if(id==2){
        box(f,ink,0,1.646,-.17,.029,.012,.012);
        for(float k:{-1.f,1.f})box(f,0x756678,k*.063,1.645,-.172,.074,.009,.008);
    }
    box(f,0x803836,0,1.55,-.155,.054,.012,.017);
    if(!id){
        Frame tail=f.joint({0,1.704,.176},-.11f*amount*(1+std::sin(phase*2)));
        loft(tail,hair,{{-.346,.035,.027,.141},{-.257,.064,.046,.126},{-.138,.083,.073,.102},{.009,.095,.083,.065},{.068,.055,.057,.032}});
        for(float k:{-1.f,1.f}){
            panel(tail,0x743046,{k*.009f,-.328,.174},{k*.036f,-.257,.175},{k*.043f,-.124,.18},{k*.022f,-.169,.174});
            Frame lock=f.joint({k*.116f,1.723,-.092},0);
            loft(lock,hair,{{-.201,.011,.014,.028},{-.083,.025,.04},{.021,.022,.046}});
        }
        box(f,gold,0,1.704,.175,.164,.062,.071);
    }else if(id==1){
        loft(f,ink,{{1.675,.157,.168},{1.773,.161,.171},{1.809,.128,.145},{1.837,.052,.062}},.49);
        box(f,trim,0,1.839,0,.045,.017,.041);
        box(f,0x2868c8,0,1.702,.17,.261,.027,.17);
        box(f,trim,0,1.743,.17,.061,.038,.015);
    }else{
        loft(f,0x58464b,{{1.702,.147,.162},{1.767,.149,.164},{1.812,.104,.109,-.032}});
        for(float k:{-1.f,1.f})
            panel(f,0xb4a89e,{k*.111f,1.607,.113},{k*.133f,1.638,.12},{k*.104f,1.711,.164},{k*.075f,1.70,.167});
    }
    end();
}
inline void car(int id){
    using namespace fallen_mesh;
    begin();
    const int paint=id==0?0xff542c:id==1?0x25cad1:id==2?0xffe6bc:0xf2bc34;
    auto gloss=[&](int mix){
        int c=0;
        for(int i:{0,8,16})c|=((((paint>>i)&255)*(100-mix)+255*mix)/100)<<i;
        return c;
    };
    auto quad=[](int col,V a,V b,V c,V d){emit(col,a,b,c);emit(col,c,d,a);};
    Frame f;
    // Longitudinal stations describe a flared belt line and rising rear deck.
    struct Station {float z,w,y;};
    Station shell[]={{-2.08,.73,.545},{-1.96,.89,.608},{-1.62,.96,.683},
        {-1.29,.99,.739},{-.93,.952,.748},{-.64,.938,.75},{.56,.94,.792},
        {.89,.98,.806},{1.25,1.01,.833},{1.62,.974,.811},{1.94,.907,.797},{2.02,.806,.764}};
    auto point=[](Station p,int side,int n){
        float w[]={.80f,.85f,.88f,.95f,.97f,1,.965f,.875f,.71f,0};
        float y[]={.13f,.181f,.284f,.404f,p.y-.136f,p.y-.085f,p.y-.036f,p.y-.01f,p.y,p.y+.019f};
        return V{p.w*w[n]*side,y[n],p.z};
    };
    int finish[]={ink,shade(paint,.6),shade(paint,.43),shade(paint,.71),shade(paint,.9),paint,gloss(31),paint,gloss(8)};
    for(int s:{-1,1}){
        for(int j=0;j<11;j++){
            for(int n=0;n<9;n++){
                auto a=point(shell[j],s,n),b=point(shell[j],s,n+1);
                auto c=point(shell[j+1],s,n+1),d=point(shell[j+1],s,n);
                if(s>0)quad(finish[n],a,b,c,d);else quad(finish[n],a,d,c,b);
            }
        }
        for(int j:{0,11}){
            auto p=shell[j];
            for(int n=0;n<8;n++){
                V a=point(p,s,n),b=point(p,s,n+1);
                V c{0,b.y,p.z},d{0,a.y,p.z};
                int col=n<2?ink:shade(paint,.78);
                if((j==11)==(s>0))quad(col,a,b,c,d);else quad(col,a,d,c,b);
            }
            emit(paint,point(p,s,8),point(p,s,9),{0,p.y,p.z});
        }
    }
    // Tinted glass and pillars follow a tapered fastback profile.
    loft(f,0x20354c,{{.711,.865,1.255,.214},{.813,.834,1.157,.217},
        {1.119,.714,.746,.196},{1.232,.662,.535,.179}},.858f);
    loft(f,paint,{{1.213,.695,.599,.187},{1.264,.643,.506,.182},{1.28,.506,.451,.18}},.83f);
    for(int s:{-1,1}){
        auto side=[&](float x,float y,float z){return V{s*x,y,z};};
        auto panel=[&](int col,V a,V b,V c,V d){
            if(s==1)quad(col,a,b,c,d);else quad(col,a,d,c,b);
        };
        panel(0x526581,side(.815,.88,-.676),side(.676,1.21,-.218),side(.676,1.21,.56),side(.74,1.067,.855));
        panel(0x90a1b6,side(.679,1.203,-.214),side(.672,1.22,-.211),side(.672,1.22,.577),side(.679,1.203,.576));
        panel(ink,side(.857,.774,.125),side(.675,1.226,.187),side(.675,1.226,.255),side(.857,.774,.22));
        panel(paint,side(.853,.761,-.963),side(.682,1.23,-.333),side(.682,1.23,-.241),side(.853,.761,-.831));
        panel(paint,side(.844,.79,1.061),side(.684,1.236,.523),side(.65,1.236,.746),side(.796,.79,1.432));
        panel(0x7286a1,side(.58,1.211,.773),side(.619,1.12,.956),side(0,1.12,.956),side(0,1.211,.773));
        panel(0x435873,side(.619,1.12,.956),side(.704,.931,1.22),side(0,.931,1.22),side(0,1.12,.956));
        panel(0x546781,side(.588,1.218,-.393),side(.695,.919,-.827),side(0,.919,-.827),side(0,1.218,-.393));
        box(f,ink,.881*s,.836,-.618,.184,.034,.078);
        box(f,paint,1.01*s,.873,-.65,.211,.106,.152);
        box(f,0x93a2b3,1.01*s,.873,-.57,.176,.074,.011);
        box(f,ink,.942*s,.183,0,.101,.084,1.85);
        box(f,paint,.948*s,.234,0,.092,.03,1.85);
        box(f,ink,.934*s,.686,.439,.032,.031,.18);
        // Wraparound lamp clusters, spoiler and mirrors.
        box(f,ink,.524*s,.452,-2.078,.41,.131,.026);
        box(f,white,.526*s,.473,-2.093,.372,.059,.012);
        box(f,gold,.699*s,.42,-2.094,.023,.049,.012);
        box(f,ink,.524*s,.847,1.864,.052,.15,.117);
        box(f,ink,.599*s,.584,2.025,.445,.203,.038);
        box(f,0xb02139,.589*s,.592,2.05,.405,.144,.012);
        for(int n=0;n<3;n++)box(f,0xff6558,(.478+n*.108)*s,.593,2.061,.064,.108,.012);
        box(f,0xc0babe,.599*s,.224,2.02,.234,.104,.073);
        box(f,0x101324,.599*s,.225,2.061,.192,.076,.018);
        for(float axle:{-1.285f,1.25f}){
            // Sixteen-sided tires with an angled shoulder and polished alloy rim.
            auto rim=[&](float x,float r,int k){
                float a=k*.39269908f;
                return side(x,.322f+r*std::cos(a),axle+r*std::sin(a));
            };
            for(int k=0;k<16;k++){
                auto band=[&](int col,float x,float r,float u,float v){
                    panel(col,rim(x,r,k),rim(x,r,k+1),rim(u,v,k+1),rim(u,v,k));
                };
                band(0x131320,.79,.34,.993,.34);
                band(0x30293a,.993,.34,1.035,.308);
                band(0x1d1928,1.035,.308,1.035,.227);
                band(k<5||k>11?0xf9e6d3:0x9ca5b5,1.035,.227,1.041,.197);
                band(0x242439,1.041,.197,1.041,.048);
            }
            for(int k=0;k<5;k++){
                float a=k*1.256637f;
                Frame spoke=Frame{{s*1.048f,.322f,axle}}.joint({},a);
                box(spoke,0xe6d6c1,0,.117,0,.016,.18,.036);
            }
            Frame w{{s*1.038f,.322f,axle},1,0,true};
            loft(w,gold,{{-.024,.053,.053},{.024,.053,.053}},.4142f);
        }
    }
    box(f,ink,0,.31,-2.082,1.323,.124,.044);
    box(f,ink,0,.158,-2.03,1.67,.05,.22);
    box(f,ink,0,.908,1.857,1.694,.036,.189);
    box(f,paint,0,.934,1.862,1.727,.019,.181);
    box(f,0x191b28,0,.58,2.024,1.51,.19,.049);
    box(f,0xff3d35,0,.633,2.054,.815,.029,.012);
    box(f,0xffd5a9,0,.556,2.054,.076,.042,.016);
    box(f,ink,0,.384,2.028,.596,.164,.035);
    box(f,white,0,.388,2.05,.516,.117,.012);
    box(f,0x2651a5,-.232,.388,2.06,.046,.117,.008);
    for(float x:{-.176f,-.127f,-.033f,.016f,.105f,.151f,.198f})
        box(f,ink,x,.389,2.059,.024,.068,.007);
    end();
}

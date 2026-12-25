#pragma once
#include <cmath>
#include <algorithm>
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
namespace fallen_mesh {
// Elliptical sections, with separately offset centres for the jaw, toes and spine.
struct Slice {float y,w,d,z=0,x=0;};
inline void sculpt(Frame f,int rgb,std::initializer_list<Slice> rows,int n=12){
    V old[16]{},cur[16];
    bool first=true;
    for(auto r:rows){
        for(int i=0;i<n;++i){
            float a=i*6.28318531f/n;
            cur[i]=f.apply({r.x+std::cos(a)*r.w,r.y,r.z+std::sin(a)*r.d});
        }
        if(first){
            for(int i=1;i<n-1;i++)emit(shade(rgb,.63f),cur[0],cur[i],cur[i+1]);
            first=false;
        }else for(int i=0;i<n;i++){
            int j=(i+1)%n;
            int k=shade(rgb,.88f+.11f*std::cos((i+.5f)*6.28318531f/n+.8f));
#ifdef FALLEN_EXPORT
            emit(k,old[i],cur[i],cur[j]);emit(k,old[i],cur[j],old[j]);
#else
            auto smooth=[&](V v,int index){
                float angle=index*6.28318531f/n;
                float sn=std::sin(angle),cs=std::cos(angle);
                V delta{cur[index].x-old[index].x,cur[index].y-old[index].y,cur[index].z-old[index].z};
                float y=-(delta.x*cs+sn*(delta.z*f.c-delta.y*f.s))/std::max(.0001f,delta.y*f.c+delta.z*f.s);
                glNormal3f(cs,y*f.c-sn*f.s,sn*f.c+y*f.s);
                glVertex3f(v.x,v.y,v.z);
            };
            glColor3ub(k>>16,(k>>8)&255,k&255);
            smooth(old[i],i);smooth(cur[i],i);smooth(cur[j],j);
            smooth(old[i],i);smooth(cur[j],j);smooth(old[j],j);
            glNormal3f(0,0,0);
#endif
        }
        for(int i=0;i<n;i++)old[i]=cur[i];
    }
    for(int i=1;i<n-1;i++)emit(rgb,old[0],old[i+1],old[i]);
}
inline void oval(Frame f,int c,float x,float y,float z,float w,float h,float d,int n=8){
    f.p=f.apply({x,y,z});
    sculpt(f,c,{{-h,w*.32f,d*.32f},{-.63f*h,.8f*w,.8f*d},{0,w,d},{h*.67f,w*.76f,d*.76f},{h,w*.28f,d*.28f}},n);
}
inline void patch(Frame f,int c,V a,V b,V d,V e){
    emit(c,f.apply(a),f.apply(b),f.apply(d));
    emit(c,f.apply(a),f.apply(d),f.apply(e));
}
}
// 0 complete model (including export), -1 cached base, 10 loose accessories,
// 1..8 articulated limb segments (four per side), 9 torso and head.
inline void person(int id,float phase,float amount,float crouch=0,int part=0,float sway=0,float bounce=0){
    bool full=part<=0, loose=part==0||part==10||part==9;
    using namespace fallen_mesh;
    begin();
    const bool mara=id==0,niko=id==1,frank=id==2;
    const int coat=mara?0xb9442c:niko?0x353942:0xc29a70;
    const int trim=mara?0x71322b:niko?0x21242d:0x815b3a;
    const int skin=mara?0xe5ad87:niko?0xd89b7b:0x804632;
    const int hair=mara?0x512d28:niko?0x342c28:0x211c1e;
    const int jeans=mara?0x36404b:niko?0x282e36:0x454239;
    const int shoes=mara?0x573a30:niko?0x242125:0x573522;
    const float step=std::sin(phase)*amount;
    // Short contact phase and a compact recovery, with deeper knee flexion at speed.
    float run=std::max(0.f,amount-1.f);
    float bend=crouch*.79f, stride=step*(.53f-.2f*crouch);
    float transfer=.021f*amount*std::cos(phase);
    Frame pelvis{{transfer,-.076f*step*step+.055f*run*(1.f-std::cos(2*phase))-.85f*(1.f-std::cos(bend)),.105f*crouch}};
    Frame body=pelvis.joint({0,.94f,0},-.27f*crouch-.081f*amount-.19f*run);
    float shoulder=mara?.175f:niko?.215f:.203f;
    for(float s:{-1.f,1.f}){
        float lift=std::max(0.f,s*std::cos(phase));
        float swing=stride*s,fold=(.8f+.38f*run)*lift*lift*amount;
        swing+=.27f*fold;
        Frame leg=pelvis.joint({s*.094f,.936f,0},bend+swing+.08f*amount);
        int first=s<0?1:5;
        if(full||part==first)sculpt(leg,jeans,{{-.453,.064,.073},{-.41,.07,.078,-.009},{-.38,.069,.076},{-.31,.074,.08},{-.22,.085,.097,-.006},{-.14,.091,.114},{-.04,.097,.118},{.04,.086,.099}});
        Frame shin=leg.joint({0,-.423f,0},-2*bend-.16f*amount-fold);
        if(full||part==first+1){
        sculpt(shin,jeans,{{-.371,.062,.066},{-.347,.064,.069},{-.338,.057,.061},{-.3,.06,.062},{-.24,.059,.067,.008},{-.159,.072,.084,.013},{-.108,.073,.085,.01},{-.05,.067,.07},{.015,.068,.071}});
        sculpt(shin,shade(jeans,.73f),{{-.366,.067,.069},{-.352,.067,.071}});
        Frame shoe=shin.joint({0,-.416f,0},bend-swing+.08f*amount+fold*.61f);
        sculpt(shoe,niko?0x161518:0xa49279,{{-.096,.061,.137,-.047},{-.08,.066,.148,-.047},{-.067,.066,.148,-.048}},16);
        sculpt(shoe,shoes,{{-.067,.065,.146,-.047},{-.051,.065,.147,-.046},{-.03,.061,.141,-.041},{-.02,.058,.132,-.035},{.015,.058,.085,.002},{.062,.056,.069,.009},{.079,.054,.064,.007}},16);
        for(int j=0;j<4;j++)box(shoe,0x211e21,0,.002+j*.009,-.107+j*.012,.065,.004,.009);
        box(shoe,0x211c1c,0,.038,.083,.018,.062,.009);
        if(mara)box(shin,0x242a34,0,-.28,.071,.032,.05,.009);
        }
        float angle=-s*stride*.9f-.1f+crouch*.44f-.15f*run;
        Frame arm=body.joint({s*shoulder,.443f,0},angle);
        if(full||part==first+2){
        sculpt(arm,coat,{{-.32,.055,.064,0,s*.049f},{-.284,.06,.063,0,s*.044f},{-.259,.063,.071,0,s*.045f},{-.246,.062,.067,0,s*.043f},{-.16,.072,.081,0,s*.039f},{-.07,.078,.092,0,s*.023f},{.009,.073,.088},{.044,.053,.066,0,-s*.014f},{.066,.031,.034,0,-s*.022f}});
        if(mara)patch(arm,0xe3aa74,{-.05,-.199,.068},{.014,-.195,.078},{.014,-.180,.08},{-.05,-.184,.069});
        }
        if(full||part==first+3){
        Frame wrist=arm.joint({s*.049f,-.296f,0},.36f+.63f*amount+.37f*crouch+.23f*run);
        sculpt(wrist,coat,{{-.25,.046,.048},{-.215,.044,.052},{-.19,.049,.057},{-.172,.047,.054},{-.121,.057,.063},{-.066,.061,.07},{-.031,.055,.064},{.012,.059,.063}});
        sculpt(wrist,trim,{{-.254,.047,.05},{-.22,.048,.054}});
        if(frank&&s<0)sculpt(wrist,0xd3a963,{{-.276,.044,.048},{-.254,.046,.047}});
        else sculpt(wrist,niko?0xc1bbb1:skin,{{-.271,.041,.045},{-.248,.044,.044}});
        sculpt(wrist,skin,{{-.36,.023,.039},{-.33,.026,.045},{-.306,.024,.041},{-.278,.026,.035},{-.265,.027,.033}});
        for(int j=0;j<4;j++){
            float z=-.029f+.019f*j,len=.412f-.009f*std::abs(j-1);
            sculpt(wrist,skin,{{-len,.007,.007,z,-s*.019f},{-.383,.011,.01,z,-s*.005f},{-.352,.014,.009,z,.004f*s}},6);
        }
        oval(wrist,skin,-s*.013,-.342,-.045,.013,.036,.014);
        }
    }
    if(full||part==9){
    sculpt(pelvis,jeans,{{.846,.145,.093},{.913,.187,.134,.009},{.978,.172,.12},{1.024,.152,.106}},16);
    float waist=mara?.145f:.172f,chest=mara?.178f:.205f;
    sculpt(body,coat,{{-.009,.186,.139},{.025,.193,.149},{.073,.18,.129},{.149,waist,.119},{.218,waist+.007f,.124},{.304,chest,.143,-.007},{.367,chest+.012f,.149,-.008},{.409,shoulder+.012f,.134},{.46,shoulder,.113},{.49,shoulder-.034f,.096},{.516,.085,.069}},16);
    }
    if(niko&&loose){
        Frame hem=body.joint({},sway*.35f);
        sculpt(hem,coat,{{-.205,.23,.166,.024},{-.13,.217,.151,.018},{-.05,.204,.149},{.024,.195,.152},{.111,.176,.129}},16);
        box(hem,trim,0,-.074,.171,.006,.245,.006);
    }
    if(full||part==9){
    if(niko){
        for(float s:{-1.f,1.f}){
            for(int j=0;j<3;j++)oval(body,0x71624e,.043*s,.033+j*.083,-.146+j*.009,.008,.008,.005,6);
        }
        sculpt(body,trim,{{.094,.181,.137},{.128,.179,.131}});
        box(body,0x565762,0,.111,.138,.059,.035,.007);
    }else{
        sculpt(body,trim,{{-.01,.192,.143},{.018,.194,.15}});
        for(float s:{-1.f,1.f}){
            patch(body,trim,{0,.385,.142},{s*.16f,.413,.092},{s*.16f,.426,.09},{0,.398,.142});
            patch(body,trim,{s*.142f,.081,-.103},{s*.096f,.14,-.111},{s*.103f,.15,-.11},{s*.151f,.093,-.098});
        }
    }
    sculpt(body,skin,{{.461,.073,.071},{.524,.061,.071},{.593,.062,.066}},12);
    sculpt(body,trim,{{.456,.121,.109},{.491,.111,.104},{.531,.079,.081}});
    for(float s:{-1.f,1.f}){
        patch(body,0x292831,{0,.146,-.135},{s*.044f,.315,-.167},{s*.067f,.497,-.115},{0,.523,-.113});
        patch(body,trim,{0,.152,-.139},{s*.102f,.362,-.147},{s*.09f,.498,-.107},{s*.034f,.326,-.172});
    }
    if(mara){
        for(float s:{-1.f,1.f}){
            auto strap=body.joint({s*.103f,0,0},0);
            loft(strap,0x292329,{{.133,.02,.121},{.349,.024,.151},{.458,.022,.112},{.495,.021,.082}});
            box(strap,0xab8b62,0,.36,-.154,.034,.044,.008);
        }
    }
    }
    if(mara&&loose){
        auto pack=body.joint({0,.256f+bounce,.158f},sway*.18f);
        loft(pack,0x323336,{{-.195,.12,.064},{-.174,.155,.084},{.091,.15,.091},{.147,.133,.079},{.162,.094,.069}},.78f);
        loft(pack,0x75503d,{{.024,.152,.094},{.109,.152,.095},{.139,.137,.085}},.84f);
        box(pack,0x24262b,0,-.084,.093,.249,.143,.032);
        box(pack,0x92857a,0,-.042,.112,.22,.006,.007);
        box(pack,0xc0ad8e,-.044,-.1,.112,.098,.039,.005);
        for(float s:{-1.f,1.f}){
            box(pack,0x242327,s*.095,.049,.098,.025,.165,.009);
            box(pack,0xbb9158,s*.095,.015,.106,.032,.042,.012);
            box(pack,0x1e1f23,s*.095,.015,.114,.021,.025,.006);
        }
    }
    Frame head=body.joint({0,.564f,-.024f},.23f*crouch+.062f*amount);
    if(full||part==9){
    float jaw=mara?.053f:niko?.077f:.069f;
    sculpt(head,skin,{{.004,.027,.039,-.068},{.016,jaw*.72f,.063,-.052},{.044,jaw,.088,-.028},{.072,.083,.101,-.017},{.099,.089,.111,-.009},{.125,.088,.109,-.004},{.139,.092,.116,-.005},{.177,.089,.113},{.208,.077,.096},{.229,.042,.06}},16);
    for(float s:{-1.f,1.f}){
        oval(head,skin,s*.09,.093,-.002,.016,.034,.021);
        oval(head,shade(skin,.69),s*.1,.096,-.007,.007,.019,.011);
        if(mara)oval(head,0xe5ae5c,s*.094,.057,-.011,.006,.014,.006);
        oval(head,shade(skin,.65),s*.037,.119,-.107,.023,.012,.007);
        oval(head,0xe4cbb0,s*.035,.118,-.113,.016,.006,.004);
        oval(head,0x382921,s*.035,.118,-.117,.005,.006,.003);
        oval(head,hair,s*.036,.139,-.113,.025,.005,.005);
        if(!mara)oval(head,hair,s*.083,.106,-.037,.008,.035,.012);
        if(frank)oval(head,0xd7ae72,s*.096,.071,-.011,.005,.005,.005);
    }
    sculpt(head,skin,{{.069,.013,.008,-.119},{.078,frank?.023f:.018f,.015,-.124},{.087,.013,.018,-.129},{.103,.01,.014,-.118},{.14,.009,.009,-.114}},10);
    oval(head,mara?0x974c45:shade(skin,.65),0,.05,-.116,.028,.006,.006);
    oval(head,shade(skin,.87),0,.043,-.117,.023,.004,.004);
    sculpt(head,hair,{{.063,.075,.051,.056},{.093,.085,.076,.042},{.142,.096,.102,.017},{.17,.094,.121,-.003},{.199,.091,.115},{.222,.074,.092},{.24,.043,.062},{.246,.023,.032}},16);
    if(frank){
        for(int j=0;j<4;j++)for(int i=0;i<13;i++){
            float a=(i+j*.5f)*6.283185f/13;
            float radius=.087f-j*j*.005f;
            oval(head,(i+j)%3?hair:0x302724,std::cos(a)*radius,.17f+j*.025f,std::sin(a)*(radius+.02f),.022,.023,.022,6);
        }
        sculpt(head,0x322321,{{-.004,.029,.041,-.067},{.011,.051,.071,-.051},{.028,.07,.092,-.027}},12);
        oval(head,hair,0,.063,-.121,.031,.004,.003);
    }else if(niko){
        for(int i=-4;i<=4;i++){
            oval(head,shade(0x443832,.84f+.03f*i),i*.016,.217-.0025*i*i,-.029,.025,.038,.102);
        }
        for(float s:{-1.f,1.f})oval(head,0x6e625d,s*.087,.157,-.011,.012,.022,.066);
    }else{
        oval(head,0x281f26,0,.182,.123,.048,.045,.034);
        for(float s:{-1.f,1.f})oval(head,hair,s*.077,.142,-.063,.013,.058,.027);
        for(int j=-3;j<=3;j++)oval(head,shade(0x5c332a,.9f-.03f*j),.021*j,.193-.002*j*j,-.006,.026,.052,.11);
    }
    }
    if(mara&&loose){
        Frame tail=head.joint({0,.173,.103},sway-.14f*amount*(1+sin(phase*2)));
        sculpt(tail,hair,{{-.258,.009,.014,.102},{-.213,.021,.022,.102},{-.137,.043,.04,.078},{-.041,.051,.045,.052},{.018,.04,.037,.035},{.046,.029,.026,.008}});
    }
    if(frank&&part==10){
        Frame flap=body.joint({.115,.05,.099},sway-.12f);
        box(flap,trim,0,-.061,0,.068,.142,.017);
        box(flap,0xd3a963,0,-.109,.011,.029,.017,.007);
    }
    end();
}
inline void car(int id,float spin=0,float steer=0,float pitch=0,float roll=0,
                float trunk=0,float door=0,float stop=0,float blink=0,int variant=0){
    const bool estate=variant==1,sport=variant==2;
#ifndef FALLEN_EXPORT
    auto tilt=[&](){
        glPushMatrix();glTranslatef(0,.35f,0);glRotatef(roll*57.29578f,0,0,1);
        glRotatef(pitch*57.29578f,1,0,0);glTranslatef(0,-.35f,0);
    };
    tilt();
#endif
    using namespace fallen_mesh;
    begin();
    const int paint=estate?0x278b80:sport?0x7049dc:id==0?0xff542c:id==1?0x25cad1:id==2?0xffe6bc:0xf2bc34;
    auto gloss=[&](int mix){
        int c=0;
        for(int i:{0,8,16})c|=((((paint>>i)&255)*(100-mix)+255*mix)/100)<<i;
        return c;
    };
    auto quad=[](int col,V a,V b,V c,V d){emit(col,a,b,c);emit(col,c,d,a);};
    Frame f;
    // Rotate the complete deck and wing around the transverse hinge.
    float hinge=estate?1.49f:.841f;
    Frame lid=f.joint({0,hinge,1.43f},-1.42f*std::clamp(trunk,0.f,1.f));
    lid.p=lid.apply({0,-hinge,-1.43f});
    float angle=1.13f*std::clamp(door,0.f,1.f);
    auto swing=[&](V v){
        float x=v.x+.94f,z=v.z+.64f;
        return V{-.94f+x*std::cos(angle)-z*std::sin(angle),v.y,
                 -.64f+x*std::sin(angle)+z*std::cos(angle)};
    };
    // Longitudinal stations describe a flared belt line and rising rear deck.
    struct Station {float z,w,y;};
    Station shell[]={{-2.08,.73,.545},{-1.96,.89,.608},{-1.62,.96,.683},
        {-1.29,.99,.739},{-.93,.952,.748},{-.64,.938,.75},{.56,.94,.792},
        {.89,.98,.806},{1.25,1.01,.833},{1.43,.992,.822},{1.62,.974,.811},{1.94,.907,.797},{2.02,.806,.764}};
    if(estate){
        for(int i=8;i<=12;i++)shell[i].w=.97f;
        shell[12].y=.815f;
    }else if(sport){
        shell[0].w=.84f;
        shell[2].y=.61f;
        shell[3].w=shell[8].w=1.046f;
    }
    auto point=[](Station p,int side,int n){
        float w[]={.80f,.85f,.88f,.95f,.97f,1,.965f,.875f,.71f,0};
        float y[]={.13f,.181f,.284f,.404f,p.y-.136f,p.y-.085f,p.y-.036f,p.y-.01f,p.y,p.y+.019f};
        return V{p.w*w[n]*side,y[n],p.z};
    };
    int finish[]={ink,shade(paint,.6),shade(paint,.43),shade(paint,.71),shade(paint,.9),paint,gloss(31),paint,gloss(8)};
    for(int s:{-1,1}){
        for(int j=0;j<12;j++){
            for(int n=0;n<9;n++){
                auto a=point(shell[j],s,n),b=point(shell[j],s,n+1);
                auto c=point(shell[j+1],s,n+1),d=point(shell[j+1],s,n);
                if(s==-1 && j==5 && n>=2 && n<=6 && angle>0){
                    quad(ink,a,d,c,b);
                    a=swing(a); b=swing(b); c=swing(c); d=swing(d);
                    V u=c,v=d; u.x+=.052f*std::cos(angle); v.x+=.052f*std::cos(angle);
                    u.z+=.052f*std::sin(angle); v.z+=.052f*std::sin(angle);
                    quad(shade(paint,.6),c,u,v,d);
                }
                if(j>=9 && n==8){
                    a=lid.apply(a); b=lid.apply(b); c=lid.apply(c); d=lid.apply(d);
                    V u=a,v=d; u.y-=.03f*lid.c; v.y-=.03f*lid.c;
                    u.z-=.03f*lid.s; v.z-=.03f*lid.s;
                    quad(shade(paint,.51),a,d,v,u);
                }
                if(s>0)quad(finish[n],a,b,c,d);else quad(finish[n],a,d,c,b);
            }
        }
        for(int j:{0,12}){
            auto p=shell[j];
            for(int n=0;n<8;n++){
                V a=point(p,s,n),b=point(p,s,n+1);
                V c{0,b.y,p.z},d{0,a.y,p.z};
                int col=n<2?ink:shade(paint,.78);
                if((j==12)==(s>0))quad(col,a,b,c,d);else quad(col,a,d,c,b);
            }
            Frame cap=j==12?lid:f;
            emit(paint,cap.apply(point(p,s,8)),cap.apply(point(p,s,9)),cap.apply({0,p.y,p.z}));
        }
    }
    // Felt-lined cargo well and stamped underside of the boot lid.
    box(f,0x151721,0,.478,1.711,1.50,.048,.603);
    box(f,ink,0,.632,1.438,1.45,.31,.033);
    box(f,0x302d38,0,.629,1.997,1.31,.27,.04);
    box(lid,shade(paint,.45),0,.777,1.716,1.155,.023,.54);
    box(lid,ink,0,.761,1.71,.955,.018,.411);
    box(lid,0xada6a2,0,.741,1.95,.109,.04,.055);
    for(int s:{-1,1}){
        float x=.692f*s;
        quad(ink,{x,.816,1.43},{x,.49,1.43},{.563f*s,.49,2.02},{.563f*s,.757,2.02});
        box(lid,0xb7b8b2,.524*s,.762,1.519,.027,.063,.17);
    }
    // Canvas overnight bag, leather webbing and brass zipper.
    Frame bag{{-.226,.504,1.713}};
    loft(bag,0x955139,{{0,.295,.171},{.055,.33,.198},{.157,.316,.188},{.199,.263,.124}},.66);
    box(bag,gold,0,.201,0,.498,.009,.014);
    for(int s:{-1,1}){
        box(bag,0x492c28,.153*s,.107,0,.042,.212,.397);
        box(bag,gold,.153*s,.117,.204,.052,.04,.013);
        box(bag,0x41292a,.106*s,.232,0,.021,.063,.04);
    }
    box(bag,0x41292a,0,.263,0,.23,.023,.04);
    Frame tape=f.joint({.32,.56,1.78},.48);
    box(tape,0x101524,0,0,0,.298,.05,.19);
    box(tape,white,0,.026,0,.272,.006,.136);
    box(tape,0xef5529,0,.031,-.047,.267,.005,.028);
    for(int s:{-1,1})oval(tape,ink,.063*s,.036,.012,.024,.004,.024);
    // Tinted glass and pillars follow a tapered fastback profile.
    if(estate){
        loft(f,0x1c3341,{{.72,.87,1.22,.21},{1.43,.755,.89,.54}},.91f);
        loft(f,paint,{{1.418,.78,.92,.54},{1.49,.73,.89,.54}},.92f);
        box(lid,0x233d4d,0,1.12,1.74,1.47,.60,.46);
        box(lid,paint,0,1.445,1.71,1.54,.092,.56);
        box(lid,ink,0,1.373,1.976,1.4,.046,.026);
        box(lid,stop>.5f?0xff9273:0xc93339,0,1.375,1.993,.69,.028,.012);
        box(lid,ink,.12,.92,1.98,.72,.035,.024);
    }else if(sport){
        loft(f,0x17223e,{{.711,.865,1.255,.214},{.813,.834,1.157,.217},
             {1.037,.714,.746,.196},{1.117,.662,.535,.179}},.858f);
        loft(f,ink,{{1.105,.695,.599,.187},{1.164,.57,.485,.182}},.83f);
        box(f,ink,0,.137,-2.015,1.89,.062,.27);
        for(int i=-3;i<=3;i++)box(f,ink,i*.136,.184,1.963,.028,.15,.28);
    }else{
    loft(f,0x20354c,{{.711,.865,1.255,.214},{.813,.834,1.157,.217},
        {1.119,.714,.746,.196},{1.232,.662,.535,.179}},.858f);
    loft(f,paint,{{1.213,.695,.599,.187},{1.264,.643,.506,.182},{1.28,.506,.451,.18}},.83f);
    }
    for(int s:{-1,1}){
        auto side=[&](float x,float y,float z){return V{s*x,y,z};};
        auto panel=[&](int col,V a,V b,V c,V d){
            if(s==1)quad(col,a,b,c,d);else quad(col,a,d,c,b);
        };
        auto glass=[&](float x,float y,float z){
            return side(x,.78f+(y-.78f)*(sport?.75f:1.f),z);
        };
        if(estate){
            panel(paint,side(.87,.75,-.99),side(.771,1.445,-.365),side(.771,1.445,-.25),side(.87,.75,-.83));
            for(float z:{.49f,1.33f})
                panel(ink,side(.875,.78,z),side(.77,1.44,z),side(.77,1.44,z+.085),side(.875,.78,z+.085));
            box(f,ink,s*.608,1.535,.57,.047,.061,1.59);
            for(float z:{-.12f,1.25f})box(f,ink,s*.608,1.492,z,.071,.087,.13);
            box(lid,paint,s*.764,1.128,1.746,.084,.646,.46);
            box(f,ink,s*.949,.712,1.092,.036,.034,.151);
        }else{
        panel(0x526581,glass(.815,.88,-.676),glass(.676,1.21,-.218),glass(.676,1.21,.56),glass(.74,1.067,.855));
        panel(0x90a1b6,glass(.679,1.203,-.214),glass(.672,1.22,-.211),glass(.672,1.22,.577),glass(.679,1.203,.576));
        panel(ink,glass(.857,.774,.125),glass(.675,1.226,.187),glass(.675,1.226,.255),glass(.857,.774,.22));
        panel(paint,glass(.853,.761,-.963),glass(.682,1.23,-.333),glass(.682,1.23,-.241),glass(.853,.761,-.831));
        panel(paint,glass(.844,.79,1.061),glass(.684,1.236,.523),glass(.65,1.236,.746),glass(.796,.79,1.432));
        panel(0x7286a1,glass(.58,1.211,.773),glass(.619,1.12,.956),glass(0,1.12,.956),glass(0,1.211,.773));
        panel(0x435873,glass(.619,1.12,.956),glass(.704,.931,1.22),glass(0,.931,1.22),glass(0,1.12,.956));
        panel(0x546781,glass(.588,1.218,-.393),glass(.695,.919,-.827),glass(0,.919,-.827),glass(0,1.218,-.393));
        }
        if(sport){
            box(f,ink,s*.964,.342,.747,.09,.19,.33);
            box(f,0xf5bd38,s*.996,.197,0,.035,.031,1.87);
            box(lid,ink,s*.82,1.107,1.857,.042,.163,.325);
        }
        box(f,ink,.881*s,.836,-.618,.184,.034,.078);
        box(f,paint,1.01*s,.873,-.65,.211,.106,.152);
        box(f,0x93a2b3,1.01*s,.873,-.57,.176,.074,.011);
        box(f,ink,.942*s,.183,0,.101,.084,1.85);
        box(f,paint,.948*s,.234,0,.092,.03,1.85);
        if(s==-1 && angle>0){
            auto face=[&](int color,V a,V b,V c,V d){
                for(V *v:{&a,&b,&c,&d})if(v->y>.78f)v->y=.78f+(v->y-.78f)*(sport?.75f:estate?1.44f:1.f);
                quad(color,swing(a),swing(b),swing(c),swing(d));
            };
            face(ink,{-.83,.77,-.64},{-.67,1.22,-.207},{-.67,1.22,.55},{-.83,.78,.56});
            face(0x526581,{-.841,.794,-.596},{-.69,1.195,-.184},{-.69,1.195,.503},{-.841,.799,.511});
            face(ink,{-.96,.67,.349},{-.96,.704,.349},{-.96,.704,.529},{-.96,.67,.529});
            face(0x342f39,{-.834,.29,-.64},{-.834,.744,-.64},{-.834,.782,.56},{-.834,.29,.56});
        }else box(f,ink,.934*s,.686,.439,.032,.031,.18);
        // Wraparound lamp clusters, spoiler and mirrors.
        box(f,ink,.524*s,.452,-2.078,.41,.131,.026);
        box(f,white,.526*s,.473,-2.093,.372,.059,.012);
        box(f,blink>.5f?0xffad21:0x995425,.699*s,.42,-2.094,.023,.049,.012);
        if(!estate)box(lid,ink,.524*s,sport?.949:.847,1.864,.052,sport?.358:.15,.117);
        box(f,ink,.599*s,.584,2.025,.445,.203,.038);
        box(f,0xb02139,.589*s,.592,2.05,.405,.144,.012);
        for(int n=0;n<3;n++)box(f,stop>.5f?0xff9982:0xe33839,(.478+n*.108)*s,.593,2.061,.064,.108,.012);
        box(f,blink>.5f?0xffbd30:0x944022,.762*s,.593,2.061,.052,.111,.014);
        box(f,0xc0babe,.599*s,.224,2.02,.234,.104,.073);
        box(f,0x101324,.599*s,.225,2.061,.192,.076,.018);
        for(float axle:{-1.285f,1.25f}){
#ifndef FALLEN_EXPORT
            end();glPopMatrix();glPushMatrix();
            glTranslatef(.94f*s,.322f,axle);
            if(axle<0)glRotatef(-steer*57.29578f,0,1,0);
            glRotatef(-spin*57.29578f,1,0,0);
            glTranslatef(-.94f*s,-.322f,-axle);begin();
#endif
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
#ifndef FALLEN_EXPORT
            end();glPopMatrix();tilt();begin();
#endif
        }
    }
    box(f,ink,0,.31,-2.082,1.323,.124,.044);
    box(f,ink,0,.158,-2.03,1.67,.05,.22);
    if(sport){
        box(lid,ink,0,1.114,1.857,1.65,.058,.254);
        box(lid,0xf5bd38,0,1.137,1.98,1.65,.026,.022);
    }else if(!estate){
    box(lid,ink,0,.908,1.857,1.694,.036,.189);
    box(lid,paint,0,.934,1.862,1.727,.019,.181);
    }
    box(f,0x191b28,0,.58,2.024,1.51,.19,.049);
    box(f,stop>.5f?0xff6d59:0x83182d,0,.633,2.054,.815,.029,.012);
    box(f,0xffd5a9,0,.556,2.054,.076,.042,.016);
    box(f,ink,0,.384,2.028,.596,.164,.035);
    box(f,white,0,.388,2.05,.516,.117,.012);
    box(f,0x2651a5,-.232,.388,2.06,.046,.117,.008);
    for(float x:{-.176f,-.127f,-.033f,.016f,.105f,.151f,.198f})
        box(f,ink,x,.389,2.059,.024,.068,.007);
    end();
#ifndef FALLEN_EXPORT
    glPopMatrix();
#endif
}

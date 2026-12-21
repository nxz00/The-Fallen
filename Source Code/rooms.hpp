#pragma once
#include "city.hpp"

namespace rooms {
inline bool blocked(float x,float z,int kind){
    auto near=[&](float a,float b,float w,float d){
        return fabsf(x-a)<w*.5f+.27f&&fabsf(z-b)<d*.5f+.27f;
    };
    return fabsf(x)>4.69f||fabsf(z)>5.7f||near(0,-4.1,2.44,.9)||
        near(-3.25,-5.62,2.6,.64)||near(3.28,-5.57,2.54,.8)||
        near(-4.22,.1,1.26,3.8)||near(-2.22,.1,1.05,2.18)||
        near(4.29,.35,1.17,4.7)||near(3.21,1,.77,.77)||
        near(-3.5,4.86,2.3,1.85)||near(3.66,4.99,2.15,1.59)||
        (kind&&near(2.98,-1.06,.74,.74));
}

inline void build(bool shop){
    using namespace fallen_port;
    Port p{true};
    const Color iron=0x262938,brass=0xe6a652,cream=0xffe6b5,
        wood=shop?0x86543d:0x9f5839,trim=shop?0x366066:0x613930,
        plaster=shop?0x657579:0xd19a73;
    auto box=[&](Color color,float x,float y,float z,float w,float h,float d){
        p.box(color,x-w/2,x+w/2,y-h/2,y+h/2,z-d/2,z+d/2);
        p.flat(shade(color,.61f),x+w/2,x-w/2,y-h/2,z-d/2,z+d/2);
    };
    glBegin(GL_TRIANGLES);
    // Compile surfaces in batches. The display list replays texture state too.
    int active=0;
    auto surface=[&](int n){
        if(n==active)return;
        glEnd();roomMaterial(n);glBegin(GL_TRIANGLES);active=n;
    };
    // Small turned objects share a tapered ring primitive. Highlight the rim
    // even on the fixed-function path used by the low preset.
    auto ring=[&](Color color,V center,float r,float top,float h,bool front=false){
        auto at=[&](float a,float radius,float t){
            float u=cosf(a)*radius,v=sinf(a)*radius;
            return center+(front?V{u,v,t}:V{u,t,v});
        };
        for(int i=0;i<24;i++){
            float a=i*.26179939f,b=(i+1)*.26179939f;
            float k=.79f+.23f*cosf(a-2.2f)+.29f*powf(std::max(0.f,cosf(a-3.95f)),18.f);
            p.quad(shade(color,k),at(a,r,0),at(a,top,h),at(b,top,h),at(b,r,0));
            if(top>0)p.tri(shade(color,1.09f),at(a,top,h),at(0,0,h),at(b,top,h));
        }
    };
    // Soft-edged contact patches sit just above the receiving plane. A
    // constant inner plateau prevents the centre of wide furniture glowing.
    auto shadow=[&](float x,float y,float z,float w,float d,unsigned char opacity){
        surface(0);
        auto corner=[&](int i,float scale,unsigned char alpha){
            glColor4ub(16,12,16,alpha);
            float a=.19634954f*i;
            auto rounded=[](float v){return copysignf(sqrtf(fabsf(v)),v);};
            p.v({x+w*scale*rounded(cosf(a)),y,z+d*scale*rounded(sinf(a))});
        };
        for(int i=0;i<32;i++){
            glColor4ub(16,12,16,opacity);p.v({x,y,z});
            corner(i,.72f,opacity);corner(i+1,.72f,opacity);
            corner(i,.72f,opacity);corner(i,1,0);corner(i+1,1,0);
            corner(i+1,1,0);corner(i+1,.72f,opacity);corner(i,.72f,opacity);
        }
    };
    surface(shop?2:1);
    // Warm pendant pools are baked into the boards and ceramic floor tiles.
    p.flat(0x352a31,-5,5,-.009,-6,6);
    auto floorPoint=[&](float x,float z,Color c){
        float light=.59f;
        for(float a:{-3.35f,.2f,3.55f}){
            float b=a==.2f?-3.15f:.65f;
            light+=.83f/(1+(x-a)*(x-a)+(z-b)*(z-b));
        }
        Color col=shade(c,light);
        glColor3ub(col>>16,col>>8,col);p.v({x,0,z});
    };
    int rows=shop?24:60;
    for(int j=0;j<rows;j++){
        float z=-6+12.f*j/rows,d=12.f/rows-.009f;
        for(float a=-5-(shop?0:(j%3)*.65f);a<5;a+=shop?.5f:2.f){
            float l=std::max(-5.f,a),r=std::min(5.f,a+(shop?.49f:1.99f));
            Color color=shade(shop?0x647072:0xa56543,.83f+.01f*p.randn(30));
            floorPoint(l,z,color);floorPoint(l,z+d,color);floorPoint(r,z+d,color);
            floorPoint(r,z+d,color);floorPoint(r,z,color);floorPoint(l,z,color);
        }
    }
    surface(2);
    p.flat(0x49414a,5,-5,3.4,-6,6);
    for(int wall=0;wall<4;wall++){
        p.side=wall;
        float half=wall%2?6:5,back=wall%2?-5:-6;
        surface(2);
        p.glassPane(-half,half,0,3.4,back,shade(plaster,.7),plaster);
        surface(shop?3:1);
        box(trim,0,.49,back+.023,2*half,.98,.04);
        for(float x=-half;x<half;x+=.5f)box(shade(trim,.74),x,.45,back+.053,.027,.88,.025);
        for(float y:{.09f,.96f,3.29f})box(iron,0,y,back+.06,2*half,.09,.11);
        surface(0);
        if(wall%2){
            // Steel casements framing the opposite quay and lit warehouses.
            for(float center:{-2.6f,2.6f}){
                p.glassPane(center-1.89,center+1.89,1,2.03,-4.954,0xffac79,0x354570);
                for(int i=0;i<11;i++){
                    float a=center-1.87f+i*.34f,h=1.23f+p.randn(43)*.01f;
                    p.face(0x41435e,a,a+.34,1,h,-4.94);
                    for(int n=0;n<3;n++)if(p.randn(3))p.face(0xf6b363,a+.04+n*.09,a+.09+n*.09,h-.14,h-.06,-4.93);
                }
                for(int n=-4;n<=4;n++)box(iron,center+n*.47,2,-4.898,.043,2.08,.055);
                for(float y:{1.f,1.73f,2.43f,3.03f})box(iron,center,y,-4.885,3.83,.051,.07);
                box(wood,center,.996,-4.83,3.93,.079,.316);
            }
        }
        if(wall==2){
            box(iron,0,1.22,-5.91,1.57,2.44,.11);
            box(wood,0,1.17,-5.83,1.38,2.34,.08);
            for(float y:{.65f,1.71f})box(trim,0,y,-5.77,1.07,.86,.06);
            box(brass,.52,1.09,-5.691,.22,.059,.12);
            box(0x3c937f,0,2.65,-5.84,.77,.24,.1);
            box(cream,0,2.65,-5.78,.45,.04,.04);
        }
    }
    p.side=0;
    // A brass picture light and a rebated frame around the harbour print.
    surface(1);
    for(int s:{-1,1}){
        box(0x4d3025,s*1.52,2.165,-5.922,.085,2.106,.108);
        box(0x4d3025,0,2.165+s*1.025,-5.922,3.088,.08,.108);
    }
    surface(0);
    for(int s:{-1,1}){
        box(brass,s*1.482,2.165,-5.861,.012,1.98,.016);
        box(brass,0,2.165+s*.986,-5.861,2.975,.013,.016);
        box(iron,s*.54,3.214,-5.81,.023,.025,.298);
    }
    box(brass,0,3.217,-5.65,1.71,.077,.124);
    box(cream,0,3.173,-5.65,1.63,.016,.099);
    for(float z:{-4.9f,-2.5f,0.f,2.5f,4.9f})box(trim,0,3.29,z,10,.21,.17);
    for(float x:{-3.35f,.2f,3.55f}){
        float z=x==.2f?-3.15f:.65f;
        box(iron,x,3.03,z,.029,.74,.029);
        ring(iron,{x,2.75f,z},.125,.067,.135);
        ring(shop?0x224141:0x5b3931,{x,2.53f,z},.393,.124,.235);
        ring(brass,{x,2.515f,z},.399,.395,.018);
        ring(0xffedac,{x,2.497f,z},.35,.351,.017);
        ring(0xfff1ba,{x,2.497f,z},.35,.35,-.001);
    }
    // Patterned wool runner / yellow safety border.
    surface(2);
    for(int i=0;i<5;i++){
        float w=shop?1.87f:2.86f;
        p.flat(i%2?brass:shop?0x384950:0x862f39,-w+i*.066,w-i*.066,.01+i*.002,-2.34+i*.066,3.22-i*.066);
    }
    if(!shop)for(float x:{-1.6f,0.f,1.6f})for(int j=0;j<5;j++){
        float z=-1.52+j*.98;
        for(float r:{.46f,.361f,.22f,.13f}){
            float y=.025f-.01f*r;
            p.quad(r==.46f||r==.22f?0xe9a456:0x334557,{x-r,y,z},{x,y,z+r},{x+r,y,z},{x,y,z-r});
        }
    }
    shadow(-4.22,.026,.1,.79,2.17,158);
    shadow(4.29,.027,.35,.77,2.57,160);
    for(float x:{-3.26f,3.26f}){
        shadow(x,.005,-5.57,1.48,.526,178);
        shadow(x<0?-3.5:3.66,.005,4.99,1.295,.991,170);
    }
    auto table=[&](float x,float z,float w,float d,float h){
        shadow(x,.029,z,w*.64,d*.67,115);
        surface(1);
        box(wood,x,h-.049,z,w,.098,d);
        box(shade(wood,.79f),x,h-.114,z,w-.063,.039,d-.054);
        surface(3);
        for(int a:{-1,1})for(int b:{-1,1})box(iron,x+a*(w*.5-.083),h*.5,z+b*(d*.5-.083),.095,h,.095);
    };
    table(0,-4.1,2.44,.9,.8);
    surface(0);
    // Valve receiver with louvred speaker, illuminated tuning scale and knobs.
    box(0x482828,0,1,-4,.89,.41,.35);
    box(brass,0,1,-3.817,.83,.35,.027);
    box(iron,0,1,-3.798,.788,.31,.023);
    for(int i=0;i<9;i++)box(0xb78b64,-.35+i*.035,1,-3.78,.016,.263,.02);
    box(0xffda73,.17,1.056,-3.781,.39,.098,.021);
    for(int i=0;i<17;i++)box(i==5?0xc22820:iron,i*.021,1.07,-3.767,.008,i%4?.028:.059,.009);
    // Chamfered walnut bezel, recessed grille, calibrated glass scale.
    surface(1);
    for(int s:{-1,1}){
        box(0x824934,.427*s,1,-3.819,.04,.405,.055);
        box(0xa56642,0,1+.188*s,-3.819,.847,.033,.055);
    }
    surface(0);
    for(int n=0;n<12;n++)
        box(0x735140,-.211,.88+n*.022,-3.784,.31,.004,.005);
    for(int n=0;n<3;n++)box(n==1?0xbe4834:cream,.107+n*.04,.906,-3.774,.032,.026,.067);
    for(float x:{.036f,.297f}){
        ring(0x382828,{x,.912,-3.793},.059,.059,.02,true);
        ring(brass,{x,.912,-3.772},.052,.048,.048,true);
        ring(0x4a3834,{x,.912,-3.723},.039,.038,.007,true);
        box(cream,x,.936,-3.714,.004,.021,.005);
    }
    for(int i=0;i<3;i++){
        float x=-.82+i*.024,y=.817+i*.034;
        box(i%2?0x5d3525:trim,x,y,-4,.43,.032,.33);
        box(0xedd4a1,x+.009,y,-3.988,.409,.022,.313);
        for(int n=0;n<3;n++)box(0x876646,x-.12+n*.036,y+.0175,-3.995,.009,.001,.21);
    }
    // Porcelain cup, coffee and handle on the near corner of the worktop.
    ring(cream,{.63,.8,-3.842},.105,.12,.015);
    ring(0xc69b71,{.63,.816,-3.842},.057,.077,.155);
    ring(cream,{.63,.971,-3.842},.078,.078,.007);
    ring(0x482619,{.63,.979,-3.842},.069,.069,.001);
    for(float y:{.85f,.95f})box(cream,.716,y,-3.842,.06,.015,.022);
    box(cream,.745,.9,-3.842,.016,.105,.022);
    // Enamel reading lamp and the pull chain.
    ring(iron,{.926,.8,-4.22},.166,.149,.032);
    ring(brass,{.926,.832,-4.22},.081,.027,.059);
    ring(brass,{.926,.891,-4.22},.015,.015,.705);
    box(brass,.875,1.59,-4.22,.19,.021,.021);
    ring(0xffe6aa,{.82,1.361,-4.22},.193,.192,.013);
    ring(brass,{.82,1.374,-4.22},.201,.2,.012);
    ring(shop?0x266759:0xba6540,{.82,1.386,-4.22},.2,.056,.186);
    ring(brass,{.82,1.572,-4.22},.044,.027,.042);
    ring(brass,{.975,1.174,-4.22},.003,.003,.195);
    ring(brass,{.975,1.153,-4.22},.012,.012,.021);
    shadow(0,.801,-4,.53,.27,165);
    shadow(-.812,.802,-4,.299,.239,120);
    shadow(.63,.803,-3.842,.145,.145,133);
    shadow(.926,.804,-4.22,.205,.211,161);
    surface(shop?3:1);
    // Built-in shelf, cloth bindings and labelled component drawers.
    for(int s:{-1,1}){
        float x=3.26f*s;
        box(iron,x,1.343,-5.91,2.54,2.686,.13);
        for(int k=-1;k<=1;k++)box(trim,x+k*1.25,1.34,-5.63,.085,2.68,.64);
        for(int j=0;j<6;j++){
            float y=.119f+j*.421f;
            box(wood,x,y,-5.62,2.53,.057,.64);
            for(int i=0;i<16;i++){
                float a=x-1.117f+i*.149f;
                if(shop||j<2){
                    if(i%4)continue;
                    box(shade(trim,.84f+.04f*((i+j)%6)),a+.224,y+.209,-5.601,.551,.35,.621);
                    box(0x604c3e,a+.224,y+.237,-5.286,.239,.107,.026);
                    for(int t=0;t<3;t++)
                        box(0x675243,a+.202,y+.253-t*.015,-5.267,.067+((j+i+t)%4)*.021,.005,.005);
                    box(cream,a+.224,y+.237,-5.279,.2,.08,.021);
                    box(iron,a+.224,y+.141,-5.241,.161,.021,.022);
                    for(int u:{-1,1})box(iron,a+.224+u*.068,y+.141,-5.268,.021,.023,.055);
                }else{
                    Color palette[]={0x94433a,0x346263,0xd19352,0x465070,0x79614b};
                    float h=.212f+p.randn(14)*.01f;
                    box(palette[p.randn(5)],a,y+.03+h*.5,-5.55,.137,h,.416);
                    box(brass,a,y+.085,-5.334,.118,.023,.013);
                }
            }
        }
        box(wood,x,2.68,-5.62,2.64,.09,.68);
    }
    table(-2.22,.1,1.05,2.18,shop?.83:.44);
    if(shop){
        table(-4.22,.1,1.26,3.8,.89);
        surface(0);
        for(int i=-1;i<=1;i++){
            float z=.1f+i*1.18f;
            box(0x647778,-4.26,1.23,z,.78,.68,.982);
            box(iron,-3.85,1.24,z,.061,.55,.874);
            box(0x57b898,-3.815,1.254,z-.127,.023,.414,.509);
            for(int n=0;n<28;n++)box(cream,-3.797,1.261+.096*sin(n*.53),z-.352+n*.016,.013,.046,.017);
            for(int n=0;n<3;n++)box(brass,-3.783,1.08+n*.16,z+.273,.103,.08,.08);
        }
    }else{
        surface(2);
        box(0x173b40,-4.23,.274,.1,1.24,.473,3.8);
        box(0x265459,-4.692,.715,.1,.326,.818,3.78);
        for(int i=-1;i<=1;i++){
            box(0x367373,-4.086,.526,.1+i*1.1,.938,.208,1.064);
            box(i==0?0xaf4b36:0xe49947,-4.39,.83,.1+i*1.12,.286,.51,.642);
        }
        for(float z:{-1.66f,1.86f})box(0x235556,-4.226,.557,z,1.25,.586,.26);
    }
    for(int i=0;i<4;i++)box(i%2?cream:iron,-2.22,(shop?.852:.462)+.045*i,.47,.621,.043,.47);
    table(4.29,.35,1.17,4.7,.91);
    for(int i=0;i<6;i++){
        float z=-1.582+i*.765;
        surface(shop?3:1);
        box(trim,4.32,.428,z,1.06,.82,.742);
        box(shade(trim,.76),3.774,.424,z,.044,.712,.694);
        box(trim,3.751,.424,z,.015,.645,.622);
        surface(0);
        box(brass,3.764,.7,z,.061,.047,.35);
        if(i<3){
            box(shop?iron:cream,4.327,1.022,z,.664,.22,.68);
            for(int k:{-1,1})box(shop?brass:iron,4.322,1.143,z+.151*k,.385,.026,.214);
        }
    }
    for(int i=0;i<(shop?2:1);i++){
        float x=i?2.98:3.21,z=i?-1.06:1;
        table(x,z,.63,.63,.566);
        box(trim,x,.587,z,.661,.12,.661);
        box(trim,x-.28,.892,z,.089,.587,.632);
    }
    for(int s:{-1,1}){
        float x=s<0?-3.5:3.66;
        surface(1);
        box(trim,x,.374,4.99,2.13,.748,1.564);
        if(shop){
            for(int j=0;j<3;j++)for(int k:{-1,1}){
                box(wood,x+k*.497,.953+j*.419,4.99,.955,.401,1.433);
                box(cream,x+k*.497,.971+j*.419,4.261,.318,.142,.023);
            }
        }else{
            surface(2);
            box(cream,x,.81,4.99,2.126,.223,1.56);
            box(0x3e6677,x-.27,.958,4.99,1.615,.147,1.58);
            for(int k:{-1,1})box(0xffcd94,x+.741,1.016,4.99+k*.38,.484,.194,.69);
        }
    }
    surface(0);
    glEnd();
}
inline void draw(int kind){
    static GLuint list[2]={};
    GLuint &id=list[kind!=0];
    if(!id){
        id=glGenLists(1);
        if(!id){build(kind!=0);return;}
        glNewList(id,GL_COMPILE);build(kind!=0);glEndList();
    }
    glCallList(id);
}
}

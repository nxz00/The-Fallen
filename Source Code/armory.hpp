#pragma once
#include "models.hpp"

namespace armory {
using fallen_mesh::Frame;
using fallen_mesh::box;
using fallen_mesh::loft;
constexpr int rubber=0x232333, steel=0x565e72, edge=0x939aaa, dark=0x343649;
constexpr int amber=0xffac45, teal=0x54ddce, red=0xe45247;

// Axial trim and cylinders face down local -Z.
inline void tube(int color,float y,float rear,float front,float radius){
    fallen_mesh::sculpt({{0,y,rear},0,-1},color,
        {{0,radius,radius},{rear-front,radius,radius}},10);
}
inline void grip(int accent){
    loft({},rubber,{{-.066f,.019f,.028f,.014f},{-.052f,.018f,.026f,.011f},
        {.029f,.017f,.023f,-.006f},{.057f,.02f,.031f,-.005f}});
    box({},dark,0,-.064f,.014f,.04f,.011f,.058f);
    Frame panel=Frame{}.joint({},.2f*-1);
    for(float side:{-1.f,1.f}){
        box(panel,dark,side*.017f,-.01f,0,.004f,.084f,.033f);
        for(int i=0;i<5;i++)
            box(panel,i==0?accent:steel,side*.019f,.019f-i*.014f,0,.002f,.004f,.023f);
    }
    box({},dark,0,.009f,-.055f,.018f,.008f,.075f);
    box({},dark,0,.029f,-.088f,.018f,.044f,.009f);
    box(Frame{}.joint({0,.05f,-.05f},.29f),steel,0,-.014f,0,.01f,.03f,.008f);
}
inline void carbine(){
    tube(steel,.09f,.245f,.039f,.021f);
    loft({},dark,{{-.026f,.024f,.026f,.247f},{.057f,.026f,.078f,.195f},
        {.094f,.026f,.082f,.194f},{.116f,.018f,.073f,.196f}});
    box({},rubber,0,.044f,.277f,.053f,.149f,.022f);
    box({},amber,0,.048f,.26f,.052f,.128f,.01f);
    loft({},steel,{{.019f,.023f,.057f,-.143f},{.045f,.027f,.127f,-.076f},
        {.101f,.027f,.127f,-.076f},{.123f,.019f,.12f,-.076f}});
    loft({},dark,{{-.129f,.019f,.043f,-.175f},{-.055f,.021f,.046f,-.15f},
        {.034f,.021f,.046f,-.142f}});
    box(Frame{}.joint({0,-.119f,-.172f},.29f),rubber,0,0,0,.046f,.024f,.095f);
    box({},amber,0,-.031f,-.148f,.043f,.014f,.093f);
    tube(dark,.09f,-.18f,-.59f,.014f);
    tube(steel,.09f,-.531f,-.589f,.022f);
    tube(rubber,.09f,-.586f,-.59f,.015f);
    tube(amber,.09f,-.535f,-.544f,.023f);
    loft({},dark,{{.048f,.019f,.115f,-.314f},{.066f,.032f,.12f,-.314f},
        {.103f,.032f,.12f,-.314f},{.122f,.02f,.119f,-.314f}});
    for(float s:{-1.f,1.f}){
        for(int i=0;i<7;i++)
            box({},rubber,s*.032f,.086f,-.22f-i*.031f,.003f,.014f,.022f);
        box({},rubber,s*.027f,.088f,-.102f,.004f,.024f,.099f);
        box({},edge,s*.029f,.092f,-.105f,.003f,.007f,.081f);
        box({},amber,s*.028f,.072f,-.012f,.004f,.014f,.032f);
    }
    for(int i=0;i<22;i++)box({},steel,0,.125f,.025f-i*.021f,.038f,.011f,.014f);
    box({},rubber,0,.138f,-.066f,.047f,.024f,.1f);
    tube(dark,.168f,-.009f,-.127f,.032f);
    tube(steel,.168f,0,-.023f,.036f);
    tube(0x28505e,.168f,.001f,-.002f,.026f);
    tube(amber,.168f,-.103f,-.113f,.034f);
}
inline void shotgun(){
    for(float s:{-1.f,1.f}){
        box({},steel,s*.021f,.088f,.15f,.013f,.029f,.284f);
        box(Frame{}.joint({s*.021f,.062f,.044f},.37f),dark,0,0,.126f,.013f,.024f,.257f);
        for(int i=0;i<6;i++)box({},rubber,s*.028f,.088f,.076f+i*.037f,.002f,.014f,.021f);
    }
    box({},rubber,0,.042f,.292f,.062f,.148f,.029f);
    box({},dark,0,.081f,-.091f,.061f,.079f,.279f);
    tube(steel,.09f,-.21f,-.71f,.022f);
    tube(rubber,.09f,-.705f,-.71f,.016f);
    tube(dark,.044f,-.205f,-.635f,.019f);
    tube(red,.044f,-.605f,-.619f,.021f);
    tube(dark,.09f,-.219f,-.578f,.034f);
    for(float s:{-1.f,1.f}){
        box({},steel,s*.031f,.089f,-.115f,.004f,.032f,.138f);
        for(int i=0;i<10;i++)
            box({},rubber,s*.032f,.101f,-.252f-i*.033f,.006f,.015f,.024f);
        for(int i=0;i<4;i++){
            float z=-.06f-i*.034f;
            box({},red,s*.039f,.077f,z,.02f,.058f,.024f);
            box({},fallen_mesh::gold,s*.039f,.107f,z,.021f,.011f,.025f);
        }
    }
    box({},rubber,0,.041f,-.36f,.076f,.064f,.219f);
    for(int i=0;i<11;i++)box({},dark,0,.04f,-.265f-i*.019f,.082f,.069f,.011f);
    box({},steel,0,.127f,-.004f,.043f,.021f,.031f);
    box({},red,0,.119f,-.668f,.01f,.022f,.016f);
}
inline void pistol(){
    box({},dark,0,.053f,-.062f,.041f,.029f,.197f);
    loft({},steel,{{.063f,.022f,.104f,-.063f},{.087f,.022f,.104f,-.063f},
        {.099f,.016f,.101f,-.063f}},.97f);
    tube(rubber,.075f,-.165f,-.17f,.011f);
    for(float s:{-1.f,1.f}){
        for(int i=0;i<6;i++)box({},dark,s*.022f,.076f,.029f-i*.008f,.003f,.021f,.004f);
        box({},rubber,s*.022f,.078f,-.079f,.003f,.015f,.056f);
        box({},teal,s*.024f,.078f,-.098f,.002f,.006f,.012f);
        box({},rubber,s*.012f,.104f,.021f,.011f,.012f,.016f);
        box({},teal,s*.012f,.105f,.03f,.006f,.006f,.002f);
    }
    box({},teal,0,.104f,-.152f,.007f,.011f,.012f);
}
constexpr int brass=0xdba056, walnut=0x9d5030, lime=0xbade59;
inline void sights(float front,int color){
    for(float side:{-1.f,1.f}){
        box({},rubber,side*.014f,.129f,-.046f,.012f,.026f,.022f);
        box({},color,side*.014f,.137f,-.034f,.006f,.005f,.003f);
    }
    box({},dark,0,.117f,front,.014f,.04f,.018f);
    box({},color,0,.139f,front,.008f,.009f,.012f);
}
inline void leverCarbine(){
    loft({},walnut,{{-.023f,.024f,.047f,.23f},{.035f,.023f,.139f,.139f},
        {.072f,.025f,.139f,.139f},{.101f,.017f,.089f,.185f}});
    box({},rubber,0,.036f,.278f,.052f,.13f,.016f);
    tube(steel,.09f,-.14f,-.64f,.016f);
    tube(dark,.053f,-.14f,-.596f,.013f);
    loft({},walnut,{{.027f,.016f,.105f,-.301f},{.048f,.031f,.124f,-.301f},
        {.081f,.029f,.124f,-.301f},{.091f,.021f,.121f,-.301f}});
    for(float z:{-.212f,-.398f,-.567f})
        box({},z>-.5f?brass:dark,0,.07f,z,z>-.5f?.064f:.038f,.077f,.014f);
    loft({},brass,{{.025f,.021f,.107f,-.074f},{.047f,.027f,.112f,-.074f},
        {.1f,.027f,.112f,-.074f},{.116f,.018f,.108f,-.074f}});
    box({},dark,0,.113f,-.109f,.031f,.013f,.141f);
    for(float side:{-1.f,1.f}){
        box({},0x794329,side*.027f,.074f,-.093f,.004f,.035f,.099f);
        for(int i=0;i<3;i++)box({},brass,side*.03f,.074f,-.062f-i*.031f,.003f,.009f,.009f);
        for(int i=0;i<4;i++)box({},0x683824,side*.03f,.062f,-.26f-i*.025f,.004f,.02f,.009f);
    }
    sights(-.61f,brass);
}
inline void action(float cycle){
    Frame loop=Frame{}.joint({0,.028f,-.084f},1.06f*cycle);
    box(loop,brass,0,-.045f,.004f,.014f,.092f,.012f);
    box(loop,brass,0,-.089f,.069f,.014f,.013f,.14f);
    box(loop,brass,0,-.061f,.134f,.014f,.057f,.012f);
    box(loop,brass,0,-.035f,.111f,.014f,.012f,.046f);
    box({},steel,0,.115f,.012f+cycle*.066f,.032f,.017f,.085f);
}
inline void compact(){
    for(float side:{-1.f,1.f})
        box({},steel,side*.023f,.079f,.103f,.012f,.017f,.218f);
    box({},rubber,0,.039f,.21f,.059f,.121f,.022f);
    loft({},0x59695d,{{.023f,.022f,.096f,-.071f},{.051f,.031f,.149f,-.101f},
        {.108f,.031f,.149f,-.101f},{.122f,.023f,.143f,-.101f}});
    tube(rubber,.087f,-.245f,-.34f,.026f);
    tube(lime,.087f,-.307f,-.317f,.027f);
    box({},rubber,0,.037f,-.199f,.067f,.052f,.089f);
    for(float side:{-1.f,1.f}){
        box({},rubber,side*.031f,.094f,-.078f,.004f,.025f,.149f);
        box({},lime,side*.033f,.066f,-.025f,.004f,.008f,.036f);
        for(int i=0;i<5;i++)box({},dark,side*.031f,.086f,-.167f-i*.016f,.005f,.03f,.009f);
    }
    for(int i=0;i<12;i++)box({},rubber,0,.124f,.027f-i*.022f,.036f,.009f,.013f);
    sights(-.234f,lime);
}
inline void magazine(float reach){
    Frame mag{{0,-.173f*reach,-.108f},1,0};
    box(mag,dark,0,-.052f,0,.041f,.186f,.061f);
    box(mag,lime,0,-.118f,0,.042f,.014f,.062f);
    box(mag,rubber,0,-.144f,0,.046f,.019f,.068f);
}
inline void draw(int id,bool complete=true){
    if(id<1||id>5)return;
    fallen_mesh::begin();
    grip(id==1?amber:id==2?red:id==3?teal:id==4?brass:lime);
    if(id==1)carbine();
    else if(id==2)shotgun();
    else if(id==3)pistol();
    else if(id==4){leverCarbine();if(complete)action(0);}
    else {compact();if(complete)magazine(0);}
    fallen_mesh::end();
}
}

#pragma once
#include <GL/gl.h>
#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_SYNTHESIS_H
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdio>

namespace fallen_hud {
constexpr unsigned ivory=0xfff3d9, orange=0xffa45d, ink=0x111425, muted=0xbed0db;
inline void color(unsigned c,float alpha=1){glColor4ub(c>>16,c>>8,c,GLubyte(alpha*255));}
inline void rect(float x,float y,float w,float h,unsigned c,float a=1){
    color(c,a);glBegin(GL_QUADS);
    glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();
}
struct Font {
    GLuint texture=0;
    struct Glyph {float left,up,w,h,u,v,advance;} glyph[256]{};
    void init(){
        FT_Library lib;
        if(FT_Init_FreeType(&lib))return;
        FT_Face face=nullptr;
        for(auto path:{"/usr/share/fonts/noto/NotoSans-Bold.ttf",
                       "/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf",
                       "/usr/share/fonts/TTF/OpenSans-Bold.ttf",
                       "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf",
                       "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
                       "/usr/share/fonts/Adwaita/AdwaitaSans-Regular.ttf"})
            if(!FT_New_Face(lib,path,0,&face))break;
        if(!face){FT_Done_FreeType(lib);std::fprintf(stderr,"Install Noto Sans Bold\n");return;}
        FT_Set_Pixel_Sizes(face,0,72);
        std::vector<unsigned char> data(2048*1024);
        int i=0;
        for(int ch=32;ch<256;ch++){
            if(ch==127)ch=160;
            int x=i%20*100+2,y=i/20*100+2;i++;
            if(FT_Load_Char(face,ch,FT_LOAD_DEFAULT))continue;
            FT_GlyphSlot slot=face->glyph;
            FT_GlyphSlot_Embolden(slot);
            if(FT_Render_Glyph(slot,FT_RENDER_MODE_NORMAL))continue;
            auto& b=slot->bitmap;
            if(b.width>96||b.rows>96)continue;
            for(unsigned r=0;r<b.rows;r++)
                std::copy_n(b.buffer+r*b.pitch,b.width,data.data()+(y+r)*2048+x);
            glyph[ch]={float(slot->bitmap_left),float(slot->bitmap_top),float(b.width),float(b.rows),float(x),float(y),slot->advance.x/64.f};
        }
        FT_Done_Face(face);FT_Done_FreeType(lib);
        glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);
        glTexImage2D(GL_TEXTURE_2D,0,GL_ALPHA,2048,1024,0,GL_ALPHA,GL_UNSIGNED_BYTE,data.data());
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
    }
    // Captions use the actual FreeType advances so that fallback fonts stay centred.
    float width(float size,const std::string& str){
        if(!texture)init();
        float result=0;
        for(size_t i=0;i<str.size();i++){
            int ch=(unsigned char)str[i];
            if((ch==194||ch==195)&&i+1<str.size())ch=(ch-192)*64+(str[++i]&63);
            result+=glyph[ch].advance*size/72.f;
        }
        return result;
    }
    void text(float x,float y,float size,const std::string& str,unsigned c=ivory,float tracking=0){
        if(!texture)init();
        const float k=size/72;
        glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,texture);color(c);
        glBegin(GL_QUADS);
        for(size_t i=0;i<str.size();i++){
            int ch=(unsigned char)str[i];
            if((ch==194||ch==195)&&i+1<str.size())ch=(ch-192)*64+(str[++i]&63);
            auto g=glyph[ch];
            float l=x+g.left*k,r=l+g.w*k,t=y-g.up*k,b=t+g.h*k;
            glTexCoord2f(g.u/2048,g.v/1024);glVertex2f(l,t);
            glTexCoord2f((g.u+g.w)/2048,g.v/1024);glVertex2f(r,t);
            glTexCoord2f((g.u+g.w)/2048,(g.v+g.h)/1024);glVertex2f(r,b);
            glTexCoord2f(g.u/2048,(g.v+g.h)/1024);glVertex2f(l,b);
            x+=g.advance*k+tracking;
        }
        glEnd();glDisable(GL_TEXTURE_2D);
    }
};
inline void map(float x,float z,float yaw,float tx,float tz,float t){
    rect(36,494,190,190,ink,.74f);
    rect(39,497,184,6,0x337481);
    for(int i=-96;i<=96;i+=32){
        rect(127+i*.89f,499,8,180,0x526279);
        rect(41,585+i*.89f,180,8,0x526279);
    }
    float dx=131+tx*.89f,dy=589+tz*.89f;
    float r=8+std::sin(t*4)*2;
    glBegin(GL_QUADS);
    for(int i=0;i<2;i++){
        color(orange,i?1:.4f);
        glVertex2f(dx-r,dy);glVertex2f(dx,dy-r);glVertex2f(dx+r,dy);glVertex2f(dx,dy+r);r=5;
    }
    glEnd();
    glPushMatrix();glTranslatef(131+std::clamp(x,-94.f,94.f)*.89f,589+std::clamp(z,-94.f,94.f)*.89f,0);glRotatef(yaw*57.29578f,0,0,1);
    color(ivory);glBegin(GL_TRIANGLES);glVertex2f(0,-10);glVertex2f(7,7);glVertex2f(-7,7);glEnd();glPopMatrix();
}
}
inline void hud(int mode,int stage,float x,float z,float yaw,float tx,float tz,bool driving,bool nearCar,bool high,int fps,float speed,float t,bool roam,int selection){
    using namespace fallen_hud;
    static Font font;
    auto txt=[](float a,float b,float size,std::string s,unsigned c=ivory,float spacing=0){font.text(a,b,size,s,c,spacing);};
    auto button=[&](float a,float b,const char* s,float w){
        rect(a,b,w,46,orange);txt(a+16,b+30,17,s,ink);
    };
    glDisable(GL_TEXTURE_2D);
    if(mode!=1&&mode!=8){
        glBegin(GL_QUADS);
        color(ink,.94f);glVertex2f(0,0);glVertex2f(0,720);
        color(ink,mode==0?0.f:.45f);glVertex2f(1160,720);glVertex2f(1160,0);glEnd();
        if(mode!=0)rect(0,0,1280,720,ink,.34f);
    }
    if(mode!=7&&mode!=8){
    rect(1049,34,195,34,ink,.81f);
    txt(1061,56,14,high?"F2   PLUS":"F2   LITE",orange);
    txt(1161,56,14,fps?std::to_string(fps)+" FPS":"-- FPS");
    }
    if(mode==1&&practice.armed){
        auto &r=practice.r;
        float spread=6+r.recoil*16;
        unsigned hit=r.hitTime>0?orange:ivory;
        for(float sign:{-1.f,1.f}){
            rect(639+sign*spread,356,2,8,hit);
            rect(636,359+sign*spread,8,2,hit);
        }
        rect(639,359,2,2,hit);
        glPushMatrix();glTranslatef(practice.yard?-871.f:0.f,practice.yard?0.f:-469.f,0);
        rect(905,560,340,122,ink,.91);rect(905,560,4,122,orange);
        txt(926,595,22,r.name(),ivory);
        txt(1117,595,21,std::to_string(r.ammo[r.weapon])+" / "+std::to_string(r.capacity()),orange);
        txt(926,630,16,r.reloadTime>0?"Reloading...":r.ammo[r.weapon]?"LMB   Fire      RMB   Aim / scope":"R    Reload",muted);
        txt(926,659,15,"4 - 8    Switch       R    Reload");
        glPopMatrix();
        if(practice.yard){
            rect(34,34,425,126,ink,.9f);rect(34,34,4,126,orange);
            txt(55,64,16,r.timed?"TIMED ROUND    /    "+std::to_string(int(ceilf(r.remaining)))+" s":"HAMBURG    /    FIRING RANGE",orange,1);
            txt(55,102,24,std::to_string(r.score)+" points     "+std::to_string(r.hits)+" / "+std::to_string(r.shots)+" hits");
            txt(55,137,15,"T   30 seconds      P   Practice      Esc   Pause",muted);
            if(r.finished){
                rect(393,248,494,194,ink,.95);
                txt(428,298,19,"ROUND OVER",orange,2);
                txt(428,353,34,std::to_string(r.score)+" points");
                txt(428,405,17,"T   Try again         P   Free practice");
            }
            return;
        }
        rect(36,409,191,34,ink,.91);txt(49,432,15,"Q   Holster",orange);
    }
    if(mode==8){
        rect(0,0,1280,82,ink,.84f);
        txt(56,53,23,"ZERO CARGO    /    THE THREE",ivory,2);
        rect(0,565,1280,155,ink,.9f);
        txt(130,608,22,"Franklin Salgado",orange);
        txt(545,608,22,"Niko Orlow",ivory);
        txt(939,608,22,"Mara Voss",orange);
        txt(130,638,16,"Cartel broker");
        txt(545,638,16,"Dockside mob boss");
        txt(939,638,16,"Smuggler");
        txt(438,692,15,"Arrow keys   Rotate characters        ESC   Back",muted);
    }else if(mode==7){
        rect(38,28,1204,660,ink,.92);
        txt(84,108,40,"Controls");
        auto group=[&](int x,int y,const char* title,const char* items){
            txt(x,y,17,title,orange,2);
            std::string lines=items;
            for(size_t end;(end=lines.find('|'))!=std::string::npos;lines.erase(0,end+1)){
                txt(x,y+=32,17,lines.substr(0,end));
            }
        };
        group(84,171,"ON FOOT","WASD    Move        Mouse    Look|Shift    Sprint        Ctrl    Crouch|Space    Jump        E    Get in|");
        group(650,171,"DRIVING","W / S    Accelerate, brake and reverse|A / D    Steer        Space    Handbrake|L    Headlights        E    Get out when stopped|");
        group(84,332,"CAMERA","V    Camera distance        Hold C    Look back|Home    Reset tilt|F3    HUD        F4    Toggle dusk|F2    Graphics preset        F11    Fullscreen|");
        group(650,332,"GAME","Esc    Pause        R    Restart prologue|Paused    H    Main menu        Q    Quit|Free roam    1 / 2 / 3    Switch characters|M    Map        Arrows and Enter    Travel|");
        txt(84,519,16,"Z   Fall / get up       X   Inspect clue       T   Start / cancel time trial       B   Chapter 2 from main menu",orange);
        txt(84,553,16,"P   Firing range from menu       Q   Draw / holster       4 - 8   Switch weapons       R   Reload",muted);
        txt(84,587,16,"J   Toggle trunk       F6   Toggle voices       Left mouse   Fire       Right mouse   Aim / scope",muted);
        button(84,612,"F1    Back",154);txt(266,642,16,"G   Dive      K   Next car when stopped in free roam      I   Enter or leave buildings at x = ±7, z = 12",ivory);
    }else if(mode==0){
        rect(72,322,56,4,orange);
        txt(144,330,15,"HAMBURG   /   NEBELWERDER",ivory,3);
        txt(69,402,69,"THE",orange,-3);
        txt(62,505,134,"FALLEN",ivory,-7);
        txt(74,552,21,"PROLOGUE   /   ZERO CARGO",ivory,2);
        button(74,603,"ENTER    Zero Cargo",209);button(509,603,"B    Chapter 2",165);button(692,603,"P    Firing range",195);
        button(906,603,"N    Night shift",195);button(304,603,"F    Free roam",187);txt(75,687,16,"G    Characters         F1    Controls");
    }else if(mode==6){
        txt(70,94,15,"FREE ROAM    /    TEST MAP",orange,2);
        txt(68,160,52,"Germany");
        txt(70,219,18,"18 destinations  /  10,486 km² grid",muted);
        txt(70,361,38,germany::hubs[selection].name);
        txt(70,414,18,"Arrow keys    Select city");
        txt(70,452,18,"M    Close map");
        button(70,515,"ENTER    Fast travel",231);
        rect(560,36,684,648,ink,.91);
        for(int i=-7;i<=6;i++)rect(907+i*40,65,1,584,0x354158);
        for(int j=-4;j<=14;j++)rect(627,193+j*30.5f,521,1,0x354158);
        for(int n=0;n<germany::count;n++){
            auto h=germany::hubs[n];float u=907+h.i*2,v=193+h.j*1.22f;
            unsigned c=n==selection?orange:ivory;
            rect(u-5,v-5,10,10,c);
            bool left=n==4||n==0||n==14||n==17;
            txt(u+(left?-87:10),v+5,14,h.name,c);
        }
        rect(903+x/256*2,189+z/256*1.22f,8,8,0x47eed1);
        txt(590,661,14,"Teal   Your location       Orange   Destination",muted);
    }else if(mode==1){
        if(episode.active()){
            auto step=episode.step();
            auto hub=germany::hubs[selection];
            int meters=int(ceilf(hypotf(tx-x,tz-z)));
            rect(36,34,495,150,ink,.91);rect(36,34,5,150,orange);
            std::string name=episode.race()?"TIME TRIAL   /   "+std::to_string(episode.gate+1)+" of 6     "+std::to_string(int(episode.elapsed*10)/10)+" s":
                (episode.beat<4?std::string("02    BREMEN    /    ")+(episode.branch?"NIKO":"MARA"):"03    BERLIN    /    FRANKLIN");
            txt(55,64,15,name,orange);
            txt(55,97,23,step.mission);txt(55,127,16,step.line,muted);
            txt(55,161,15,episode.race()?"T   Cancel":driving?"Stop and press E to get out":meters<=3?"X   Inspect":"Follow the marker",orange);
            map(x-hub.i*256,z-hub.j*256,yaw,tx-hub.i*256,tz-hub.j*256,t);
            rect(36,455,190,36,ink,.9f);txt(49,479,15,"GOAL   "+std::to_string(meters)+" m",orange);
        }else if(roam){
            auto h=germany::hubs[selection];
            rect(36,34,441,119,ink,.76f);
            txt(55,64,15,"FREE ROAM   /   "+std::string(stage==0?"MARA":stage==1?"NIKO":"FRANKLIN"),orange);
            txt(55,100,24,std::string(h.name)+"   "+std::to_string(int(hypotf(x-h.i*256,z-h.j*256)))+" m");
            txt(55,132,15,"M   Map     1 / 2 / 3   Character     T   Time trial",muted);
            float u=remainderf(x,256),v=remainderf(z,256);
            if(germany::town(roundf(x/256),roundf(z/256))>=0)map(u*.76f,v*.76f,yaw,0,0,t);
            else{
                rect(36,494,190,190,ink,.9);
                rect(126,494,10,190,0x526279);rect(36,584,190,10,0x526279);
                rect(127+u*.69f,585+v*.69f,8,8,ivory);
            }
            txt(40,481,16,"N   /   North");
        }else{
        const char* goals[]={"Pick up the package","Take the package to the port","Get the car back","Drive to the port","Find the ledger","Meet the others at the quay","At the quay"};
        const char* beats[]={"Last job of the night.","That rattle... Dock shift tags!","Who's driving my crew's car?","My brother's on the list? He's missing.","My cartel pays the missing.","They're paying the dead. Again.","The numbers match."};
        int s=std::clamp(stage,0,6);
        unsigned accent=s<2?orange:s<4?0x80ccff:ivory;
        rect(36,34,430,119,ink,.78f);rect(36,34,5,119,accent);
        txt(56,63,14,s<2?"01   /   MARA":s<4?"02   /   NIKO":"03   /   FRANKLIN",accent,1);
        txt(56,98,24,goals[s],ivory,-.6f);
        txt(56,130,15,beats[s],muted);
        map(x,z,yaw,tx,tz,t);
        rect(36,455,190,36,ink,.9f);
        txt(49,479,15,"GOAL   "+std::to_string(int(std::round(std::hypot(tx-x,tz-z))))+" m",orange);
        txt(198,479,15,"N");
        }
        if(episode.finish>0){
            rect(368,192,544,62,ink,.92);
            auto seconds=[](float n){return std::to_string(int(n)) + "." + std::to_string(int(n*10)%10)+" s";};
            txt(398,232,21,"Finish    "+seconds(episode.elapsed)+"      Best    "+seconds(episode.record),orange);
        }
        if(body.fallen){
            rect(529,615,222,46,ink,.91);txt(558,646,18,"Z    Get up",orange);
        }else if(driving||nearCar){
            rect(545,616,190,44,ink,.89f);
            txt(565,645,17,driving?(fabs(speed)>=2?"Slow down":"E    Get out"):"E    Get in");
        }
        if(driving){
            rect(1054,610,190,74,ink,.85f);
            txt(1070,663,40,std::to_string(int(std::abs(speed)*3.6f)));
            txt(1172,661,16,"KM/H",orange);
        }else{
            if(!practice.armed && !body.fallen && !nearCar && t<8.f){rect(870,645,374,39,ink,.85f);
            txt(887,671,14,"WASD   Move     SHIFT   Sprint     ESC   Pause");}
        }
    }else if(mode==2){
        txt(78,245,18,practice.yard?"FIRING RANGE":roam?"FREE ROAM":"ZERO CARGO",orange,3);txt(74,335,76,"PAUSED");
        button(78,394,"ENTER    Resume",200);txt(78,491,20,"R    Restart prologue");txt(78,538,20,"Q    Quit");txt(78,585,20,"H    Main menu");txt(78,632,20,"F1    Controls");
    }else if(mode==12){
        struct Note{const char *title,*line,*reply;};
        static const Note notes[]={
            {"The Notch","Keeper: I filed every tag myself. There were two of this one.",
             "Mara: Two men with one number? Show me the crate."},
            {"The False Bottom","A receipt is taped under the spare tire. Two child seats, paid in cash.",
             "Niko: My brother doesn't even have a license. Who drove his car?"},
            {"Sample 17","A strip of film lies among the beans. There's a date on the edge.",
             "The photo was taken three weeks after Anton supposedly died."},
            {"In the Back Seat","A girl holds a tape to the window. The driver wears Anton's ring.",
             "A child wrote on the back: For Uncle Niko. At Nordtor."},
            {"The Recording","Anton: If you hear this, shut down the small transmitter in Berlin.",
             "Franklin: I know that frequency. We used to talk prices on it."},
            {"Two Seconds","Franklin cuts the signal. Two seconds later, he hears the address again.",
             "The relay was just an echo. The signal comes from the radio station."},
            {"Return Channel","A second line blinks beneath the tower. A woman whispers Franklin's name.",
             "Voice: Leave the cable in. Come alone to the western crossroads."},
            {"The Witness","Mother: The wages were bait. A withdrawal gives away your address.",
             "Franklin: I sent the first payment. I thought I was helping you."}};
        auto n=notes[episode.beat?episode.beat+1:episode.branch];
        txt(78,187,17,episode.beat<4?"BREMEN    /    RÖSTEREI 17":"BERLIN    /    CHANNEL 09",orange,2);
        txt(76,272,54,n.title);txt(78,330,21,n.line);txt(78,371,21,n.reply,muted);
        button(78,450,episode.beat==3?"ENTER    Go to Berlin":"ENTER    Continue",284);
    }else if(mode==9){
        txt(78,187,17,"03    /    BERLIN     +     CHANNEL 09",orange,2);
        txt(76,272,58,"The Last Line");
        txt(78,330,21,"The address on the tape is a trap. For the first time, Anton makes contact.");
        txt(78,369,21,episode.branch?"The buyer is listening. Niko still has the money.":"The press is waiting for proof. They already know Mara's name.");
        button(78,440,"1    Warn witness",220);button(320,440,"2    Answer Anton",244);
    }else if(mode==10||mode==11){
        txt(78,211,18,"ENDING    /    CHANNEL 09",orange,2);
        txt(76,300,58,mode==10?"Three Empty Chairs":"The Voice");
        txt(78,360,21,mode==10?"The apartment is empty when the men arrive. Mother and child are safe.":"Anton whispers a name. Niko recognizes his own club's accountant.");
        txt(78,400,21,mode==10?"A fourth shift tag lies on the kitchen table. It belongs to Franklin.":"Then the line clicks. The fake address fooled no one.");
        button(78,475,"ENTER    Free roam in Berlin",335);
    }else if(mode==3){
        txt(78,208,18,"MARA    /    NIKO    /    FRANKLIN",orange,2);
        txt(74,286,61,"AT THE QUAY");
        txt(78,342,22,"The numbers on Mara's tags match Niko's list.");
        txt(78,378,22,"Franklin knows the accounts. Together, they have proof.");
        button(78,437,"1    Publish",221);
        button(320,437,"2    Sell",179);
        txt(78,535,17,"Give the families a lead or fund the search for Niko's brother?",muted);
    }else{
        txt(78,223,18,"END OF PROLOGUE",orange,2);
        txt(74,308,61,mode==4?"THE NAMES":"THE PRICE");
        txt(78,365,22,mode==4?"By morning, the whole city knows the names of the missing.":"Niko has the money for the search. The buyer has the only copy.");
        txt(78,402,22,mode==4?"A message flashes on Mara's phone. \"We know who you are.\"":"By evening, the night shift account is gone.");
        button(78,471,"ENTER    Go to Bremen",275);
    }
    glColor3f(1,1,1);
}

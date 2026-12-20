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
    rect(36,494,190,190,ink,.91f);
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
    glPushMatrix();glTranslatef(131+x*.89f,589+z*.89f,0);glRotatef(yaw*57.29578f,0,0,1);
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
    if(mode!=1){
        glBegin(GL_QUADS);
        color(ink,.94f);glVertex2f(0,0);glVertex2f(0,720);
        color(ink,mode==0?0.f:.45f);glVertex2f(1160,720);glVertex2f(1160,0);glEnd();
        if(mode!=0)rect(0,0,1280,720,ink,.34f);
    }
    rect(1049,34,195,34,ink,.81f);
    txt(1061,56,14,high?"F2   PLUS":"F2   LITE",orange);
    txt(1161,56,14,fps?std::to_string(fps)+" FPS":"-- FPS");
    if(mode==0){
        rect(72,322,56,4,orange);
        txt(144,330,15,"HAMBURG   /   NEBELWERDER",ivory,3);
        txt(69,402,69,"THE",orange,-3);
        txt(62,505,134,"FALLEN",ivory,-7);
        txt(74,552,21,"PROLOG   /   NULLFRACHT",ivory,2);
        button(74,603,"ENTER    Nullfracht",209);
        button(304,603,"F    Freie Fahrt",187);
    }else if(mode==6){
        txt(70,94,15,"FREIE FAHRT    /    TESTKARTE",orange,2);
        txt(68,160,52,"Deutschland");
        txt(70,219,18,"16 Landeshauptstädte im Modell",muted);
        txt(70,361,38,germany::hubs[selection].name);
        txt(70,414,18,"Pfeiltasten    Ort auswählen");
        txt(70,452,18,"M    Karte schließen");
        button(70,515,"ENTER    Schnellreise",231);
        rect(560,36,684,648,ink,.91);
        for(int i=-7;i<=6;i++)rect(907+i*40,65,1,584,0x354158);
        for(int j=-3;j<=15;j++)rect(627,165+j*32,521,1,0x354158);
        for(int n=0;n<germany::count;n++){
            auto h=germany::hubs[n];float u=907+h.i*40,v=165+h.j*32;
            unsigned c=n==selection?orange:ivory;
            rect(u-5,v-5,10,10,c);
            bool left=n==4||n==0||n==14;
            txt(u+(left?-87:10),v+5,14,h.name,c);
        }
        rect(903+x/256*40,161+z/256*32,8,8,0x47eed1);
        txt(590,661,14,"Türkis   Deine Position       Orange   Reiseziel",muted);
    }else if(mode==1){
        if(roam){
            auto h=germany::hubs[selection];
            rect(36,34,441,119,ink,.88f);
            txt(55,64,15,"FREIE FAHRT   /   "+std::string(stage==0?"MARA":stage==1?"IVO":"SOL"),orange);
            txt(55,100,24,std::string(h.name)+"   "+std::to_string(int(hypotf(x-h.i*256,z-h.j*256)))+" m");
            txt(55,132,15,"M   Karte & Schnellreise       1 / 2 / 3   Figur",muted);
            float u=remainderf(x,256),v=remainderf(z,256);
            if(germany::town(roundf(x/256),roundf(z/256))>=0)map(u*.76f,v*.76f,yaw,0,0,t);
            else{
                rect(36,494,190,190,ink,.9);
                rect(126,494,10,190,0x526279);rect(36,584,190,10,0x526279);
                rect(127+u*.69f,585+v*.69f,8,8,ivory);
            }
            txt(40,481,16,"N   /   Norden");
        }else{
        const char* goals[]={"Hol das Paket ab","Bring das Paket zum Hafen","Stiehl den Wagen","Fahr zum Hafen","Such die Abrechnung","Triff die anderen am Kai","Am Kai"};
        const char* beats[]={"Letzter Auftrag vor Feierabend.","Das Klappern ... Schichtmarken vom Hafen!","Mein Geld soll in der Sonnenblende sein.","Mein Bruder auf der Liste? Er ist verschollen.","Wem zahlt das Kartell diesen Lohn?","Sie bezahlen die Toten. Schon wieder.","Die Nummern stimmen überein."};
        int s=std::clamp(stage,0,6);
        unsigned accent=s<2?orange:s<4?0x80ccff:ivory;
        rect(36,34,430,119,ink,.87f);rect(36,34,5,119,accent);
        txt(56,63,14,s<2?"01   /   MARA":s<4?"02   /   IVO":"03   /   SOL",accent,1);
        txt(56,98,24,goals[s],ivory,-.6f);
        txt(56,130,15,beats[s],muted);
        map(x,z,yaw,tx,tz,t);
        rect(36,455,190,36,ink,.9f);
        txt(49,479,15,"ZIEL   "+std::to_string(int(std::round(std::hypot(tx-x,tz-z))))+" m",orange);
        txt(198,479,15,"N");
        }
        if(driving||nearCar){
            rect(545,616,190,44,ink,.89f);
            txt(565,645,17,driving?"E    Aussteigen":"E    Einsteigen");
        }
        if(driving){
            rect(1054,610,190,74,ink,.85f);
            txt(1070,663,40,std::to_string(int(std::abs(speed)*3.6f)));
            txt(1172,661,16,"KM/H",orange);
        }else{
            rect(870,645,374,39,ink,.85f);
            txt(887,671,14,"WASD   Gehen     SHIFT   Sprint     ESC   Pause");
        }
    }else if(mode==2){
        txt(78,245,18,roam?"FREIE FAHRT":"NULLFRACHT",orange,3);txt(74,335,76,"PAUSE");
        button(78,394,"ENTER    Weiter",200);txt(78,491,20,"R    Prolog neu starten");txt(78,538,20,"Q    Beenden");
    }else if(mode==3){
        txt(78,208,18,"MARA    /    IVO    /    SOL",orange,2);
        txt(74,286,61,"AM KAI");
        txt(78,342,22,"Die Nummern auf Maras Marken passen zu Ivos Liste.");
        txt(78,378,22,"Sol kennt die Konten. Zusammen haben sie den Beweis.");
        button(78,437,"1    Veröffentlichen",221);
        button(320,437,"2    Verkaufen",179);
        txt(78,535,17,"Eine Spur für die Familien oder Geld für die Suche nach Ivos Bruder?",muted);
    }else{
        txt(78,223,18,"ENDE DES PROLOGS",orange,2);
        txt(74,308,61,mode==4?"DIE NAMEN":"DER PREIS");
        txt(78,365,22,mode==4?"Am Morgen kennt die ganze Stadt die Namen der Vermissten.":"Ivo hat das Geld für die Suche. Der Käufer hat die einzige Kopie.");
        txt(78,402,22,mode==4?"Auf Maras Telefon blinkt eine Nachricht. »Wir wissen, wer du bist.«":"Am Abend ist das Konto der Nachtschicht gelöscht.");
        button(78,471,"ENTER    Erneut spielen",244);
    }
    glColor3f(1,1,1);
}

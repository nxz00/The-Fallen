#pragma once
using fallen_port::Port;
inline void dockScene(){
    static GLuint list=0;
    if(list){glCallList(list);return;}
    list=glGenLists(1);glNewList(list,GL_COMPILE);
    glBegin(GL_TRIANGLES);
    Port p{true};
    p.flat(0x356173,-160,160,-.6,-135,80);
    for(int k=0;k<1100;k++){
        float x=p.randn(180)-90,z=-9-p.randn(74);
        p.flat(p.randn(4)?0x47717d:0xc38d66,x,x+.2f+.1f*p.randn(45),-.58,z,z+.08f);
    }
    for(int i=-8;i<=8;i++){
        float x=i*9.f,h=3+p.randn(14);
        p.box(0x445063,x,x+8,-1,h,-65,-56);
        for(float y=2;y<h-1;y+=2)for(int j=0;j<5;j++)
            p.face(p.randn(3)?0x263344:0xf7b15b,x+.5+j*1.5,x+1.4+j*1.5,y,y+.7,-55.97);
    }
    p.box(0x605e65,-53,53,-1,.0,-8,18);
    for(int i=-15;i<=15;i++){
        float x=i*3;
        p.flat(0x343743,x,x+.04,.01,-8,16);
        p.flat(0xe4b65b,x,x+1.7,.02,-7.95,-7.78);
    }
    for(int s:{-1,1}){
        sites::site(2,s*25,-4);
        for(int i=0;i<5;i++){
            float x=s*(10+i*3);
            for(int j=0;j<=i%3;j++){
                float h=j*2.5;
                p.box((i+j)%2?0x376773:0xa74732,x-1.36,x+1.36,h,h+2.49,-7,0);
                for(float dx:{-1.19f,-.5f,.5f,1.19f})p.box(0x283740,x+dx,x+dx+.075,h,h+2.48,0,.065);
            }
        }
        for(int k=0;k<6;k++){
            float x=s*(7.8f+k*2.8f);
            p.box(0xf4a43b,x,x+.27,0,1.1,3,3.3);
            p.box(0x38313c,x-.01,x+.28,.5,.75,2.99,3.31);
        }
    }
    sites::site(2,0,0);
    glEnd();glEndList();
}
inline void dockMotion(const Shift &job,float time){
    Port p{true};
    float x=job.cargo(),y=7.85f-3.6f*cosf(job.angle);
    y+=(1.04f-y)*job.drop*job.drop*(3-2*job.drop);
    float tx=job.cart,b=job.bay();
    glBegin(GL_TRIANGLES);
    // A harbour tug with a wheelhouse and navigation lights.
    float keel=std::fmod(time*1.7f,68.f)-34.f;
    float swell=.14f*sinf(time*1.5f);
    p.box(0x24364a,keel-5,keel+5,-1,1+swell,-24,-20);
    p.box(0xb24b2c,keel-5,keel+5,.67+swell,1+swell,-24,-20);
    p.box(0xdac393,keel-2,keel+1,1+swell,2.77+swell,-23,-21);
    p.box(0x203b49,keel-2.1,keel+1.1,2+swell,2.66+swell,-23.1,-20.9);
    p.box(0xfde5ab,keel-2.2,keel+1.2,2.66+swell,2.87+swell,-23.3,-20.7);
    p.box(0x353544,keel-.6,keel-.48,2.87+swell,4.7+swell,-22,-21.9);
    p.box(0xff9f50,keel-.65,keel-.4,4.61+swell,4.81+swell,-22,-21.82);
    for(int k=0;k<8;k++){
        float l=keel-5-k*.84f;
        p.flat(0xa6c8c0,l,l+.64,-.53,-20.4+k*.14,-20+k*.14);
    }
    p.box(0xeab047,tx-1,tx+1,7.88,8.52,-1,1);
    for(float a:{-.73f,.73f})for(float z:{-.69f,.69f}){
        float t=tx+a;
        p.quad(0x171f29,{t-.035f,7.9f,z},{t+.035f,7.9f,z},{x+a+.035f,y+1,z},{x+a-.035f,y+1,z});
    }
    unsigned paint=job.east?0xc76531:0x187687;
    p.box(paint,x-1.63,x+1.63,y-1,y+1,-1,1);
    for(int k=-7;k<=7;k++){
        float u=x+k*.205f;
        p.box(paint,u-.04,u+.04,y-.89,y+.89,1,1.045);
    }
    for(float a:{-1.f,1.f}){
        p.box(0x213341,x-1.66,x+1.66,y+a-.07,y+a+.07,-1.05,1.06);
        p.box(0xffbf55,x+a*1.59-.06,x+a*1.59+.06,y-.99,y+.99,1,1.08);
    }
    p.face(0xffd385,x-.45,x+.45,y-.27,y+.27,1.06);
    p.face(0x172b39,x-.37,x+.37,y-.15,y+.15,1.07);
    unsigned mark=job.aligned()?0x48ffd1:0xffae38;
    for(float s:{-1.f,1.f}){
        p.flat(mark,b-2,b+2,.055,s*1.47-.1,s*1.47+.1);
        p.flat(mark,b+s*2-.1,b+s*2+.1,.055,-1.47,1.47);
    }
    glEnd();
    if(job.phase==Shift::Escape){
        glPushMatrix();glTranslatef(job.runner,.06,2.4);glRotatef(-90,0,1,0);
        person(1,job.runner*2.7f,job.running?1:0,.45f);
        glPopMatrix();
    }
}
inline void dockHud(const Shift &s,float t){
    using namespace fallen_hud;
    static Font f;
    auto text=[&](float x,float y,float size,std::string str,unsigned c=ivory){f.text(x,y,size,str,c);};
    constexpr unsigned mint=0x70edcb;
    rect(38,32,368,74,ink,.92);rect(38,32,4,74,orange);
    text(55,58,14,s.east?"OSTHAFEN    /    SHIFT  02":"NORDHAFEN    /    SHIFT  01",orange);
    text(55,89,23,s.phase==Shift::Escape?"Break the cordon":s.phase==Shift::Intercept?"Dead air":s.phase<=Shift::Lower?"Precious cargo":"The manifest");
    rect(1084,32,155,52,ink,.94);
    text(1102,66,21,std::to_string(int(ceilf(s.seconds)))+" s   /   ESC",s.seconds<15?0xff7357:ivory);
    rect(152,541,976,148,ink,.95);rect(152,541,976,3,s.warning?0xfe6538:orange);
    if(s.phase==Shift::Intercept){
        text(177,577,19,s.warning?"Wrong band. Patrol closing in.   -4 s":"Two voices on one channel. Match the amber signal.",s.warning?orange:ivory);
        text(177,612,16,"A / D    Channel       W / S    Gain       SPACE    Lock",muted);
        text(177,659,23,"CH 0"+std::to_string(s.channel)+"    GAIN "+std::to_string(s.gain)+"     /     "+std::to_string(s.locks)+" of 2",mint);
        for(int i=0;i<10;i++){
            float x=720+i*38,h=7+4*(1+sinf(i*8+t*4));
            rect(x,660-h,26,h,0x40516a);
            if(i==s.frequency())rect(x,660-17*(1+s.power()),26,17*(1+s.power()),orange);
            if(i==s.channel)rect(x+6,660-17*(1+s.gain),14,17*(1+s.gain),mint);
        }
    }else if(s.phase<=Shift::Lower){
        text(177,579,20,s.phase==Shift::Lower?"Lowering the crate...":s.warning?"Too much sway or off target. Let the load settle.":"The missing payroll is inside. Land the crate on the marked pad.");
        text(177,616,17,"A / D    Move trolley       Release to brake       SPACE    Lower when green",muted);
        rect(177,647,920,4,0x4f5970);
        rect(637+s.bay()*75-51,640,102,18,0xb17b3d);
        rect(632+s.cargo()*75,632,10,35,s.aligned()?mint:ivory);
    }else if(s.phase==Shift::Escape){
        text(177,577,20,s.warning?"Spotted! Back to cover.":"Guide the witness past the searchlight.");
        text(177,610,16,"Hold D to run. Release to hide before the amber beam reaches you.",muted);
        rect(192,648,896,4,0x596778);
        rect(640+(s.beam()-1.12f)*72,632,161,33,0xea893a,.8f);
        rect(635+s.runner*72,627,10,44,mint);
        rect(928,634,6,34,ivory);
        text(952,657,14,"FERRY",mint);
    }else if(s.phase==Shift::Decide){
        text(177,582,21,s.east?"The ferry is ready. Do we keep the witness on board?":"The ledger names the missing workers. It also names our witness.");
        text(177,627,19,"1    Broadcast the ledger now",orange);text(648,627,19,"2    Hide the witness first",mint);
        text(177,665,15,"The harbor feed goes live as soon as you choose.",muted);
    }else{
        text(177,590,22,s.phase==Shift::Lost?"Patrol on the pier. The channel went dark.":s.phase==Shift::Published?"The union has the proof. Our witness has disappeared.":"The witness is safe. The payroll truck got away.");
        text(177,642,18,"R    Retry      ENTER    Other harbor      ESC    Main menu",orange);
    }
}

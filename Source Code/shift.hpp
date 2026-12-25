#pragma once
// Night shift. Receiver, crane and release are deterministic under fixed-step input.
struct Shift {
    enum Phase {Intercept, Lift, Lower, Decide, Published, Sheltered, Lost, Escape};
    Phase phase=Intercept;
    int channel=0,gain=2,locks=0;
    float seconds=75,warning=0,cart=-3.5f,velocity=0,angle=0,omega=0,drop=0;
    bool east=false,running=false;
    float runner=-4,watch=0;
    float beam()const{return 5*cosf(watch*1.35f);}
    bool exposed()const{return fabsf(beam()-runner)<1.12f;}
    int frequency()const{return (east?2:6)-locks*(east?-5:4);}
    int power()const{return locks?(east?3:1):(east?0:4);}
    float bay()const{return east?-3.f:3.f;}
    float cargo()const{return cart+3.6f*sinf(angle);}
    bool aligned()const{return fabsf(cargo()-bay())<.68f&&fabsf(velocity+3.6f*omega*cosf(angle))<.75f;}
    void start(bool reverse){
        *this=Shift{};east=reverse;cart=east?3.5f:-3.5f;
    }
    void action(){
        if(phase==Intercept){
            if(channel==frequency()&&gain==power()){
                warning=0;
                if(++locks==2)phase=Lift;
            }else{seconds=std::max(0.f,seconds-4);warning=1.5f;}
        }else if(phase==Lift){
            if(aligned())phase=Lower;
            else warning=1.25f;
        }
    }
    void tick(float dt,int axis){
        warning=std::max(0.f,warning-dt);
        if(phase==Lower){
            drop=std::min(1.f,drop+dt*.83f);
            if(drop>=1)phase=east?Escape:Decide;
            return;
        }
        if(phase==Escape){
            // During the search, holding still behind the freight is safe.
            while(dt>0){
                float h=std::min(dt,1.f/120);dt-=h;
                watch+=h;seconds=std::max(0.f,seconds-h);
                if(seconds<=0){phase=Lost;return;}
                running=axis>0&&warning<=0;
                if(running){
                    if(exposed()){
                        running=false;runner=std::max(-4.f,runner-1.6f);warning=.85f;
                    }else runner+=h*3.4f;
                }
                if(runner>=4){runner=4;phase=Decide;return;}
            }
            return;
        }
        if(phase>Lift)return;
        seconds=std::max(0.f,seconds-dt);
        if(seconds<=0){phase=Lost;return;}
        if(phase!=Lift)return;
        // Damped pendulum driven by trolley acceleration, including rail end stops.
        while(dt>0){
            float h=std::min(dt,1.f/120);dt-=h;
            float prior=velocity;
            velocity+=std::clamp(3.25f*axis-velocity,-7.f*h,7.f*h);
            cart=std::clamp(cart+velocity*h,-4.25f,4.25f);
            if(fabsf(cart)>=4.25f&&cart*velocity>0)velocity=0;
            omega-=((9.81f/3.6f)*sinf(angle)+1.4f*omega)*h+(velocity-prior)*cosf(angle)/3.6f;
            angle+=omega*h;
        }
    }
};

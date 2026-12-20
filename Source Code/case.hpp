#pragma once
// Follow-up story and local time trial. Coordinates are relative to the hub.
struct Episode {
    int beat=-1, branch=0, gate=-1;
    float elapsed=0,record=0,finish=0;
    bool story()const{return beat>=0;}
    bool race()const{return gate>=0;}
    bool active()const{return story()||race();}
    struct Step{float x,z;const char* mission;const char* line;};
    Step step() const{
        if(race()){
            static const Step course[]={{0,-32,"Nordtor","Straight ahead to the first gate."},
              {32,-32,"Ostkurve","Turn right onto Speicherstraße."},{32,32,"Südkai","Turn right and head south."},
              {-32,32,"Westtor","Turn right past the market."},{-32,0,"Final turn","Turn right for the last gate."},{0,0,"Home stretch","Just 32 meters east!"}};
            return course[gate];
        }
        if(beat==0)return branch?Step{-32,32,"Check the trunk","Anton didn't have any kids."}:
            Step{32,0,"Meet the warehouse keeper","She knows the notches on the tags."};
        static const Step clues[]={
            {-16,-5,"Open the sample crate","Rösterei 17. Two bags, one number."},
            {-32,-32,"Check the negative","The photo shows a child in Anton's car."},
            {0,-64,"Play the tape","Anton's voice. Three weeks after the crash."},
            {32,-32,"Find the relay","Berlin. Someone's looking for the girl's mother."},
            {-16,-5,"Inspect the radio tower","Channel 09 keeps repeating the same address."},
            {-64,0,"Meet the witness","Anton hid us. The traitor is listening."},
            {-32,32,"Open the last line","You can send just one message."}};
        return clues[std::clamp(beat-1,0,6)];
    }
    void start(Game&g,bool sold){
        branch=sold;beat=0;gate=-1;finish=0;
        g=Game{};g.roam=true;g.selection=15;g.travel();g.stage=sold?1:0;
        g.enter();
    }
    void trial(Game&g){
        if(!g.roam||story())return;
        if(race()){gate=-1;return;}
        g.selection=germany::nearest(g.p.x,g.p.z);g.travel();
        gate=0;elapsed=finish=0;
    }
    Goal target(const Game&g)const{
        auto h=germany::hubs[g.selection];auto s=step();
        return {h.i*256+s.x,h.j*256+s.z,g.stage};
    }
    float distance(const Game&g)const{
        auto a=target(g);return hypotf(g.p.x-a.x,g.p.z-a.z);
    }
    void inspect(Game&g){
        if(!story()||g.mode!=1||g.driving||g.height>0||distance(g)>3)return;
        if(beat==7){g.mode=9;return;}
        g.mode=12;
    }
    void advance(Game&g){
        if(g.mode!=12||beat<0||beat>=7)return;
        g.mode=1;
        if(++beat==4){g.selection=3;g.travel();g.stage=2;g.enter();}
    }
    void tick(Game&g,float dt){
        if(g.mode!=1)return;
        finish=std::max(0.f,finish-dt);
        if(!race())return;
        elapsed+=dt;
        if(g.driving&&distance(g)<4.8f&&++gate==6){
            gate=-1;finish=8;
            if(!record||elapsed<record)record=elapsed;
        }
    }
};

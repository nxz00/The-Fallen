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
            static const Step course[]={{0,-32,"Nordtor","Geradeaus bis zum ersten Tor."},
              {32,-32,"Ostkurve","Rechts in die Speicherstraße."},{32,32,"Südkai","Rechts abbiegen und nach Süden."},
              {-32,32,"Westtor","Rechts am Markt vorbei."},{-32,0,"Zielkurve","Rechts zum letzten Tor."},{0,0,"Zielsprint","Noch 32 Meter nach Osten!"}};
            return course[gate];
        }
        if(beat==0)return branch?Step{-32,32,"Prüfe den Kofferraum","Anton hatte doch gar keine Kinder."}:
            Step{32,0,"Triff die Lagerhalterin","Sie erkennt die Kerben auf den Marken."};
        static const Step clues[]={
            {-16,-5,"Öffne die Probenkiste","Rösterei 17. Zwei Tüten, eine Nummer."},
            {-32,-32,"Vergleiche das Negativ","Das Foto zeigt ein Kind in Antons Auto."},
            {0,-64,"Hör die Kassette ab","Antons Stimme. Drei Wochen nach dem Unfall."},
            {32,-32,"Finde den Außensender","Berlin. Jemand sucht die Mutter des Kindes."},
            {-16,-5,"Prüfe den Sendemast","Kanal 09 sendet jedes Mal dieselbe Adresse."},
            {-64,0,"Triff die Zeugin","Anton hat uns versteckt. Der Verräter hört mit."},
            {-32,32,"Öffne die letzte Leitung","Du kannst nur eine Nachricht senden."}};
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

#include <cassert>
#include <algorithm>
#include <cmath>
#include "../Source Code/shift.hpp"
int main(){
    for(bool east:{false,true})for(int hz:{24,60,120}){
        Shift s;s.start(east);
        s.action();assert(s.seconds==71&&s.locks==0);
        for(int i=0;i<2;++i){
            s.channel=s.frequency();s.gain=s.power();s.action();
        }
        assert(s.phase==Shift::Lift);
        s.action();assert(s.phase==Shift::Lift);
        for(int i=0;i<2*hz;++i)s.tick(1.f/hz,east?-1:1);
        assert(fabsf(s.angle)>.05f);
        for(int i=0;i<6*hz;++i)s.tick(1.f/hz,0);
        assert(s.aligned());s.action();s.tick(2,0);
        if(east){
            assert(s.phase==Shift::Escape);
            for(int i=0;i<hz*15&&s.phase==Shift::Escape;i++)s.tick(1.f/hz,s.exposed()?0:1);
        }
        assert(s.phase==Shift::Decide&&s.drop==1);
        s.start(east);s.tick(76,0);assert(s.phase==Shift::Lost);
    }
}

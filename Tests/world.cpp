// g++ -std=c++17 -O2 Tests/world.cpp -o .build/world-test && .build/world-test
#include <cassert>
#include <cstdio>
#include <cmath>
#include <GL/gl.h>

// Observe generated vertices without requiring a display or an OpenGL context.
static unsigned vertices;
static void capture(float x, float y, float z){
    assert(std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z));
    assert(std::abs(x)<=128.1f&&std::abs(z)<=128.1f);
    ++vertices;
}
#define glBegin(x) ((void)0)
#define glEnd() ((void)0)
#define glVertex3f capture
#define glColor3ub(r,g,b) ((void)((r)+(g)+(b)))
#include "../Source Code/world.hpp"

int main(){
    using namespace germany;
    constexpr int width=maxI-minI+1, length=maxJ-minJ+1;
    static_assert(width*length==500*14*19);
    for(int i=minI;i<=maxI;i++)for(int j=minJ;j<=maxJ;j++){
        int slot=cacheIndex(i,j);
        assert(slot>=0&&slot<9);
        if(i>minI&&i<maxI&&j>minJ&&j<maxJ){
            unsigned mask=0;
            for(int u=i-1;u<=i+1;u++)for(int v=j-1;v<=j+1;v++)
                mask|=1u<<cacheIndex(u,v);
            assert(mask==511);
        }
        float x=256*i,z=256*j;
        assert(!solid(x,z));
        for(int s:{-1,1}){
            assert(!solid(x+s*127.9f,z));
            assert(!solid(x,z+s*127.9f));
            assert(solid(x+s*128.1f,z)==!inside(i+s,j));
            assert(solid(x,z+s*128.1f)==!inside(i,j+s));
        }
    }
    for(int n=0;n<count;n++){
        auto h=hubs[n];
        assert(inside(h.i,h.j)&&town(h.i,h.j)==n);
        assert(nearest(h.i*256,h.j*256)==n);
        assert(!solid(h.i*256,h.j*256+12));
        assert(solid(h.i*256+16,h.j*256+16));
    }
    for(bool high:{false,true}){
        for(int i=minI;i<=maxI;i+=39)
            for(int j=minJ;j<=maxJ;j+=48)tile(i,j,high);
        for(auto h:hubs)tile(h.i,h.j,high);
    }
    assert(vertices>0&&vertices%3==0);
    printf("%d tiles, all boundaries and cache slots checked, %u triangles sampled\n",width*length,vertices/3);
}

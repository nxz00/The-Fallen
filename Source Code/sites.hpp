#pragma once
#include <fstream>
#include <vector>
#include <cstring>
namespace sites {
struct Triangle {unsigned char rgb[3]; short xyz[9];};
struct Assets {
    std::vector<Triangle> mesh[3];
    bool good=false;
    Assets(){
        std::ifstream in("Modelle/Standorte.bin",std::ios::binary);
        char magic[4];
        if(!in.read(magic,4)||memcmp(magic,"TF04",4))return;
        for(int i=0;i<3;i++){
            if(i==2){in.close();in.open("Modelle/Portico.bin",std::ios::binary);}
            auto &m=mesh[i];
            unsigned count=0;
            if(!in.read((char*)&count,4)||!count||count>50000)return;
            m.resize(count);
            for(auto &f:m)if(!in.read((char*)f.rgb,3)||!in.read((char*)f.xyz,18))return;
        }
        good=true;
    }
};
inline Assets assets;
inline void site(int kind,float x,float z){
    for(auto &f:assets.mesh[kind]){
        glColor3ub(f.rgb[0],f.rgb[1],f.rgb[2]);
        for(int k=0;k<9;k+=3)glVertex3f(x+f.xyz[k]*.002f,f.xyz[k+1]*.002f,z+f.xyz[k+2]*.002f);
    }
}
}

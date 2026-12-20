#pragma once
#include <GL/gl.h>
#include <cstdint>
#include <fstream>
#include <vector>

namespace barrier {
inline GLuint compile(){
    std::ifstream file("Modelle/CC0/Barrier.bin",std::ios::binary);
    auto word=[&](){
        unsigned char bytes[2]={};
        file.read(reinterpret_cast<char*>(bytes),2);
        return unsigned(bytes[0])+256u*bytes[1];
    };
    if(word()!=0x4142 || word()!=0x3152)return 0; // BAR1
    unsigned count=word(),faces=word();
    if(!file || !count || !faces)return 0;
    struct Vertex {float x,y,z; GLubyte rgb[3];};
    std::vector<Vertex> vertices(count);
    auto metres=[&](){return std::int16_t(word())*.001f;};
    for(auto &v:vertices){
        v.x=metres();v.y=metres();v.z=metres();
        if(!file.read(reinterpret_cast<char*>(v.rgb),3))return 0;
    }
    std::vector<unsigned> indices(faces*3);
    for(auto &index:indices){
        index=word();
        if(!file || index>=count)return 0;
    }
    GLuint list=glGenLists(1);
    if(!list)return 0;
    glNewList(list,GL_COMPILE);
    glBegin(GL_TRIANGLES);
    for(auto index:indices){
        const auto &v=vertices[index];
        glColor3ubv(v.rgb);
        glVertex3f(v.x,v.y,v.z);
    }
    glEnd();
    glEndList();
    return list;
}
inline void draw(){
    static const GLuint list=compile();
    if(list)glCallList(list);
}
}

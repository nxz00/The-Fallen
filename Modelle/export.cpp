#define FALLEN_EXPORT
#include "../Source Code/models.hpp"
#include <fstream>
#include <set>
#include <map>
#include <array>
#include <string>
namespace fallen_mesh {
std::ofstream obj,mtl;
std::set<int> colors;
std::map<std::array<float,3>,int> vertices;
void emit(int rgb,V a,V b,V c){
    if(colors.insert(rgb).second) mtl<<"newmtl m"<<rgb<<"\nKd "<<(rgb>>16)/255.f<<" "<<((rgb>>8)&255)/255.f<<" "<<(rgb&255)/255.f<<"\n";
    std::string face="f";
    for(auto p:{a,b,c}){
        auto result=vertices.emplace(std::array<float,3>{p.x,p.y,p.z},vertices.size()+1);
        if(result.second) obj<<"v "<<p.x<<" "<<p.y<<" "<<p.z<<"\n";
        face+=" "+std::to_string(result.first->second);
    }
    obj<<"usemtl m"<<rgb<<"\n"<<face<<"\n";
}
}
int main(){
    using namespace fallen_mesh;
    int i=0;
    for(std::string name:{"Mara","Niko","Franklin","Mistral"}){
        colors.clear(); vertices.clear();
        obj.open(name+".obj"); mtl.open(name+".mtl");
        obj<<"mtllib "<<name<<".mtl\no "<<name<<"\n";
        if(i==3) car(0); else person(i,0,0);
        ++i;
        obj.close();mtl.close();
        if(!obj||!mtl)return 1;
    }
}

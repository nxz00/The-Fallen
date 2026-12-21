#pragma once
inline GLuint roomMaps[4]{};
inline bool loadRoomMaps(){
    const char* paths[]={"Private/Oak.png","Private/Lime.png","Private/Steel.png"};
    for(int i=1;i<=3;i++)if(!(roomMaps[i]=evening::Sun::material(paths[i-1])))return false;
    return true;
}
inline void roomMaterial(int id){
    glMultiTexCoord1f(GL_TEXTURE1,float(id));
    if(!id){
        glDisable(GL_TEXTURE_GEN_S);glDisable(GL_TEXTURE_GEN_T);
        glDisable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,0);return;
    }
    glEnable(GL_TEXTURE_2D);glBindTexture(GL_TEXTURE_2D,roomMaps[id]);
    GLfloat u[]={.68f,.13f,.39f,0},v[]={0,.86f,.76f,0};
    glTexGeni(GL_S,GL_TEXTURE_GEN_MODE,GL_OBJECT_LINEAR);
    glTexGeni(GL_T,GL_TEXTURE_GEN_MODE,GL_OBJECT_LINEAR);
    glTexGenfv(GL_S,GL_OBJECT_PLANE,u);glTexGenfv(GL_T,GL_OBJECT_PLANE,v);
    glEnable(GL_TEXTURE_GEN_S);glEnable(GL_TEXTURE_GEN_T);
}

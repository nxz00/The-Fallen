#pragma once
namespace evening {
constexpr const char* flatVertex=R"(#version 120
varying vec2 uv;
void main(){gl_Position=gl_Vertex; uv=gl_Vertex.xy*.5+.5;}
)";
constexpr const char* liteFragment=R"(#version 120
uniform sampler2DShadow depth;
uniform sampler2D grain;
uniform float farClip,blue,actor;
uniform vec3 camera;
uniform vec4 lamps;
varying vec3 world,shadow,soft;
void main(){
    vec3 n=normalize(cross(dFdx(world),dFdy(world)));
    if(actor>.5 && dot(soft,soft)>.01)n=normalize(soft);
    float edge=max(abs(shadow.x-.5),abs(shadow.y-.5));
    float l=mix(shadow2D(depth,shadow-vec3(0.,0.,.00044)).r,1.,smoothstep(.425,.495,edge));
    float diffuse=max(0.,dot(n,vec3(.21,.52,-.82)));
    vec3 c=gl_Color.rgb;
    float z=1./gl_FragCoord.w;
    float g=texture2D(grain,(world.xz+world.y)*.105).r-.5;
    float sun=max(0.,dot(normalize(world-camera),vec3(.21,.14,-.96)));
    if(abs(world.y)<.006&&c.b>c.g){
        c=vec3(.27,.295,.33)+g*.123;
        c+=vec3(.43,.29,.145)*l*pow(sun,12.);
    }
    c=mix(vec3(dot(c,vec3(.23,.66,.11))),c,.75)+g*.035;
    c*=mix(vec3(.58,.65,.76),vec3(1.25,1.03,.86),l*(.25+diffuse));
    c*=mix(vec3(1.),vec3(.38,.54,.8),blue);
    vec2 d=world.xz-lamps.xy;
    float a=dot(d,lamps.zw);
    if(a>1.7 && a<31.)
        c+=vec3(.55,.48,.39)*(1.-smoothstep(.06,.3,length(vec2(dot(d,lamps.w*vec2(1.,0.)-vec2(0.,lamps.z)),world.y-.5))/a))*(1.-a/31.);
    vec3 mist=mix(vec3(.66,.68,.72)+vec3(.36,.14,0.)*pow(sun,10.),vec3(.19,.28,.36),blue);
    gl_FragColor=vec4(mix(c,mist,clamp(z/farClip,0.,1.)),gl_Color.a);
})";
constexpr const char* simpleSky=R"(#version 120
uniform sampler2D field;
uniform vec3 settings;
varying vec2 uv;
void main(){
    float h=max(0.,uv.y-.57);
    vec2 offset=vec2(uv.x-.5-.52*tan(clamp(settings.x,-1.45,1.45))-.11,uv.y-.74);
    float d=length(offset*vec2(1.77,1.));
    float glow=1./(1.+d*12.);
    float cloud=texture2D(field,vec2(.036,.105)*uv+settings.z*.00005).r;
    vec3 col=mix(vec3(.94,.73,.53),vec3(.23,.36,.53),min(1.,h*2.6))+.15*(cloud-.5);
    col+=vec3(.91,.67,.29)*(glow+1.-smoothstep(.018,.021,d));
    gl_FragColor=vec4(mix(col,vec3(.235,.31,.38)-h*.36+.052*cloud,settings.y),1.);
})";
constexpr const char* cloudFragment=R"(#version 120
uniform sampler2D field;
uniform vec3 settings;
varying vec2 uv;
void main(){
    float angle=settings.x;
    float blue=settings.y;
    vec2 p=uv-vec2(.5,.595);
    vec3 ray=normalize(vec3(p.x*1.77,p.y,-.96));
    ray.xz=mat2(cos(angle),sin(angle),-sin(angle),cos(angle))*ray.xz;
    float dist=length(ray-normalize(vec3(.22,.15,-1.)));
    float h=max(.04,ray.y);
    vec2 q=ray.xz/(h+.13)*.009+settings.z*.000038;
    float value=.5*texture2D(field,q).r+.26*texture2D(field,q*2.15).r+
        .14*texture2D(field,q*4.5).r+.07*texture2D(field,q*9.).r+.03*texture2D(field,q*22.).r;
    float cloud=smoothstep(.35,.68,value);
    vec3 dusk=mix(vec3(1.,.73,.46),vec3(.21,.32,.41),blue);
    vec3 top=mix(vec3(.19,.34,.49),vec3(.035,.07,.155),blue);
    vec3 col=mix(dusk,top,smoothstep(-.05,.48,ray.y));
    col=mix(col,mix(vec3(.44,.42,.415),vec3(.09,.15,.22),blue)+.15*value,cloud*.74);
    col+=mix(vec3(1.,.71,.32),vec3(.095,.12,.17),blue)*
        (.44*exp(-dist*5.)+.72*exp(-dist*25.)+1.-smoothstep(.019,.024,dist))*(1.-cloud*.46);
    gl_FragColor=vec4(col,1.);
})";
constexpr const char* filmFragment=R"(#version 120
uniform sampler2D field;
uniform vec3 settings;
varying vec2 uv;
void main(){
    vec2 stepUV=settings.xy;
    vec3 c=texture2D(field,uv).rgb;
    vec3 x=texture2D(field,uv+vec2(stepUV.x,0.)).rgb+texture2D(field,uv-vec2(stepUV.x,0.)).rgb;
    vec3 y=texture2D(field,uv+vec2(0.,stepUV.y)).rgb+texture2D(field,uv-vec2(0.,stepUV.y)).rgb;
    vec3 blurred=(x+y)*.25;
    c=mix(c,blurred,.42*smoothstep(.055,.34,length(c-blurred)));
    vec3 halo=vec3(0.);
    for(int j=0;j<6;j++){
        float a=float(j)*1.047;
        halo+=max(vec3(0.),texture2D(field,uv+vec2(cos(a),sin(a))*stepUV*6.).rgb-.69);
    }
    c+=halo*.082;
    vec2 off=uv-.5;
    c*=1.035-.59*dot(off,off);
    c=(c-.4)*1.055+.4;
    gl_FragColor=vec4(c,1.);
})";
}

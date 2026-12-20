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
uniform sampler2D panorama;
uniform vec3 settings,lens;
varying vec2 uv;
void main(){
    vec2 p=(uv*2.-1.)*vec2(1.777778,1.)*lens.y;
    float horizon=p.y*cos(lens.x)+sin(lens.x);
    float forward=cos(lens.x)-p.y*sin(lens.x);
    float a=atan(p.x,forward)+settings.x;
    float b=asin(clamp(horizon*inversesqrt(1.+dot(p,p)),-1.,1.));
    vec2 st=vec2(.565+a*.159155+settings.z*.000008,clamp(.507-max(0.,b)*.31831,.002,.507));
    vec3 sky=texture2D(panorama,st).rgb;
    if(lens.z<.5)sky=mix(vec3(1.,.72,.47),vec3(.23,.36,.53),smoothstep(0.,.57,b));
    float glow=pow(max(0.,cos(a-.24)),18.)*exp(-abs(b-.085)*4.);
    vec3 warm=sky*vec3(1.09,.98,.89)+vec3(.41,.19,.055)*glow;
    vec3 cool=sky*vec3(.23,.38,.62)+vec3(.035,.058,.12);
    gl_FragColor=vec4(mix(warm,cool,settings.y),1.);
})";
constexpr const char* cloudFragment=simpleSky;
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

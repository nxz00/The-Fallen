import * as T from 'three';
import {OrbitControls} from 'three/addons/controls/OrbitControls.js';
import R from '@dimforge/rapier3d-compat';

await R.init();
const world = new R.World({x:0,y:-9.81,z:0});
world.timestep = 1/120;
world.numSolverIterations = 10;
const scene = new T.Scene(), camera = new T.PerspectiveCamera(42,1,.05,110);
scene.background = new T.Color(0xffdfb8);
scene.fog = new T.FogExp2(0xffdfb8,.031);
const renderer = new T.WebGLRenderer({antialias:true});
renderer.setPixelRatio(Math.min(devicePixelRatio,1.6));
renderer.shadowMap.enabled = true;
renderer.shadowMap.type = T.PCFShadowMap;
document.body.append(renderer.domElement);
function resize(){
    camera.aspect = innerWidth/innerHeight;
    camera.updateProjectionMatrix();
    renderer.setSize(innerWidth,innerHeight);
}
addEventListener('resize',resize);
resize();
const controls = new OrbitControls(camera,renderer.domElement);
controls.enablePan = false;
controls.minDistance = 3;
controls.maxDistance = 24;
controls.maxPolarAngle = Math.PI*.485;
controls.target.set(0,2.4,0);
camera.position.set(5,5.6,9);
scene.add(new T.HemisphereLight(0xfff5dc,0x839caa,1.65));
const sun = new T.DirectionalLight(0xffe6bc,2.35);
sun.position.set(-6,10,5);
sun.castShadow = true;
sun.shadow.mapSize.set(512,512);
Object.assign(sun.shadow.camera,{left:-14,right:14,top:10,bottom:-10});
sun.shadow.normalBias = .018;
scene.add(sun);

const cube = new T.BoxGeometry(), materials = new Map();
function mesh(geometry,color,x,y,z,parent=scene){
    if(!materials.has(color))materials.set(color,new T.MeshStandardMaterial({color}));
    const m = new T.Mesh(geometry,materials.get(color));
    m.position.set(x,y,z);
    m.receiveShadow = m.castShadow = z>=-5;
    parent.add(m);
    return m;
}
function box(x,y,z,w,h,d,color,parent){
    const m = mesh(cube,color,x,y,z,parent);
    m.scale.set(w,h,d);
    return m;
}
function slab(x,y,w,h){
    box(x,y,0,w,h,10,0x909394);
    world.createCollider(R.ColliderDesc.cuboid(w/2,h/2,5).setTranslation(x,y,0).setFriction(.84));
}
slab(4,-.5,36,1);
slab(-7,1.2,12,2.4);
for(let i=0;i<11;i++){
    const x=-.8+.4*i, h=(11-i)*.2;
    slab(x,h/2,.4,h);
    for(const z of [-4.6,4.6])box(x,h+.005,z,.39,.01,.32,0xf1ad35);
}
box(0,-1.15,0,120,.25,120,0x296278);
for(let i=0;i<90;i++)box(35*Math.sin(i*44),-1.02,-6-i*.3,1+i%5,.01,.08,0x588491);
const steel=0x284452, rust=0xa84b2f;
for(const x of [-15,0,16]){
    box(x,0,-23,14,2,6,steel);
    for(let i=0;i<6;i++)box(x+(i%3-1)*4.3,2+Math.floor(i/3)*2,-23,4.2,1.96,3,[rust,steel,0x64786b][(i+1)%3]);
    for(const side of [-1,1])box(x+side*1.6,5,-27,.5,12,.6,rust).rotation.z=side*.18;
    box(x,11,-27,15,.55,.65,rust);
    box(x,11.8,-27,.6,5,.65,rust);
    for(const side of [-1,1])box(x+side*3,12.6,-27,6.6,.09,.08,steel).rotation.z=-side*.44;
    box(x+5,9,-27,.055,4,.055,steel);
    box(x+5,7,-27,1,.24,.4,steel);
}
for(const x of [-9,-5,5,10,15]){
    const y=x<0?2.4:0;
    box(x,y+.21,-4.7,.32,.42,.32,steel);
    box(x,y+.45,-4.7,.55,.11,.44,0xffac27);
}

// Standing bodies are held until launch. Joint anchors use the same local
// frames in the held and dynamic poses, so releasing introduces no stretch.
const parts=[], joints=[];
function part(x,y,z,length,radius,color,mass){
    const body=world.createRigidBody(R.RigidBodyDesc.kinematicPositionBased()
        .setTranslation(x,y,z).setAngularDamping(.65).setCcdEnabled(true));
    const half=Math.max(0,length/2-radius);
    world.createCollider(R.ColliderDesc.capsule(half,radius).setMass(mass)
        .setFriction(.68).setRestitution(.12),body);
    const model=mesh(new T.CapsuleGeometry(radius,2*half,6,14),color,x,y,z);
    const p={body,model,home:new T.Vector3(x,y,z)};
    parts.push(p);
    return p;
}
function join(a,b,x,y,z,limits){
    const anchor=new T.Vector3(x,y,z);
    const args=[anchor.clone().sub(a.home),anchor.clone().sub(b.home)];
    const data=limits?R.JointData.revolute(...args,{x:0,y:0,z:1}):R.JointData.spherical(...args);
    const joint=world.createImpulseJoint(data,a.body,b.body,true);
    joint.setContactsEnabled(false);
    if(limits)joint.setLimits(...limits);
    joints.push(joint);
}
const jacket=0xe95a1a, jeans=0x203446, boot=0x171f24, skin=0xc9855c;
const hip=part(0,.92,0,.37,.174,jeans,12);
const chest=part(0,1.28,0,.61,.201,jacket,25);
const head=part(0,1.715,0,.34,.147,skin,5);
join(hip,chest,0,1.055,0,[-.65,.42]);
join(chest,head,0,1.54,0,[-.7,.6]);
mesh(new T.SphereGeometry(.159,20,12),boot,0,.062,0,head.model).scale.y=.78;
box(.139,0,0,.032,.048,.215,steel,head.model);
box(0,-.08,0,.389,.053,.39,0xffdb82,chest.model);
for(const s of [-1,1]){
    const z=s*.106, armZ=s*.284;
    const thigh=part(0,.675,z,.47,.104,jeans,8);
    const shin=part(0,.254,z,.46,.086,jeans,4);
    box(.065,-.182,0,.29,.135,.18,boot,shin.model);
    world.createCollider(R.ColliderDesc.cuboid(.145,.0675,.09).setTranslation(.065,-.182,0).setMass(1),shin.body);
    join(hip,thigh,0,.875,z,[-.65,1.9]);
    join(thigh,shin,0,.466,z,[-2.35,0]);
    const arm=part(0,1.268,armZ,.368,.079,jacket,3);
    const fore=part(0,.948,armZ,.37,.072,jacket,2);
    mesh(new T.SphereGeometry(.079,12,8),boot,0,-.16,0,fore.model);
    join(chest,arm,0,1.425,armZ);
    join(arm,fore,0,1.105,armZ,[0,2.3]);
}

let active=false,elapsed=0;
function stand(x,z){
    active=false;
    dirty=true;
    elapsed=0;
    const y=x< -1?2.4:Math.max(0,2.2-Math.floor((x+1)/.4)*.2);
    for(const {body,home} of parts){
        body.setBodyType(R.RigidBodyType.KinematicPositionBased,true);
        body.setTranslation({x:x+home.x,y:y+home.y+.01,z:z+home.z},true);
        body.setRotation({x:0,y:0,z:0,w:1},true);
        body.setLinvel({x:0,y:0,z:0},true);
        body.setAngvel({x:0,y:0,z:0},true);
    }
}
function reset(){stand(-1.55,0)}
function recover(){
    const {x,z}=hip.body.translation();
    // Snap to a level landing where both boots fit.
    stand(x<1.2?-1.55:Math.min(16,Math.max(3.9,x)),Math.max(-4,Math.min(4,z)));
}
function launch(){
    if(active)return;
    active=true;
    for(const {body,home} of parts){
        body.setBodyType(R.RigidBodyType.Dynamic,true);
        body.setLinvel({x:4.7+3.4*(home.y-.92),y:2.1,z:.27*home.z},true);
        body.setAngvel({x:.18,y:.24,z:-3.4},true);
    }
}
function step(count=1){
    for(let i=0;i<count&&active;i++){
        world.step();
        elapsed+=world.timestep;
        if(hip.body.translation().y< -3)reset();
    }
}
function state(){
    return {active,elapsed,parts:parts.map(p=>({...p.body.translation()})),joints:joints.length};
}
let dirty=true;
reset();
window.sandbox={launch,recover,reset,state,step};
for(const fn of [launch,recover,reset])document.getElementById(fn.name).onclick=fn;
addEventListener('keydown',e=>{
    if(!e.repeat)({KeyG:launch,KeyZ:recover,KeyR:reset})[e.code]?.();
});
const output=document.querySelector('output');
let last=performance.now(),carry=0;
controls.addEventListener("change",()=>{dirty=true});
addEventListener("resize",()=>{dirty=true});
function render(now){
    const dt=Math.min(.1,(now-last)/1000);
    last=now;
    carry+=dt;
    while(carry>=world.timestep){step();carry-=world.timestep}
    for(const {body,model} of parts){
        model.position.copy(body.translation());
        model.quaternion.copy(body.rotation());
    }
    const delta=hip.model.position.clone().add(new T.Vector3(.55,.12,0)).sub(controls.target);
    delta.multiplyScalar(1-Math.exp(-5*dt));
    camera.position.add(delta);
    controls.target.add(delta);
    controls.update();
    document.getElementById('launch').disabled=active;
    document.getElementById('recover').disabled=!active;
    const v=hip.body.linvel();
    output.value=active?Math.hypot(v.x,v.y,v.z).toFixed(1)+' m/s  ·  '+elapsed.toFixed(1)+' s':'Ready to dive';
    if(dirty||active||delta.lengthSq()>1e-8){
        renderer.render(scene,camera);
        dirty=false;
    }
    requestAnimationFrame(render);
}
requestAnimationFrame(render);

#include "Harbor.h"
#include "Sound/SoundWaveProcedural.h"
#include "Kismet/GameplayStatics.h"
#include "ProceduralMeshComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/PlayerController.h"
#include "UnrealClient.h"
#include "Engine/GameViewportClient.h"
#include "Misc/FileHelper.h"
#include <fstream>
#include <vector>
#include <array>
#include <algorithm>
#include <cmath>

namespace Harbor {
static std::string geometryPath(const char* File){
    return TCHAR_TO_UTF8(*FPaths::ConvertRelativePathToFull(FPaths::ProjectContentDir()/TEXT("Geometry")/UTF8_TO_TCHAR(File)));
}
struct Batch {
    TArray<FVector> P,N;
    TArray<FVector2D> UV;
    TArray<int32> I;
    TArray<FColor> C;
    TArray<FMatrix> Stack;
    FMatrix M=FMatrix::Identity;
    FColor Paint=FColor::White;
    FVector Normal=FVector::ZeroVector;
    void flush(UProceduralMeshComponent* Target){
        Target->CreateMeshSection(0,P,I,N,UV,C,{},false);
        UV.Reset();P.Reset();N.Reset();I.Reset();C.Reset();
    }
};
static Batch* activeBatch;
constexpr int GL_TRIANGLES=0;
void meshBegin(int){}
void meshEnd(){}
void roomMaterial(int){}
void meshColor3ub(int r,int g,int b){activeBatch->Paint=FColor(r&255,g&255,b&255);}
void meshColor4ub(int r,int g,int b,int){meshColor3ub(r,g,b);}
void meshColor3f(float,float,float){}
void meshPushMatrix(){activeBatch->Stack.Add(activeBatch->M);}
void meshPopMatrix(){activeBatch->M=activeBatch->Stack.Pop();}
void meshTranslatef(float x,float y,float z){activeBatch->M=FTranslationMatrix(FVector(x,y,z))*activeBatch->M;}
void meshRotatef(float a,float x,float y,float z){
    activeBatch->M=FQuatRotationMatrix(FQuat(FVector(x,y,z),FMath::DegreesToRadians(double(a))))*activeBatch->M;
}
void meshMultMatrixf(const float* m){
    FMatrix a;for(int i=0;i<16;++i)a.M[i/4][i%4]=m[i];
    activeBatch->M=a*activeBatch->M;
}
FVector ue(double x,double y,double z){return FVector(-100*z,100*x,100*y);}
void meshNormal3f(float x,float y,float z){activeBatch->Normal=activeBatch->M.TransformVector(FVector(x,y,z));}
void meshVertex3f(float x,float y,float z){
    Batch& b=*activeBatch;
    FVector p=b.M.TransformPosition(FVector(x,y,z));
    b.UV.Add(FVector2D(x*.39+z*.27,y*.44+z*.31));
    int k=b.P.Add(ue(p.X,p.Y,p.Z));b.C.Add(b.Paint);
    b.N.Add(ue(b.Normal.X,b.Normal.Y,b.Normal.Z).GetSafeNormal());
    if(k%3==2){
        FVector n=((b.P[k-2]-b.P[k])^(b.P[k-1]-b.P[k])).GetSafeNormal();
        for(int i=k-2;i<=k;i++)if(b.N[i].IsNearlyZero())b.N[i]=n;
        b.I.Add(k-2);b.I.Add(k);b.I.Add(k-1);
    }
}
THIRD_PARTY_INCLUDES_START
#include "Simulation.inl"
THIRD_PARTY_INCLUDES_END
}
using namespace Harbor;
AHarborMode::AHarborMode(){DefaultPawnClass=nullptr;HUDClass=AHarborHUD::StaticClass();PrimaryActorTick.bCanEverTick=true;}
struct FSession {
    Game g;
    Episode episode;
    Shift shift;
    Range range;
    BodyFX body;
    Batch batch;
    UProceduralMeshComponent *world=nullptr,*actors=nullptr;
    ACameraActor* camera=nullptr;
    int tileX=9999,tileZ=9999,scene=-1,room=-1,clues=0,frame=-48;
    bool tour=false,armed=false,trunk=false,found=false;
    float lag=0,lagSpeed=0,time=0,lid=0,pitch=0,rx=0,rz=4,ryaw=0;
    bool muted=false;
    void cue(UWorld* map,int id){
        if(muted)return;
        if(tour){UE_LOG(LogTemp,Display,TEXT("SOUND %d %d"),frame,id);return;}
        TArray<uint8> pcm;
        if(!FFileHelper::LoadFileToArray(pcm,*(FPaths::ProjectContentDir()/TEXT("Geometry")/FString::Printf(TEXT("%d.pcm"),id))))return;
        auto* wave=NewObject<USoundWaveProcedural>();
        wave->NumChannels=1;wave->SetSampleRate(22050);wave->Duration=pcm.Num()/44100.f;
        wave->QueueAudio(pcm.GetData(),pcm.Num());
        UGameplayStatics::PlaySound2D(map,wave);
    }
    void reset(int mode){
        lag=lagSpeed=0;g=Game{};episode=Episode{};body=BodyFX{};range=Range{};shift=Shift{};
        room=-1;armed=trunk=found=false;lid=pitch=0;clues=0;
        g.mode=mode;
        if(mode==16){g.roam=true;g.travel();}
        if(mode==17){g.mode=1;episode.start(g,false);}
        if(mode==18){g.p={0,0};armed=true;}
    }
    void input(APlayerController* pc,float dt){

        auto event=[&](FKey key,bool edge){
            if(!tour)return edge?pc->WasInputKeyJustPressed(key):pc->IsInputKeyDown(key);
            int i=frame;
            if(i>=569){
                if(key==EKeys::Escape)return i==570||i==735||i==738||i==810||i==882;
                if(key==EKeys::Enter)return i==573||i==795;
                if(key==EKeys::A)return i>=580&&i<618;
                if(key==EKeys::I)return i==627;
                if(key==EKeys::W)return i>=630&&i<696;
                if(key==EKeys::X)return i==700;
                if(key==EKeys::F)return i==741;
                if(key==EKeys::M)return i==750;
                if(key==EKeys::Left)return i==759;
                if(key==EKeys::P)return i==814;
                if(key==EKeys::LeftMouseButton)return i==840||i==851;
                if(key==EKeys::Seven)return i==849;
                return false;
            }
            if(key==EKeys::N)return i==30;
            if(key==EKeys::A)return (i>=40&&i<56&&i%4==0)||(i>=76&&i<92&&i%4==0);
            if(key==EKeys::W)return i==56||i==60||(i>=324&&i<409)||(i>=432&&i<471);
            if(key==EKeys::S)return i==92||i==96||i==100;
            if(key==EKeys::SpaceBar)return i==68||i==108||i==251;
            if(key==EKeys::D)return (i>=116&&i<164)||(i>=350&&i<386);
            if(key==EKeys::One)return i==293;
            if(key==EKeys::Escape)return i==320||i==425;
            if(key==EKeys::F)return i==321;
            if(key==EKeys::Enter)return i==428;
            if(key==EKeys::LeftShift)return i>=432;
            if(key==EKeys::G)return i==472;
            if(key==EKeys::Z)return i==518;
            return false;
        };
        auto tap=[&](FKey key){return event(key,true);};
        auto hold=[&](FKey key){return int(event(key,false));};
        float dx=0,dy=0;if(!tour)pc->GetInputMouseDelta(dx,dy);
        int axis=hold(EKeys::D)-hold(EKeys::A),fwd=hold(EKeys::W)-hold(EKeys::S);
        float turn=dx*.003f+dt*1.7f*(hold(EKeys::Right)-hold(EKeys::Left));
        if(tap(EKeys::F6))muted=!muted;

        if(tap(EKeys::F11))pc->ConsoleCommand(TEXT("fullscreen"));
        if(tap(EKeys::Escape)){if(room>=0)room=-1;else reset(0);return;}
        if(!g.mode){
            if(tap(EKeys::N))reset(15);
            else if(tap(EKeys::F))reset(16);
            else if(tap(EKeys::Enter))reset(1);
            else if(tap(EKeys::B))reset(17);
            else if(tap(EKeys::P))reset(18);
            else if(tap(EKeys::Q))pc->ConsoleCommand(TEXT("quit"));
            return;
        }
        if(g.mode==15){
            if(tap(EKeys::R))shift.start(shift.east);
            if(shift.phase==Shift::Intercept){
                shift.channel=(shift.channel+10+tap(EKeys::D)-tap(EKeys::A))%10;
                shift.gain=std::clamp(shift.gain+tap(EKeys::W)-tap(EKeys::S),0,4);
            }
            if(tap(EKeys::SpaceBar))shift.action();
            if(shift.phase==Shift::Intercept&&(axis||fwd)&&(tap(EKeys::A)||tap(EKeys::D)||tap(EKeys::W)||tap(EKeys::S)))cue(pc->GetWorld(),30);
            if(shift.phase==Shift::Decide&&(tap(EKeys::One)||tap(EKeys::Two)))shift.phase=tap(EKeys::One)?Shift::Published:Shift::Sheltered;
            else if(shift.phase>=Shift::Published&&shift.phase<=Shift::Lost&&tap(EKeys::Enter))shift.start(!shift.east);
            shift.tick(dt,axis);return;
        }
        if(g.mode==6){
            g.selection=(g.selection+germany::count+tap(EKeys::Right)-tap(EKeys::Left))%germany::count;
            if(tap(EKeys::Enter))g.travel();else if(tap(EKeys::M))g.mode=1;
            return;
        }
        if(g.mode==3||g.mode==9){
            if(tap(EKeys::One)||tap(EKeys::Two))g.mode+=1+tap(EKeys::Two);
            return;
        }
        if(g.mode==4||g.mode==5){if(tap(EKeys::Enter))episode.start(g,g.mode==5);return;}
        if(g.mode==12){if(tap(EKeys::Enter))episode.advance(g);return;}
        if(g.mode==13||g.mode==14){if(tap(EKeys::Enter)){found=true;g.mode=g.mode==13?14:1;}return;}
        if(room>=0){
            if(tap(EKeys::I)){room=-1;return;}
            ryaw+=turn;
            float d=dt*2.7f/std::max(1.f,hypotf(fwd,axis));
            float a=rx+d*(fwd*sinf(ryaw)+axis*cosf(ryaw)),b=rz+d*(-fwd*cosf(ryaw)+axis*sinf(ryaw));
            if(!rooms::blocked(a,rz,room))rx=a;
            if(!rooms::blocked(rx,b,room))rz=b;
            if(tap(EKeys::X)&&hypotf(rx,rz+4)<1.9f)clues|=1<<room;
            return;
        }
        if(g.mode!=1&&g.mode!=18)return;
        if(!g.driving&&!body.fallen){
            g.p.yaw+=turn;pitch=std::clamp(pitch+dy*.003f+(hold(EKeys::Up)-hold(EKeys::Down))*dt,-.75f,.75f);
            if(g.mode==1&&tap(EKeys::Q))armed=!armed;
            if(armed){
                int id=0;for(auto k:{EKeys::Four,EKeys::Five,EKeys::Six,EKeys::Seven,EKeys::Eight}){++id;if(tap(k))range.select(id);}
                if(tap(EKeys::R))range.reload();
                if(g.mode==18&&tap(EKeys::T))range.start();
                range.update(dt);
                if(tap(EKeys::LeftMouseButton)||(range.automatic()&&hold(EKeys::LeftMouseButton)))
                    range.fire(g.p.x,1.58,g.p.z,sinf(g.p.yaw)*cosf(pitch),sinf(pitch),-cosf(g.p.yaw)*cosf(pitch),g.mode==18);
            }
        }
        if(g.mode==18)return;
        if(g.roam&&!episode.active()&&!body.fallen){
            if(tap(EKeys::M)){g.mode=6;return;}
            int hub=germany::town(roundf(g.p.x/256),roundf(g.p.z/256));
            if(hub>=16&&tap(EKeys::N)){reset(15);shift.start(hub==17);return;}
            if(tap(EKeys::One)||tap(EKeys::Two)||tap(EKeys::Three))g.stage=tap(EKeys::One)?0:tap(EKeys::Two)?1:2;
            if(g.driving&&tap(EKeys::K)&&fabsf(g.speed)<.6f)g.variant=(g.variant+1)%3;
        }
        if(tap(EKeys::T)&&!body.fallen)episode.trial(g);
        if(tap(EKeys::Z)&&!g.driving)body.trigger(g);
        if(tap(EKeys::G)&&!g.driving&&!body.fallen)body.dive(g);
        if(!body.fallen){
            if(tap(EKeys::E)){g.enter();armed=false;}
            if(tap(EKeys::I)&&!g.driving&&hypotf(fabsf(remainderf(g.p.x,256))-6.9f,remainderf(g.p.z,256)-12)<2.35f){
                room=remainderf(g.p.x,256)<0?0:1;rx=ryaw=0;rz=4;return;
            }
            if(g.driving||hypotf(g.p.x-g.vehicle.x,g.p.z-g.vehicle.z)>4.4f)trunk=false;
            else if(tap(EKeys::J))trunk=!trunk;
            lid=std::clamp(lid+(trunk?dt:-dt)*1.5f,0.f,1.f);
            if(tap(EKeys::X)){if(trunk&&lid>.9&&!g.roam&&!g.stage)g.mode=13;else episode.inspect(g);}
            if(tap(EKeys::SpaceBar))g.jump();
            g.handbrake=g.driving&&hold(EKeys::SpaceBar);g.crouching=!g.driving&&hold(EKeys::LeftControl);
            g.tick(dt,fwd,axis,hold(EKeys::LeftShift));episode.tick(g,dt);
        }
        body.tick(g,dt);
        // Critically damped chase boom follows the chassis under yaw and lateral slip.
        float target=g.driving?std::clamp(.17f*g.yawRate+.02f*g.lateral,-.36f,.36f):0;
        for(float t=dt;t>0;){
            float h=std::min(t,.008f);t-=h;
            lagSpeed+=(100*(target-lag)-20*lagSpeed)*h;lag+=lagSpeed*h;
        }
    }
    void render(){
        activeBatch=&batch;
        bool dock=!g.mode||g.mode==15;
        int target=dock?0:room>=0?2+room:g.roam?4:1;
        int i=g.roam?roundf(g.p.x/256):0,j=g.roam?roundf(g.p.z/256):0;
        if(target!=scene||tileX!=i||tileZ!=j){
            scene=target;tileX=i;tileZ=j;
            if(dock)dockScene();
            else if(room>=0)rooms::build(room!=0);
            else {
                if(g.roam){
                    for(int u=i-1;u<=i+1;u++)for(int v=j-1;v<=j+1;v++){
                        if(!germany::inside(u,v))continue;
                        meshPushMatrix();meshTranslatef(u*256,0,v*256);
                        germany::tile(u,v,u==i&&v==j);meshPopMatrix();
                    }
                }else city(true);
                if(!g.roam||germany::town(i,j)>=0){
                    for(int x=-64;x<=64;x+=32)for(int z=-80;z<=80;z+=32){
                        int s=((x+z+144)/32)%2?1:-1;
                        if((x/32+(z+16)/32)%3==0)continue;
                        meshPushMatrix();meshTranslatef(i*256+x-s*4.54,.04,j*256+z);
                        if(s>0)meshRotatef(180,0,1,0);
                        car((x/32+(z+80)/32+8)%3);meshPopMatrix();
                    }
                }
            }
            batch.flush(world);
        }
        FVector eye,focus;
        int hero=g.roam?g.stage:goal(g.stage).hero;
        float a=g.p.yaw;
        if(dock){
            dockMotion(shift,time);

            auto wave=[&](float x,float z){
                float p=.43f*x+1.24f*z+time,q=-.79f*x+.67f*z-time*1.12f;
                float r=.95f*x+2.2f*z+1.7f*time+.45f*sinf(q);
                float y=-.34f+.065f*sinf(p)+.037f*sinf(q)+.025f*sinf(r);
                meshNormal3f(-.028f*cosf(p)+.029f*cosf(q)-.024f*cosf(r),1,-.081f*cosf(p)-.025f*cosf(q)-.055f*cosf(r));
                meshVertex3f(x,y,z);
            };
            meshColor3ub(27,82,103);
            for(int u=-44;u<44;++u)for(int v=-140;v<-16;++v){
                float x=u,z=v*.5f;
                wave(x,z);wave(x,z+.5f);wave(x+1,z+.5f);
                wave(x,z);wave(x+1,z+.5f);wave(x+1,z);
            }
            meshNormal3f(0,0,0);
            if(shift.phase==Shift::Escape){
                Port p{true};p.flat(0xffc867,shift.beam()-1.12,shift.beam()+1.12,.045,1.6,3.2);
            }
            eye=ue(3.1*sinf(time*.24),6.7,16.3);focus=ue(0,4.4,0);
        }else if(room>=0){
            eye=ue(rx,1.58,rz);focus=eye+ue(sinf(ryaw),0,-cosf(ryaw));
        }else{
            if(g.mode!=18){
                meshPushMatrix();meshTranslatef(g.vehicle.x,.04,g.vehicle.z);meshRotatef(-57.29578*g.vehicle.yaw,0,1,0);
                car(hero,g.wheel,g.steering,g.pitch,g.roll,lid,0,g.handbrake,0,g.variant);meshPopMatrix();
            }
            if(g.mode==18){
                Port p{true};
                for(auto t:range.targets)if(t.down<=0)p.box(0xeb552b,t.x-t.radius,t.x+t.radius,t.y-t.radius,t.y+t.radius,t.z-.06,t.z+.06);
            }
            if(body.fallen)body.draw(hero);
            else if(!g.driving&&!armed){
                meshPushMatrix();meshTranslatef(g.p.x,.04+g.height,g.p.z);meshRotatef(-a*57.29578,0,1,0);
                person(hero,g.phase,g.amount*(hypotf(g.walkX,g.walkZ)>5?1.32:1),g.crouching,0,body.sway,body.bounce);
                meshPopMatrix();
            }
            float d=g.driving?8.3:5.2;
            eye=ue(g.p.x-sinf(a-lag)*d,g.driving?3.25:2.5,g.p.z+cosf(a-lag)*d);
            focus=ue(g.p.x+sinf(a)*2,1.18,g.p.z-cosf(a)*2);
            if(armed&&!body.fallen){
                eye=ue(g.p.x,1.58,g.p.z);focus=eye+ue(sinf(a)*cosf(pitch),sinf(pitch),-cosf(a)*cosf(pitch));
                meshPushMatrix();meshTranslatef(g.p.x,1.58,g.p.z);meshRotatef(-a*57.29578,0,1,0);
                meshRotatef(pitch*57.29578,1,0,0);meshTranslatef(.18,-.21,-.37);armory::draw(range.weapon);meshPopMatrix();
            }
            if(episode.active()||(!g.roam&&g.mode==1)){
                Goal mark=episode.active()?episode.target(g):goal(g.stage);
                Port p{true};p.box(0xffae25,mark.x-.23,mark.x+.23,.08,2.4,mark.z-.23,mark.z+.23);
            }
        }
        if(batch.P.Num())batch.flush(actors);else actors->ClearAllMeshSections();
        camera->SetActorLocationAndRotation(eye,(focus-eye).Rotation());
    }
};
void AHarborMode::EndPlay(const EEndPlayReason::Type Reason){
    delete Session;Session=nullptr;Super::EndPlay(Reason);
}
void AHarborMode::BeginPlay(){
    Super::BeginPlay();
    UWorld* map=GetWorld();
    Session=new FSession;
    auto& s=*Session;
    s.tour=FParse::Param(FCommandLine::Get(),TEXT("FallenTour"));
    auto* material=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/FallenSteel.FallenSteel"));
    UE_LOG(LogTemp,Display,TEXT("Fallen runtime assets=%d material=%d"),sites::data().good,material!=nullptr);
    if(!material||!sites::data().good){UE_LOG(LogTemp,Error,TEXT("Missing game data"));FPlatformMisc::RequestExit(false);return;}
    auto make=[&](){
        AActor* model=map->SpawnActor<AActor>();
        auto* section=NewObject<UProceduralMeshComponent>(model);
        model->SetRootComponent(section);section->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        section->RegisterComponent();section->SetMaterial(0,material);return section;
    };
    if(s.tour){
        bool passed=true;
        for(int dir:{-1,1})for(int hz:{30,60,120})for(int distance:{8,10,12}){
            Game vehicle;vehicle.roam=true;vehicle.travel();vehicle.p.z=distance;vehicle.speed=10;
            for(int k=0;k<hz*13/6;k++){
                vehicle.tick(1.f/hz,1,dir*vehicle.p.yaw<1.38f?dir:0,false);
                passed&=vehicle.carSpace(vehicle.p.x,vehicle.p.z,vehicle.p.yaw);
            }
            passed&=dir*vehicle.p.x>10&&vehicle.speed>6;
        }
        for(int id=0;id<germany::count;id++){
            Game carTest;carTest.roam=true;carTest.selection=id;carTest.travel();
            passed&=germany::nearest(carTest.p.x,carTest.p.z)==id;
        }
        for(int step=0;step<6;++step){
            Goal mark=goal(step);passed&=advance(step,mark.x,mark.z,step==2||step==3)==step+1;
        }
        Shift east;east.start(true);
        for(int a=0;a<2;++a){east.channel=east.frequency();east.gain=east.power();east.action();}
        for(int a=0;a<480;++a)east.tick(1.f/60,a<120?-1:0);
        east.action();east.tick(2,0);
        passed&=east.phase==Shift::Escape;
        for(int a=0;a<900&&east.phase==Shift::Escape;++a)east.tick(1.f/60,east.exposed()?0:1);
        passed&=east.phase==Shift::Decide;
        UE_LOG(LogTemp,Display,TEXT("FALLEN CHECKS %d"),passed);
    }
    s.world=make();s.actors=make();
    s.camera=map->SpawnActor<ACameraActor>();
    auto* lens=s.camera->GetCameraComponent();
    lens->SetFieldOfView(77);lens->bConstrainAspectRatio=false;
    auto& post=lens->PostProcessSettings;
    post.bOverride_AutoExposureMethod=true;post.AutoExposureMethod=AEM_Manual;
    post.bOverride_AutoExposureApplyPhysicalCameraExposure=true;post.AutoExposureApplyPhysicalCameraExposure=false;
    post.bOverride_AutoExposureBias=true;post.AutoExposureBias=-.43;
    post.bOverride_VignetteIntensity=true;post.VignetteIntensity=.34;
    auto* sun=map->SpawnActor<ADirectionalLight>();
    auto* source=CastChecked<UDirectionalLightComponent>(sun->GetLightComponent());
    source->SetMobility(EComponentMobility::Movable);
    sun->SetActorRotation(FRotator(-28,161,0));
    source->SetIntensity(5);source->SetLightColor(FLinearColor(1,.71,.46));source->SetAtmosphereSunLight(true);
    map->SpawnActor<ASkyAtmosphere>();
    auto* sky=map->SpawnActor<ASkyLight>()->GetLightComponent();
    sky->SetMobility(EComponentMobility::Movable);sky->SetLowerHemisphereColor(FLinearColor(.12,.15,.23));sky->SetIntensity(1.65);sky->RecaptureSky();
    auto* fog=map->SpawnActor<AExponentialHeightFog>()->GetComponent();
    fog->SetMobility(EComponentMobility::Movable);fog->SetFogInscatteringColor(FLinearColor(.32,.43,.65));fog->SetDirectionalInscatteringColor(FLinearColor(.95,.54,.24));fog->SetFogDensity(.078);fog->SetStartDistance(1000);
    auto* pc=map->GetFirstPlayerController();
    pc->bAutoManageActiveCameraTarget=false;pc->SetViewTarget(s.camera);
    pc->SetInputMode(FInputModeGameOnly());pc->bShowMouseCursor=false;
}
void AHarborMode::Tick(float dt){
    Super::Tick(dt);if(!Session)return;
    auto& s=*Session;auto* pc=GetWorld()->GetFirstPlayerController();if(!pc)return;
    dt=s.tour?1.f/24:FMath::Clamp(dt,.001f,.08f);
    int previous=s.g.mode,stage=s.g.stage,phase=s.shift.phase,shots=s.range.shots,clues=s.clues;
    bool falling=s.body.fallen;
    s.time+=dt;s.input(pc,dt);s.render();
    if(s.g.mode==15&&phase!=s.shift.phase){
        if(s.shift.phase==Shift::Lift||s.shift.phase==Shift::Lower)s.cue(GetWorld(),32);
        if(s.shift.phase==Shift::Decide)s.cue(GetWorld(),31);
        if(s.shift.phase==Shift::Published)s.cue(GetWorld(),7);
    }
    if(!falling&&s.body.fallen)s.cue(GetWorld(),33);
    if(shots<s.range.shots)s.cue(GetWorld(),34);
    if(s.clues>clues)s.cue(GetWorld(),s.room?14:21);
    if(s.g.mode==1&&!s.g.roam&&(stage!=s.g.stage||previous==0))s.cue(GetWorld(),s.g.stage);
    if(previous!=s.g.mode){
        if(s.g.mode>=3&&s.g.mode<=5)s.cue(GetWorld(),s.g.mode+3);
        if(s.g.mode==12)s.cue(GetWorld(),10+(s.episode.beat?s.episode.beat+1:s.episode.branch));
        if(s.g.mode==13||s.g.mode==14)s.cue(GetWorld(),s.g.mode+8);
    }
    if(s.tour&&s.frame>=0){
        if(s.frame%24==0||s.frame==291||s.frame==315||s.frame==409||s.frame==503)
            UE_LOG(LogTemp,Display,TEXT("PLAY %d mode %d phase %d x %.1f speed %.1f fallen %d"),s.frame,s.g.mode,int(s.shift.phase),s.g.p.x,s.g.speed,s.body.fallen);
        if(s.frame==730||s.frame==800||s.frame==860)
            UE_LOG(LogTemp,Display,TEXT("VERIFY %d room %d clues %d destination %d shots %d"),s.frame,s.room,s.clues,s.g.selection,s.range.shots);
        if(s.frame>=883){FPlatformMisc::RequestExit(false);return;}
        FString file=FPaths::ProjectSavedDir()/FString::Printf(TEXT("FinalTour/F%04d.png"),s.frame);
        FScreenshotRequest::RequestScreenshot(FPaths::ConvertRelativePathToFull(file),false,false);
    }
    ++s.frame;
}
void AHarborHUD::DrawHUD(){
    Super::DrawHUD();
    auto* game=GetWorld()->GetAuthGameMode<AHarborMode>();if(!game||!game->Session||!Canvas)return;
    auto& s=*game->Session;auto& g=s.g;auto& h=s.shift;
    float w=Canvas->SizeX,H=Canvas->SizeY,k=w/960.f;
    FLinearColor ink(.008,.015,.028,.91),gold(1,.49,.11),mint(.25,1,.75),white(1,1,1);
    auto label=[&](FString t,float x,float y,float scale,FLinearColor col){
        DrawText(t,col,x*k,y*k,GEngine->GetLargeFont(),scale*k);
    };
    FString title=TEXT("THE FALLEN    /    ZERO CARGO"),hint=TEXT("ENTER   Story      F   Free drive      N   Night shift      B   Channel 09      P   Range      Q   Quit"),line;
    if(g.mode==15){
        title=FString::Printf(TEXT("%s    /    %02d s"),h.east?TEXT("OSTHAFEN"):TEXT("NORDHAFEN"),int(ceilf(h.seconds)));
        if(h.phase==Shift::Intercept){
            line=FString::Printf(TEXT("SIGNAL %d/2     CH %d  /  GAIN %d      Match   %d  /  %d"),h.locks,h.channel,h.gain,h.frequency(),h.power());
            hint=TEXT("A / D    Channel       W / S    Gain       SPACE    Lock");
        }else if(h.phase<=Shift::Lower){
            line=h.phase==Shift::Lower?TEXT("Lowering cargo"):h.aligned()?TEXT("Aligned   /   SPACE to lower"):FString::Printf(TEXT("Distance to pad  %.1f m     Swing  %.1f deg"),fabs(h.cargo()-h.bay()),h.angle*57.3);
            hint=TEXT("A / D    Move trolley       Release to brake       Let the cargo settle");
        }else if(h.phase==Shift::Escape){
            line=h.warning?TEXT("Spotted! Back to cover."):TEXT("Escort the witness to the ferry");
            hint=TEXT("D    Run right       Release to hide from the sweeping light");
        }else if(h.phase==Shift::Decide){line=TEXT("The payroll names a witness.");hint=TEXT("1    Broadcast the ledger        2    Protect the witness");}
        else {line=h.phase==Shift::Lost?TEXT("Patrol intercepted the cargo"):h.phase==Shift::Published?TEXT("Ledger delivered. The witness vanished."):TEXT("Witness safe. The payroll truck got away.");hint=TEXT("ENTER    Other harbor        R    Retry        ESC    Menu");}
    }else if(g.mode){
        title=FString::Printf(TEXT("%s   /   %03d km/h"),UTF8_TO_TCHAR(germany::hubs[g.roam?germany::nearest(g.p.x,g.p.z):0].name),int(fabs(g.speed)*3.6));
        hint=g.roam?TEXT("E   Seat      M   Travel      T   Trial      K   Vehicle      N   At port      ESC   Menu"):TEXT("WASD    Move      E    Seat      J    Trunk      X    Inspect      I    Enter      G / Z    Dive / Recover");
        if(g.mode==6){line=UTF8_TO_TCHAR(germany::hubs[g.selection].name);hint=TEXT("LEFT / RIGHT    Select destination      ENTER    Travel");}
        else if(s.room>=0){line=(s.clues&(1<<s.room))?TEXT("Radio signal recovered"):TEXT("Find the radio");hint=TEXT("X    Listen      I    Leave");}
        else if(g.mode==18||s.armed){
            line=FString::Printf(TEXT("Ammo  %d     Score  %d"),s.range.ammo[s.range.weapon],s.range.score);
            hint=TEXT("4 - 8   Select     Mouse   Aim / Fire     R   Reload     T   Timed round");
            DrawRect(white,w/2-2,H/2-2,4,4);
        }else if(g.mode==3||g.mode==9)hint=TEXT("1   Publish the evidence       2   Sell the tape");
        else if(g.mode==4||g.mode==5)hint=TEXT("ENTER    Continue to Bremen");
        else if(g.mode==10||g.mode==11){
            line=g.mode==10?TEXT("The crew list is public. Anton calls from Berlin."):TEXT("The ledger is gone. The witness is free.");
            hint=s.found?TEXT("Side B recovered    /    The second tape names the courier.     ESC   Menu"):TEXT("Channel 09   /   Transmission ended.     ESC   Menu");
        }
        else if(g.mode==13||g.mode==14)hint=g.mode==13?TEXT("A cassette is hidden under the lining.     ENTER   Inspect"):TEXT("The tape identifies the missing crew.     ENTER   Take tape");
        else if(g.mode==12){line=UTF8_TO_TCHAR(s.episode.step().line);hint=TEXT("ENTER    Continue");}
        else if(s.episode.active()||!g.roam){
            auto a=s.episode.active()?s.episode.target(g):goal(g.stage);
            line=FString::Printf(TEXT("%s    %.0f m    /    East %+.0f   North %+.0f"),s.episode.active()?UTF8_TO_TCHAR(s.episode.step().mission):g.stage==2?TEXT("Enter the car"):TEXT("Reach the marker"),hypotf(g.p.x-a.x,g.p.z-a.z),a.x-g.p.x,g.p.z-a.z);
        }
    }
    DrawRect(ink,26*k,22*k,377*k,42*k);DrawRect(gold,26*k,22*k,4*k,42*k);
    label(title,43,30,.97,gold);
    float y=H/k-72;
    DrawRect(ink,26*k,y*k,908*k,55*k);
    if(!line.IsEmpty())label(line,42,y+3,.98,mint);
    label(hint,42,y+(line.IsEmpty()?15:28),.92,white);
}

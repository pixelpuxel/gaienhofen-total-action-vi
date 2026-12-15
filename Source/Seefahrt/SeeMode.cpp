#include "SeeMode.h"
#include "Camera/CameraComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "InputCoreTypes.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"
#include "Misc/CommandLine.h"
#include "Misc/Parse.h"
#include "Misc/Paths.h"
#include "UnrealClient.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl, Seefahrt, "Seefahrt");

namespace {
FVector ToUE(see::V V) {return FVector(V.x*100,V.y*100,V.z*100);}
FLinearColor Shade(see::Color C,float Alpha=1){
    return FLinearColor::FromSRGBColor(FColor((C>>16)&255,(C>>8)&255,C&255)).CopyWithNewOpacity(Alpha);
}
void Upload(UProceduralMeshComponent* Target,const see::Mesh& M){
    TArray<FVector> P,N;
    TArray<int32> I;
    TArray<FColor> Colors;
    const int32 Count=static_cast<int32>(M.v.size());
    P.Reserve(Count);N.Reserve(Count);I.Reserve(Count);Colors.Reserve(Count);
    for(int32 J=0;J<Count;J+=3){
        const auto* T=&M.v[J];
        const FVector Normal=ToUE((T[1].p-T[0].p).cross(T[2].p-T[0].p)).GetSafeNormal();
        for(int32 K=0;K<3;K++){
            auto C=T[K].c;
            P.Add(ToUE(T[K].p));N.Add(Normal);
            float Grey=.21f*C.x+.72f*C.y+.07f*C.z;
            auto Rich=[Grey](float Value){return see::clamp((Grey+1.24f*(Value-Grey)-.43f)*1.1f+.43f,0,1);};
            C={Rich(C.x),Rich(C.y),Rich(C.z)};
            Colors.Add(FLinearColor(C.x*C.x,C.y*C.y,C.z*C.z,1).ToFColor(false));
        }
        I.Add(J);I.Add(J+2);I.Add(J+1);
    }
    const TArray<FVector2D> UV;
    const TArray<FProcMeshTangent> Tangents;
    Target->CreateMeshSection(0,P,I,N,UV,Colors,Tangents,false);
}
struct FSeeOverlay final : see::Overlay {
    AHUD* Hud;
    float Scale;
    void rect(float X,float Y,float W,float H,see::Color C,float Alpha) override{
        Hud->DrawRect(Shade(C,Alpha),X*Scale,Y*Scale,W*Scale,H*Scale);
    }
    void label(float X,float Y,float Size,see::Color C,const std::string& Text) override{
        Hud->DrawText(FString(UTF8_TO_TCHAR(Text.c_str())),Shade(C),X*Scale,Y*Scale,
                      GEngine->GetLargeFont(),Scale*Size/26.f,false);
    }
    void line(float X,float Y,float A,float B,float Width,see::Color C) override{
        Hud->DrawLine(X*Scale,Y*Scale,A*Scale,B*Scale,Shade(C),Width*Scale);
    }
};
}

ASeeMode::ASeeMode(){
    DefaultPawnClass=ASeePlayer::StaticClass();
    HUDClass=ASeeHUD::StaticClass();
}
ASeePlayer::ASeePlayer(){
    PrimaryActorTick.bCanEverTick=true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Origin")));
    Campus=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Campus"));
    Movers=CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Vehicles"));
    Lens=CreateDefaultSubobject<UCameraComponent>(TEXT("Lens"));
    Campus->SetupAttachment(GetRootComponent());
    Movers->SetupAttachment(GetRootComponent());
    Lens->SetupAttachment(GetRootComponent());
    Lens->FieldOfView=80;
    Lens->PostProcessSettings.bOverride_AutoExposureMethod=true;
    Lens->PostProcessSettings.AutoExposureMethod=AEM_Manual;
    Lens->PostProcessSettings.bOverride_AutoExposureApplyPhysicalCameraExposure=true;
    Lens->PostProcessSettings.AutoExposureApplyPhysicalCameraExposure=false;
    Lens->PostProcessSettings.bOverride_AutoExposureBias=true;
    Lens->PostProcessSettings.AutoExposureBias=0;
}
void ASeePlayer::BeginPlay(){
    Super::BeginPlay();
    SetActorLocationAndRotation(FVector::ZeroVector,FRotator::ZeroRotator);
    Testing=FParse::Param(FCommandLine::Get(),TEXT("SeeTest"));
    Game.init();Game.startIntro();
    UE_LOG(LogTemp,Display,TEXT("Seefahrt: Campus ready (%d triangles)"),int32(Game.map.v.size()/3));
    auto& M=Game.map;
    for(int J=0;J<48;J++){
        auto Low=see::dir(see::tau*J/48)*1400;
        auto High=see::dir(see::tau*(J+1)/48)*1400;
        M.quad(Low-see::up*300,High-see::up*300,High+see::up*1300,Low+see::up*1300,0x368fe9,1);
        M.face(Low+see::up*1300,High+see::up*1300,see::up*1400,0x368fe9,1);
    }
    UMaterialInterface* Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/See/M_See.M_See"));
    if(!Mat) UE_LOG(LogTemp,Warning,TEXT("Seefahrt: missing material"));
    if(!Mat) Mat=LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/EngineDebugMaterials/VertexColorViewMode_ColorOnly.VertexColorViewMode_ColorOnly"));
    Campus->SetMaterial(0,Mat);Movers->SetMaterial(0,Mat);
    Upload(Campus,M); Refresh();
    if(auto* Control=Cast<APlayerController>(GetController()))Control->SetInputMode(FInputModeGameOnly());
}
void ASeePlayer::Refresh(){
    Game.draw();Upload(Movers,Game.actors);
    Lens->SetWorldLocationAndRotation(ToUE(Game.eye),ToUE(Game.aim-Game.eye).Rotation());
}
void ASeePlayer::TestTick(){
    // Advance the same simulation the keyboard drives. Capture the actual viewport.
    ++TestFrame;
    if(TestEnd){
        if(TestFrame>=TestEnd) FPlatformMisc::RequestExit(false);
        return;
    }
    const TCHAR* Shot=nullptr;
    if(TestFrame<60){
        Game.introTime=4.15f;Game.camera();
        if(TestFrame==50) Shot=TEXT("Titel");
    }else if(TestFrame<90){
        Game.introTime=6;Game.camera();
        if(TestFrame==80) Shot=TEXT("Start");
    }else{
        const int32 Previous=Game.stage;
        for(int32 I=0;I<16&&Game.stage==Previous;I++) Game.tick(1.f/60,RouteTest.next(Game));
        if(Previous!=Game.stage){
            UE_LOG(LogTemp,Display,TEXT("Seefahrt: stage %d time %.2f"),Game.stage,Game.clock);
            if(Game.stage==4)Shot=TEXT("Turnhalle");
            if(Game.stage==12)Shot=TEXT("Atelier");
            if(Game.stage==20)Shot=TEXT("Schloss");
            if(Game.stage==29)Shot=TEXT("Pausenhof");
            if(Game.stage==38){Game.flash=0;Shot=TEXT("Turm");}
            if(Game.stage==54)Shot=TEXT("Jolle");
            if(Game.stage==61)Shot=TEXT("Saal");
        }
        if(Game.stage==see::Scene::total){
            Game.showTime=6.17f;Game.camera();Shot=TEXT("Ziel");
            UE_LOG(LogTemp,Display,TEXT("Seefahrt: PASS %.2f"),Game.best);
            TestEnd=TestFrame+24;
        }else if(RouteTest.steps>=29000){
            UE_LOG(LogTemp,Error,TEXT("Seefahrt: FAIL stage %d"),Game.stage);
            TestEnd=TestFrame+10;
        }
    }
    Refresh();
    if(Shot){
        FString Name=FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir()/FString::Printf(TEXT("UE-%s.png"),Shot));
        FScreenshotRequest::RequestScreenshot(Name,true,false);
    }
}
void ASeePlayer::Tick(float DeltaSeconds){
    Super::Tick(DeltaSeconds);
    if(Testing){TestTick();return;}
    auto* P=Cast<APlayerController>(GetController()); if(!P)return;
    auto Down=[P](FKey Key){return P->IsInputKeyDown(Key);};
    auto Press=[P](FKey Key){return P->WasInputKeyJustPressed(Key);};
    if(Press(EKeys::Escape)){UKismetSystemLibrary::QuitGame(this,P,EQuitPreference::Quit,false);return;}
    if(Press(EKeys::P))Stopped=!Stopped;
    if(Stopped)return;
    see::Keys Input;
    Input.w=Down(EKeys::W);Input.s=Down(EKeys::S);Input.a=Down(EKeys::A);Input.d=Down(EKeys::D);
    Input.shift=Down(EKeys::LeftShift)||Down(EKeys::RightShift);
    Input.intro=Press(EKeys::I);Input.help=Press(EKeys::H);
    Input.plan=Press(EKeys::L);Input.photo=Press(EKeys::F);Input.mapView=Press(EKeys::M);Input.space=Down(EKeys::SpaceBar);Input.use=Press(EKeys::E);Input.view=Press(EKeys::C);
    Input.reset=Press(EKeys::R);Input.restart=Press(EKeys::N);
    float DX,DY;P->GetInputMouseDelta(DX,DY);
    Input.look=DX*.005f+(Down(EKeys::Right)-Down(EKeys::Left))*DeltaSeconds*2.15f;
    Input.tilt=-DY*.005f+(Down(EKeys::Down)-Down(EKeys::Up))*DeltaSeconds;
    Game.tick(DeltaSeconds,Input);Refresh();
}
void ASeeHUD::DrawHUD(){
    Super::DrawHUD();
    auto* P=GetOwningPlayerController();
    auto* Player=P?Cast<ASeePlayer>(P->GetPawn()):nullptr;
    if(!Canvas||!Player)return;
    FSeeOverlay Draw;Draw.Hud=this;
    Draw.Scale=FMath::Min(Canvas->SizeX/1280.f,Canvas->SizeY/720.f);
    if(Draw.Scale>0)Draw.hud(Player->Game,Canvas->SizeX/Draw.Scale,Canvas->SizeY/Draw.Scale,Player->Stopped);
}

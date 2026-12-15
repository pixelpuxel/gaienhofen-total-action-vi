#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Pawn.h"
#include "SeeHud.h"
#include "SeeMode.generated.h"

class UCameraComponent;
class UProceduralMeshComponent;

UCLASS()
class ASeeMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASeeMode();
};

UCLASS()
class ASeePlayer : public APawn
{
    GENERATED_BODY()
public:
    ASeePlayer();
    void BeginPlay() override;
    void Tick(float DeltaSeconds) override;
    UPROPERTY() TObjectPtr<UCameraComponent> Lens;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Campus;
    UPROPERTY() TObjectPtr<UProceduralMeshComponent> Movers;
    see::Scene Game;
    bool Stopped=false;
    void Refresh();
};

UCLASS()
class ASeeHUD : public AHUD
{
    GENERATED_BODY()
public:
    void DrawHUD() override;
};

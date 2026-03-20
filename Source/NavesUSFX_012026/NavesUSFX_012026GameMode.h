#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesUSFX_012026GameMode.generated.h"

class AEnemigo;

UCLASS(minimalapi)
class ANavesUSFX_012026GameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ANavesUSFX_012026GameMode();
    virtual void BeginPlay() override;

    // Cuántos enemigos por tipo — cámbialo libremente
    int32 CantidadPorTipo = 2;

    // Cuadrilla 1: aéreos
    TArray<AEnemigo*> Cuadrilla1;

    // Cuadrilla 2: terrestres + acuáticos
    TArray<AEnemigo*> Cuadrilla2;

    // Timer que revisa si la cuadrilla 1 ya desapareció
    FTimerHandle TimerRevision;

    // Spawns
    void SpawnCuadrilla1(FVector Centro);
    void SpawnCuadrilla2(FVector Centro);

    // Revisión periódica
    void RevisarCuadrilla1();
};
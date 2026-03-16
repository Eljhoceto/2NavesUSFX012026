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

    TArray<AEnemigo*> AEnemigos;
    int32 CantidadNaves = 355;

    // Timers
    FTimerHandle TimerCiclo;

    // Funciones de cada fase
    void FaseMovimientoAutonomo();
    void FaseTornadoVertical();
    void FaseMovimientoAutonomo2();
    void FaseTornadoHorizontal();

    APawn* PlayerPawn;

    // Duración de cada fase en segundos
    float DuracionAutonomo = 20.0f;
    float DuracionTornado = 20.0f;
};
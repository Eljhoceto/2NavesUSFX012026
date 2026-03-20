#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESUSFX_012026_API AEnemigo : public AActor
{
    GENERATED_BODY()

public:
    AEnemigo();
    UStaticMeshComponent* MallaEnemigo;
    float Velocidad = 1000.0f;

    // Tiempo en segundos antes de destruirse (0 = no se destruye)
    float TiempoVida = 0.0f;

protected:
    TArray<FVector> PuntosPatrulla;
    int32 IndiceActual = 0;

    // Timer de vida — cada hijo lo usa si TiempoVida > 0
    FTimerHandle TimerVida;

    virtual void BeginPlay() override;
    virtual void Mover(float DeltaTime); // polimorfismo

public:
    virtual void Tick(float DeltaTime) override;
};
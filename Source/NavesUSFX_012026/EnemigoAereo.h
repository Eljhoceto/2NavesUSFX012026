#pragma once
#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAereo.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoAereo : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoAereo();

protected:
    virtual void BeginPlay() override;
    virtual void Mover(float DeltaTime) override; // movimiento aéreo
};
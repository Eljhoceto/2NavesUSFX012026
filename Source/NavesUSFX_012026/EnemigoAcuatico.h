#pragma once
#include "CoreMinimal.h"
#include "Enemigo.h"
#include "EnemigoAcuatico.generated.h"

UCLASS()
class NAVESUSFX_012026_API AEnemigoAcuatico : public AEnemigo
{
    GENERATED_BODY()

public:
    AEnemigoAcuatico();

protected:
    virtual void BeginPlay() override;
    virtual void Mover(float DeltaTime) override; // movimiento acuático
};
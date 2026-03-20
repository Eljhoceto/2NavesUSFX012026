#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

AEnemigo::AEnemigo()
{
    PrimaryActorTick.bCanEverTick = true;
    MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
    RootComponent = MallaEnemigo;
    // Sin mesh aquí, cada hijo carga el suyo
}

void AEnemigo::BeginPlay()
{
    Super::BeginPlay();
    IndiceActual = 0;

    if (TiempoVida > 0.0f)
    {
        GetWorldTimerManager().SetTimer(
            TimerVida,
            FTimerDelegate::CreateLambda([this]()
                {
                    Destroy();
                }),
            TiempoVida,
            false
        );
    }
}

void AEnemigo::Mover(float DeltaTime)
{
    // Base vacía, cada hijo sobreescribe
}

void AEnemigo::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    Mover(DeltaTime); // llama al Mover() del hijo automáticamente
}
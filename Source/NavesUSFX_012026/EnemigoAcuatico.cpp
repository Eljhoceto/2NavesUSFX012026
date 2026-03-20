#include "EnemigoAcuatico.h"
#include "Components/StaticMeshComponent.h"

AEnemigoAcuatico::AEnemigoAcuatico()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Ships_Graveyard/Meshes/SM_ship_01.SM_ship_01")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f)); // ? cambiado
    }
}

void AEnemigoAcuatico::BeginPlay()
{
    Super::BeginPlay();
    FVector PosInicial = GetActorLocation(); // ? ya tiene el Z correcto

    for (int32 i = 0; i < 8; i++)
    {
        float X = FMath::RandRange(-2000.f, 2000.f);
        float Y = FMath::RandRange(-2000.f, 2000.f);
        // Mantener el mismo Z del spawn, no poner 0
        PuntosPatrulla.Add(FVector(PosInicial.X + X, PosInicial.Y + Y, PosInicial.Z));
        // ya hereda el Z correcto del spawn, no necesitas cambiar nada aquí
    }
    Velocidad = FMath::RandRange(400.f, 700.f);
}

void AEnemigoAcuatico::Mover(float DeltaTime)
{
    if (PuntosPatrulla.Num() == 0) return;

    FVector PosActual = GetActorLocation();
    FVector Destino = PuntosPatrulla[IndiceActual];

    // Forzar que el destino tenga el mismo Z del spawn
    Destino.Z = PosActual.Z; // ? nunca cambia la altura

    FVector Direccion = (Destino - PosActual).GetSafeNormal();
    SetActorLocation(PosActual + Direccion * Velocidad * DeltaTime);

    if (FVector::Dist(PosActual, Destino) < 10.f)
    {
        IndiceActual = (IndiceActual + 1) % PuntosPatrulla.Num();
    }
}
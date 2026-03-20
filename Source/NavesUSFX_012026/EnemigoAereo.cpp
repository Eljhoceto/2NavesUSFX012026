#include "EnemigoAereo.h"
#include "Components/StaticMeshComponent.h"

AEnemigoAereo::AEnemigoAereo()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/StarSparrow/Meshes/Examples/SM_StarSparrow09.SM_StarSparrow09")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f)); // ? cambiado
    }
}

void AEnemigoAereo::BeginPlay()
{
    Super::BeginPlay();
    FVector PosInicial = GetActorLocation();

    // Puntos aleatorios en altura (vuela alto)
    for (int32 i = 0; i < 8; i++)
    {
        float X = FMath::RandRange(-2000.f, 2000.f);
        float Y = FMath::RandRange(-2000.f, 2000.f);
        float Z = FMath::RandRange(500.f, 1500.f); // ? altura elevada
        PuntosPatrulla.Add(PosInicial + FVector(X, Y, Z));
    }

    Velocidad = FMath::RandRange(800.f, 1200.f);
}

void AEnemigoAereo::Mover(float DeltaTime)
{
    if (PuntosPatrulla.Num() == 0) return;

    FVector PosActual = GetActorLocation();
    FVector Destino = PuntosPatrulla[IndiceActual];
    FVector Direccion = (Destino - PosActual).GetSafeNormal();

    SetActorLocation(PosActual + Direccion * Velocidad * DeltaTime);

    if (FVector::Dist(PosActual, Destino) < 10.f)
    {
        IndiceActual = (IndiceActual + 1) % PuntosPatrulla.Num();
    }
}
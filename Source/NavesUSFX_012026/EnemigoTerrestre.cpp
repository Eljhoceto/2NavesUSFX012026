#include "EnemigoTerrestre.h"
#include "Components/StaticMeshComponent.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/StarSparrow/Meshes/Examples/SM_StarSparrow17.SM_StarSparrow17")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        // Quita el SetRelativeScale3D de aquí
    }
}

void AEnemigoTerrestre::BeginPlay()
{
    Super::BeginPlay();
    FVector PosInicial = GetActorLocation();

    for (int32 i = 0; i < 8; i++)
    {
        float X = FMath::RandRange(-1500.f, 1500.f);
        float Y = FMath::RandRange(-1500.f, 1500.f);
        // Mismo Z del spawn
        PuntosPatrulla.Add(FVector(PosInicial.X + X, PosInicial.Y + Y, PosInicial.Z - 50.0f));
    }
    Velocidad = FMath::RandRange(200.f, 400.f);
}

void AEnemigoTerrestre::Mover(float DeltaTime)
{
    if (PuntosPatrulla.Num() == 0) return;

    FVector PosActual = GetActorLocation();
    FVector Destino = PuntosPatrulla[IndiceActual];
    Destino.Z = PosActual.Z;

    FVector Direccion = (Destino - PosActual).GetSafeNormal();
    SetActorLocation(PosActual + Direccion * Velocidad * DeltaTime);

    // LineTrace hacia abajo para detectar el suelo
    FHitResult Hit;
    FVector Inicio = GetActorLocation();
    FVector Fin = Inicio + FVector(0.f, 0.f, -500.f); // rayo hacia abajo

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this); // ignorarse a sí mismo

    bool bGolpeo = GetWorld()->LineTraceSingleByChannel(
        Hit,
        Inicio,
        Fin,
        ECC_Visibility,
        Params
    );

    if (bGolpeo)
    {
        FVector NuevaPosicion = Hit.Location;
        NuevaPosicion.Z += 50.f; // ? sube el actor sobre el suelo
        SetActorLocation(NuevaPosicion);
    }

    if (FVector::Dist(PosActual, Destino) < 10.f)
    {
        IndiceActual = (IndiceActual + 1) % PuntosPatrulla.Num();
    }
}
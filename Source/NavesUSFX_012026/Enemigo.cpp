#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

AEnemigo::AEnemigo()
{
    PrimaryActorTick.bCanEverTick = true;
    MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
    RootComponent = MallaEnemigo;
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("/Script/Engine.StaticMesh'/Game/StarSparrow/Meshes/Examples/SM_StarSparrow09.SM_StarSparrow09'"));
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetWorldScale3D(FVector(0.3f, 0.3f, 0.3f));
    }
}

void AEnemigo::BeginPlay()
{
    Super::BeginPlay();
    FVector PosInicial = GetActorLocation();

    for (int32 i = 0; i < 500; i++)
    {
        float X = FMath::RandRange(-2000.f, 2000.f);
        float Y = FMath::RandRange(-2000.f, 2000.f);
        float Z = FMath::RandRange(0.f, 500.f);
        PuntosPatrulla.Add(PosInicial + FVector(X, Y, Z));
    }

    Velocidad = FMath::RandRange(800.f, 1200.f);
    IndiceActual = 0;
}

void AEnemigo::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    FVector PosActual = GetActorLocation();

    if (bMovimientoAutonomo)
    {
        // Patrulla aleatoria
        if (PuntosPatrulla.Num() == 0) return;
        FVector Destino = PuntosPatrulla[IndiceActual];
        FVector Direccion = (Destino - PosActual).GetSafeNormal();
        SetActorLocation(PosActual + Direccion * Velocidad * DeltaTime);
        if (FVector::Dist(PosActual, Destino) < 10.f)
        {
            IndiceActual = (IndiceActual + 1) % PuntosPatrulla.Num();
        }
    }
    else if (bTornadoVertical)
    {
        AnguloTornado += DeltaTime * 150.f;

        int32 TotalNaves = 355;
        int32 TotalAnillos = 10;

        // Fórmula: calcular en qué anillo está esta nave
        // Distribución: anillo base tiene más naves, punta menos
        // Pesos: 30, 25, 20, 15, 10, 7, 5 (suma aproximada 100%, escala a 200)
        int32 NavesAnillo[10] = { 100, 85, 65, 45, 25, 15, 10, 5, 3 ,2};

        // Encontrar anillo usando fórmula acumulativa
        int32 Anillo = 0;
        int32 Acumulado = 0;
        int32 PosEnAnillo = 0;
        for (int32 a = 0; a < TotalAnillos; a++)
        {
            if (IndiceEnFormacion < Acumulado + NavesAnillo[a])
            {
                Anillo = a;
                PosEnAnillo = IndiceEnFormacion - Acumulado;
                break;
            }
            Acumulado += NavesAnillo[a];
        }

        int32 TotalEnAnillo = NavesAnillo[Anillo];
        float PorcentajeAnillo = (float)Anillo / (TotalAnillos - 1); // 0.0=base, 1.0=punta

        // Radio decrece de base a punta
        float RadioBase = 1400.f;
        float RadioPunta = 80.f;
        float Radio = FMath::Lerp(RadioBase, RadioPunta, PorcentajeAnillo);

        // Altura: base arriba, punta abajo
        float AlturaBase = -2055.f + 300.f;
        float AlturaTope = AlturaBase + 3200.f;
        float AlturaNave = FMath::Lerp(AlturaTope, AlturaBase + 100.f, PorcentajeAnillo);

        float AnguloPropio = (360.f / TotalEnAnillo) * PosEnAnillo;
        float Radianes = FMath::DegreesToRadians(AnguloTornado + AnguloPropio);

        FVector NuevaPosicion = FVector(
            PosicionDestinoGameMode.X + Radio * FMath::Cos(Radianes),
            PosicionDestinoGameMode.Y + Radio * FMath::Sin(Radianes),
            AlturaNave
        );

        SetActorLocation(NuevaPosicion);
    }
    else if (bTornadoHorizontal)
    {
        AnguloTornado += DeltaTime * 150.f;

        int32 TotalAnillos = 10;
        int32 NavesAnillo[10] = { 100, 85, 65, 45, 25, 15, 10, 5, 3 ,2 };

        int32 Anillo = 0;
        int32 Acumulado = 0;
        int32 PosEnAnillo = 0;
        for (int32 a = 0; a < TotalAnillos; a++)
        {
            if (IndiceEnFormacion < Acumulado + NavesAnillo[a])
            {
                Anillo = a;
                PosEnAnillo = IndiceEnFormacion - Acumulado;
                break;
            }
            Acumulado += NavesAnillo[a];
        }

        int32 TotalEnAnillo = NavesAnillo[Anillo];
        float PorcentajeAnillo = (float)Anillo / (TotalAnillos - 1);

        float Radio = FMath::Lerp(1400.f, 80.f, PorcentajeAnillo);

        // Centro fijo para todos los anillos → tornado no se inclina
        float AlturaCentro = -2055.f + 1500.f; // altura fija al centro del tornado

        // Eje del tornado a lo largo de Y (de lado a lado del pawn)
        float DesplazamientoY = FMath::Lerp(-1400.f, 1400.f, PorcentajeAnillo);

        float AnguloPropio = (360.f / TotalEnAnillo) * PosEnAnillo;
        float Radianes = FMath::DegreesToRadians(AnguloTornado + AnguloPropio);

        FVector NuevaPosicion = FVector(
            PosicionDestinoGameMode.X + Radio * FMath::Cos(Radianes),
            PosicionDestinoGameMode.Y + DesplazamientoY,
            AlturaCentro + Radio * FMath::Sin(Radianes)
        );

        SetActorLocation(NuevaPosicion);
    }
}
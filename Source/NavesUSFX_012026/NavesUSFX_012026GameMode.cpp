#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Character.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

// Clases intermedias
#include "EnemigoAereo.h"
#include "EnemigoTerrestre.h"
#include "EnemigoAcuatico.h"

// Cuadrilla 1 - hijos de EnemigoAereo
#include "EAHelicoptero.h"
#include "EAAvion.h"
#include "EADron.h"

// Cuadrilla 2 - hijos de EnemigoTerrestre
#include "ETSoldado.h"
#include "ETTanque.h"
#include "ETCamion.h"
#include "ETBlindado.h"

// Cuadrilla 2 - hijos de EnemigoAcuatico
#include "EABarco.h"
#include "EALancha.h"
#include "EAMotoAcuatica.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(
        TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter")
    );
    if (PlayerPawnBPClass.Class != NULL)
    {
        DefaultPawnClass = PlayerPawnBPClass.Class;
    }
}

void ANavesUSFX_012026GameMode::BeginPlay()
{
    Super::BeginPlay();
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    AActor* PS = UGameplayStatics::GetActorOfClass(Mundo, APlayerStart::StaticClass());
    FVector Centro = PS ? PS->GetActorLocation() : FVector::ZeroVector;

    // Solo aparece la cuadrilla 1 al inicio
    SpawnCuadrilla1(Centro);

    // Cada 2 segundos revisa si la cuadrilla 1 desapareció
    GetWorldTimerManager().SetTimer(
        TimerRevision,
        this,
        &ANavesUSFX_012026GameMode::RevisarCuadrilla1,
        2.0f,   // intervalo
        true    // se repite
    );
}

// ??? CUADRILLA 1 — Aéreos ???????????????????????????????????????????
void ANavesUSFX_012026GameMode::SpawnCuadrilla1(FVector Centro)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    // Polimorfismo: spawneamos hijos pero los guardamos como AEnemigo*
    // Cada uno llama su propio Mover() gracias al polimorfismo

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        // AEAHelicoptero hereda de AEnemigoAereo que hereda de AEnemigo
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y, Centro.Z + 800.f);
        AEnemigo* E = Mundo->SpawnActor<AEAHelicoptero>(AEAHelicoptero::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla1.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y + 600.f, Centro.Z + 1000.f);
        AEnemigo* E = Mundo->SpawnActor<AEAAvion>(AEAAvion::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla1.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y + 1200.f, Centro.Z + 600.f);
        AEnemigo* E = Mundo->SpawnActor<AEADron>(AEADron::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla1.Add(E);
    }
}

// ??? CUADRILLA 2 — Terrestres + Acuáticos ???????????????????????????
void ANavesUSFX_012026GameMode::SpawnCuadrilla2(FVector Centro)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    // Terrestres — al nivel del suelo
    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y, Centro.Z + 300.0f);
        AEnemigo* E = Mundo->SpawnActor<AETSoldado>(AETSoldado::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y + 600.f, Centro.Z);
        AEnemigo* E = Mundo->SpawnActor<AETTanque>(AETTanque::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y + 1200.f, Centro.Z);
        AEnemigo* E = Mundo->SpawnActor<AETCamion>(AETCamion::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y + 1800.f, Centro.Z);
        AEnemigo* E = Mundo->SpawnActor<AETBlindado>(AETBlindado::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    // Acuáticos — debajo del suelo
    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y - 600.f, Centro.Z - 1600.f);
        AEnemigo* E = Mundo->SpawnActor<AEABarco>(AEABarco::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y - 1200.f, Centro.Z - 1200.f);
        AEnemigo* E = Mundo->SpawnActor<AEALancha>(AEALancha::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }

    for (int32 i = 0; i < CantidadPorTipo; i++)
    {
        FVector Pos = FVector(Centro.X + i * 600.f, Centro.Y - 1800.f, Centro.Z - 1200.f);
        AEnemigo* E = Mundo->SpawnActor<AEAMotoAcuatica>(AEAMotoAcuatica::StaticClass(), Pos, FRotator::ZeroRotator);
        if (E) Cuadrilla2.Add(E);
    }
}

// ??? REVISIÓN DEL TIMER ??????????????????????????????????????????????
void ANavesUSFX_012026GameMode::RevisarCuadrilla1()
{
    // Quitar del array los que ya fueron destruidos
    Cuadrilla1.RemoveAll([](AEnemigo* E)
        {
            return E == nullptr || !IsValid(E);
        });

    // Si ya no queda ninguno ? spawneamos cuadrilla 2
    if (Cuadrilla1.Num() == 0)
    {
        GetWorldTimerManager().ClearTimer(TimerRevision);

        UWorld* Mundo = GetWorld();
        if (!Mundo) return;

        AActor* PS = UGameplayStatics::GetActorOfClass(Mundo, APlayerStart::StaticClass());
        FVector Centro = PS ? PS->GetActorLocation() : FVector::ZeroVector;

        SpawnCuadrilla2(Centro);
    }
}

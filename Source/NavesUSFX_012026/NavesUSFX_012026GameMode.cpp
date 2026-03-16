#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Character.h"
#include "UObject/ConstructorHelpers.h"
#include "Enemigo.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
    static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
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

    for (int32 i = 0; i < CantidadNaves; i++)
    {
        FVector Posicion = Centro + FVector(i * 600.f, 0.f, 200.f);
        AEnemigo* NuevaNave = Mundo->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), Posicion, FRotator::ZeroRotator);
        if (NuevaNave)
        {
            NuevaNave->IndiceEnFormacion = i;
            AEnemigos.Add(NuevaNave);
            UE_LOG(LogTemp, Warning, TEXT("Nave %d spawneada"), i);
        }
    }

    // Inicia el ciclo con movimiento autónomo
    FaseMovimientoAutonomo();
}

void ANavesUSFX_012026GameMode::FaseMovimientoAutonomo()
{
    UE_LOG(LogTemp, Warning, TEXT("FASE: Movimiento Autonomo"));

    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            Nave->bMovimientoAutonomo = true;
            Nave->bTornadoVertical = false;
            Nave->bTornadoHorizontal = false;
        }
    }

    // Después de 10s ? tornado vertical
    GetWorldTimerManager().SetTimer(
        TimerCiclo,
        this,
        &ANavesUSFX_012026GameMode::FaseTornadoVertical,
        DuracionAutonomo,
        false
    );
}

void ANavesUSFX_012026GameMode::FaseTornadoVertical()
{
    UE_LOG(LogTemp, Warning, TEXT("FASE: Tornado Vertical"));

    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn) return;

    FVector Centro = PlayerPawn->GetActorLocation();

    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            Nave->bMovimientoAutonomo = false;
            Nave->bTornadoVertical = true;
            Nave->bTornadoHorizontal = false;
            Nave->AnguloTornado = 0.f;
            Nave->PosicionDestinoGameMode = Centro;
        }
    }

    // Después de 10s ? movimiento autónomo
    GetWorldTimerManager().SetTimer(
        TimerCiclo,
        this,
        &ANavesUSFX_012026GameMode::FaseMovimientoAutonomo2,
        DuracionTornado,
        false
    );
}

void ANavesUSFX_012026GameMode::FaseMovimientoAutonomo2()
{
    UE_LOG(LogTemp, Warning, TEXT("FASE: Movimiento Autonomo 2"));

    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            Nave->bMovimientoAutonomo = true;
            Nave->bTornadoVertical = false;
            Nave->bTornadoHorizontal = false;
        }
    }

    // Después de 10s ? tornado horizontal
    GetWorldTimerManager().SetTimer(
        TimerCiclo,
        this,
        &ANavesUSFX_012026GameMode::FaseTornadoHorizontal,
        DuracionAutonomo,
        false
    );
}

void ANavesUSFX_012026GameMode::FaseTornadoHorizontal()
{
    UE_LOG(LogTemp, Warning, TEXT("FASE: Tornado Horizontal"));

    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
    if (!PlayerPawn) return;

    FVector Centro = PlayerPawn->GetActorLocation();

    for (AEnemigo* Nave : AEnemigos)
    {
        if (Nave)
        {
            Nave->bMovimientoAutonomo = false;
            Nave->bTornadoVertical = false;
            Nave->bTornadoHorizontal = true;
            Nave->AnguloTornado = 0.f;
            Nave->PosicionDestinoGameMode = Centro;
        }
    }

    // Después de 10s ? vuelve al inicio del ciclo
    GetWorldTimerManager().SetTimer(
        TimerCiclo,
        this,
        &ANavesUSFX_012026GameMode::FaseMovimientoAutonomo,
        DuracionTornado,
        false
    );
}
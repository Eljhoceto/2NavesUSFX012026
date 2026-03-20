#include "ETSoldado.h"
#include "Components/StaticMeshComponent.h"

AETSoldado::AETSoldado()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Fab/Animated_Tactical_Soldier/soldier.soldier")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
    }
}
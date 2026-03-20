#include "ETBlindado.h"
#include "Components/StaticMeshComponent.h"

AETBlindado::AETBlindado()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/M4_Sherman/Models/SM_M4_Hull.SM_M4_Hull")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(1.0f, 1.0f, 1.0f));
    }
}
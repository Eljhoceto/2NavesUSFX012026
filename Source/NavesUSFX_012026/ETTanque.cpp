#include "ETTanque.h"
#include "Components/StaticMeshComponent.h"

AETTanque::AETTanque()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/T-34-85/Models/SM_T-34-85.SM_T-34-85")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.8f, 0.8f, 0.8f));
    }
}
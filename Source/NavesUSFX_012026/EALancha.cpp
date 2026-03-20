#include "EALancha.h"
#include "Components/StaticMeshComponent.h"

AEALancha::AEALancha()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Ships_Graveyard/Meshes/SM_ship_01a.SM_ship_01a")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.3f));
    }
}
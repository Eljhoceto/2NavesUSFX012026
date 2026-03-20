#include "EAAvion.h"
#include "Components/StaticMeshComponent.h"

AEAAvion::AEAAvion()
{
    TiempoVida = 20.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/StarSparrow/Meshes/Examples/SM_StarSparrow16.SM_StarSparrow16")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
    }
}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           
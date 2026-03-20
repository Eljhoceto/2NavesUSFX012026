#include "EADron.h"
#include "Components/StaticMeshComponent.h"

AEADron::AEADron()
{
    TiempoVida = 20.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Script/Engine.StaticMesh'/Game/StarSparrow/Meshes/Examples/SM_StarSparrow11.SM_StarSparrow11'")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
    }
}                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                   
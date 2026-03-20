#include "EAHelicoptero.h"
#include "Components/StaticMeshComponent.h"

AEAHelicoptero::AEAHelicoptero()
{
    TiempoVida = 20.0f; // se destruye a los 20s ? activa cuadrilla 2

    //Aquí agregas tu asset cuando lo tengas:
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
         TEXT("/Game/StarSparrow/Meshes/Examples/SM_StarSparrow16.SM_StarSparrow16")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
    }
}
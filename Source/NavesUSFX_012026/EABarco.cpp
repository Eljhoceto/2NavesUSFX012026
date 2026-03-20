#include "EABarco.h"
#include "Components/StaticMeshComponent.h"

AEABarco::AEABarco()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Ships_Graveyard/Meshes/SM_ship_01.SM_ship_01")
    );
    if (MallaAsset.Succeeded())
    {
       MallaEnemigo->SetStaticMesh(MallaAsset.Object);
       MallaEnemigo->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.2f));
    }
}
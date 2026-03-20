#include "EAMotoAcuatica.h"
#include "Components/StaticMeshComponent.h"

AEAMotoAcuatica::AEAMotoAcuatica()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Ships_Graveyard/Meshes/SM_Boat_01.SM_boat_01")
    );
    if (MallaAsset.Succeeded())
    {
       MallaEnemigo->SetStaticMesh(MallaAsset.Object);
       MallaEnemigo->SetRelativeScale3D(FVector(0.7f, 0.7f, 0.7f));
    }
}
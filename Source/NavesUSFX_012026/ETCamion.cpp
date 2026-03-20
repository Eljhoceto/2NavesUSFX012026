#include "ETCamion.h"
#include "Components/StaticMeshComponent.h"

AETCamion::AETCamion()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(
        TEXT("/Game/Fab/Retextured_M725_Military_Ambulance/retextured_m725_military_ambulance.retextured_m725_military_ambulance")
    );
    if (MallaAsset.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(MallaAsset.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(0.0099f, 0.0099f, 0.0099f));
    }
}
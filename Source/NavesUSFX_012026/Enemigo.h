// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESUSFX_012026_API AEnemigo : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AEnemigo();

	UStaticMeshComponent* MallaEnemigo;

	bool bMovimientoAutonomo = true;
	FVector PosicionDestinoGameMode;

	bool bTornadoVertical = false;
	bool bTornadoHorizontal = false;
	float AnguloTornado = 0.0f;
	int32 IndiceEnFormacion = 0;
	float VelocidadFormacion = 1500.0f;


private:
	TArray<FVector> PuntosPatrulla;
	int32 IndiceActual;
	float Velocidad = 1000.0f;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

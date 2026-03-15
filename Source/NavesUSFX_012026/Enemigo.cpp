// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("/Script/Engine.StaticMesh'/Game/StarSparrow/Meshes/Examples/SM_StarSparrow09.SM_StarSparrow09'"));
	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}
}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

	FVector PosInicial = GetActorLocation();
	// Sirve para ver por donde patrulla

	// Cuadrado
	PuntosPatrulla.Add(PosInicial + FVector(0.f, 0.f, 0.f));
	PuntosPatrulla.Add(PosInicial + FVector(800.f, 0.f, 0.f));
	PuntosPatrulla.Add(PosInicial + FVector(800.f, 800.f, 0.f));
	PuntosPatrulla.Add(PosInicial + FVector(0.f, 800.f, 0.f));


	// Zigzag
	PuntosPatrulla.Add(PosInicial +  FVector(200.f, 0.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(400.f, 400.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(600.f, 0.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(800.f, 400.f, 0.f));


	// Circulo
	float Radio = 400.f;
	FVector Centro = PosInicial + FVector(400.f, 400.f, 0.f);
	PuntosPatrulla.Add(Centro + FVector(Radio, 0.f, 0.f));
	PuntosPatrulla.Add(Centro + FVector(283.f, 283.f, 0.f));
	PuntosPatrulla.Add(Centro + FVector(0.f, Radio, 0.f));
	PuntosPatrulla.Add(Centro + FVector(-283.f, 283.f, 0.f));
	PuntosPatrulla.Add(Centro + FVector(-Radio, 0.f, 0.f));
	PuntosPatrulla.Add(Centro + FVector(-283.f, -283.f, 0.f));
	PuntosPatrulla.Add(Centro + FVector(0.f, -Radio, 0.f));
	PuntosPatrulla.Add(Centro + FVector(283.f, -283.f, 0.f));

	// Espiral hacia afuera
	PuntosPatrulla.Add(PosInicial +  FVector(200.f, 100.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(500.f, 300.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(900.f, 600.f, 0.f));
	PuntosPatrulla.Add(PosInicial +  FVector(1200.f, 1000.f, 0.f));

	IndiceActual = 0;
	
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (PuntosPatrulla.Num() == 0) return;

	// Punto destino actual
	FVector Destino = PuntosPatrulla[IndiceActual];
	FVector PosActual = GetActorLocation();

	// Dirección hacia el destino
	FVector Direccion = (Destino - PosActual).GetSafeNormal();

	// Mover hacia el destino
	SetActorLocation(PosActual + Direccion * Velocidad * DeltaTime);

	// Si llegó al punto, avanzar al siguiente
	if (FVector::Dist(PosActual, Destino) < 10.f)
	{
		IndiceActual = (IndiceActual + 1) % PuntosPatrulla.Num();
	}
}


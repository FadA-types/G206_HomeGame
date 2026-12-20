// Fill out your copyright notice in the Description page of Project Settings.


#include "ATreasureChest.h"
#include "Components/BoxComponent.h"

#include "GameFramework/Character.h"

// Sets default values
AATreasureChest::AATreasureChest()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//Set up the mesh for this actor
	TreasureMesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh Comp");

	//change overlap events
	TreasureMesh->SetGenerateOverlapEvents(false);

	//Set up the box Collider, Attach it as root and make treasure mesh child
	BoxCollider = CreateDefaultSubobject<UBoxComponent>("Collision Detection");
	SetRootComponent(BoxCollider);
	TreasureMesh->SetupAttachment(BoxCollider);

	//Setup Default value to false
	bCollected = false;
}

// Called when the game starts or when spawned
void AATreasureChest::BeginPlay()
{
	Super::BeginPlay();
	// Bind the overlap event, like wiring up the node in Blueprint
	BoxCollider->OnComponentBeginOverlap.AddDynamic(this, &AATreasureChest::OnBeginOverlapComponentEvent);
}

void AATreasureChest::Collected()
{
	if (bCollected) return;
	bCollected = true;

	UE_LOG(LogTemp, Warning, TEXT("Treasure collected!"));
	Destroy(); // or hide the mesh / play an effect instead
}

void AATreasureChest::OnBeginOverlapComponentEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// Only react to the player's character
	if (Cast<ACharacter>(OtherActor))
	{
		Collected();
	}
}

// Called every frame
void AATreasureChest::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ATreasureChest.generated.h"


class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class G206_HOMEGAME_API AATreasureChest : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AATreasureChest();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	//Setup mesh of this actor
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent>TreasureMesh;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UBoxComponent>BoxCollider;

	UFUNCTION()
	void Collected();

	UFUNCTION()
	void OnBeginOverlapComponentEvent(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	//Determines if this treasure chest has been colected
	UPROPERTY()
	bool bCollected;
};

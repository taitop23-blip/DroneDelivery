// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/TriggerBox.h" 
#include "RandomActor.generated.h"

UCLASS()
class HW06_API ARandomActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ARandomActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Spawn Settings")
	ATriggerBox* SpawnArea;

	UPROPERTY(EditAnywhere, Category = "Spawn Settings")
	TSubclassOf<AActor> PlatformClass;

	UPROPERTY(EditAnywhere, Category = "Spawn Settings")
	float MinDistance;

	UPROPERTY(EditAnywhere, Category = "Spawn Settings")
	float MaxDistance;

	UPROPERTY(EditAnywhere, Category = "Spawn Settings")
	AActor* StartPoint;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};

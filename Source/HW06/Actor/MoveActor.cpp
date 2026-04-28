// Fill out your copyright notice in the Description page of Project Settings.


#include "MoveActor.h"

// Sets default values
AMoveActor::AMoveActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MoveSpeed = 200.0f;
	MaxRange = 500.0f;

    MoveDirection = FVector(1.0f, 0.0f, 0.0f);

}

// Called when the game starts or when spawned
void AMoveActor::BeginPlay(){
	Super::BeginPlay();
	
	StartLocation = GetActorLocation();

	CurrentDistance = 0.0f;
	bIsMovingForward = true;
}

// Called every frame
void AMoveActor::Tick(float DeltaTime){
    Super::Tick(DeltaTime);

    if (bIsMovingForward){
        CurrentDistance += MoveSpeed * DeltaTime;

        if (CurrentDistance >= MaxRange){
            CurrentDistance = MaxRange; 
            bIsMovingForward = false;   
        }
    }
    else{
        CurrentDistance -= MoveSpeed * DeltaTime; 

        if (CurrentDistance <= 0.0f){
            CurrentDistance = 0.0f;   
            bIsMovingForward = true;  
        }
    }

    FVector NewLocation = StartLocation + (MoveDirection * CurrentDistance);
    SetActorLocation(NewLocation);
}




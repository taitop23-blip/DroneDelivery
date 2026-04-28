// Fill out your copyright notice in the Description page of Project Settings.


#include "RandomActor.h"
#include "Components/BoxComponent.h"

// Sets default values
ARandomActor::ARandomActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

    MinDistance = 100.0f;
    MaxDistance = 150.0f;

}

// Called when the game starts or when spawned
void ARandomActor::BeginPlay()
{
    Super::BeginPlay();

    if (!SpawnArea || !PlatformClass || !StartPoint) return;

    UBoxComponent* BoxComponent = Cast<UBoxComponent>(SpawnArea->GetCollisionComponent());
    if (!BoxComponent) return;

    FVector Center = SpawnArea->GetActorLocation();
    FVector Extent = BoxComponent->GetScaledBoxExtent();

    TArray<FVector> SpawnedLocations;

    FVector PreviousLocation = StartPoint->GetActorLocation();

    for (int32 i = 0; i < 10; ++i)
    {
        FVector SpawnLocation;
        bool bFoundValidLocation = false;

        for (int32 Attempt = 0; Attempt < 50; ++Attempt)
        {
            if (i == 0)
            {
                FVector RandomOffset = FVector(
                    FMath::RandRange(-Extent.X, Extent.X),
                    FMath::RandRange(-Extent.Y, Extent.Y),
                    FMath::RandRange(-Extent.Z, Extent.Z)
                );
                SpawnLocation = PreviousLocation;
            }
            else
            {
                FVector RandomDirection = FMath::VRand();
                float RandomDist = FMath::RandRange(MinDistance, MaxDistance);
                SpawnLocation = PreviousLocation + (RandomDirection * RandomDist);
            }

            bool bIsInsideX = (SpawnLocation.X >= Center.X - Extent.X) && (SpawnLocation.X <= Center.X + Extent.X);
            bool bIsInsideY = (SpawnLocation.Y >= Center.Y - Extent.Y) && (SpawnLocation.Y <= Center.Y + Extent.Y);
            bool bIsInsideZ = (SpawnLocation.Z >= Center.Z - Extent.Z) && (SpawnLocation.Z <= Center.Z + Extent.Z);

            if (!bIsInsideX || !bIsInsideY || !bIsInsideZ)
            {
                continue; 
            }

            bool bTooClose = false;
            for (const FVector& ExistingLoc : SpawnedLocations)
            {
                if (FVector::Dist(SpawnLocation, ExistingLoc) < MinDistance)
                {
                    bTooClose = true;
                    break;
                }
            }

            if (!bTooClose)
            {
                bFoundValidLocation = true; 
                break;
            }
        }

        if (bFoundValidLocation)
        {
            FRotator SpawnRotation = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);
            GetWorld()->SpawnActor<AActor>(PlatformClass, SpawnLocation, SpawnRotation);

            SpawnedLocations.Add(SpawnLocation);
            PreviousLocation = SpawnLocation;
        }
    }
}

// Called every frame
void ARandomActor::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime);

}


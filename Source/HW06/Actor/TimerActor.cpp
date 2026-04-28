// Fill out your copyright notice in the Description page of Project Settings.


#include "TimerActor.h"

// Sets default values
ATimerActor::ATimerActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
    DisappearDelay = 3.0f;

    TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
    RootComponent = TriggerBox;

    TriggerBox->SetBoxExtent(FVector(50.f, 50.f, 20.f));
}

// Called when the game starts or when spawned
void ATimerActor::BeginPlay()
{
	Super::BeginPlay();

    TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATimerActor::OnOverlapBegin);
	
}

void ATimerActor::HidePlatform()
{
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
}

void ATimerActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{

    if (OtherActor && (OtherActor != this))
    {
        GetWorld()->GetTimerManager().SetTimer(
            DisappearTimerHandle,
            this,
            &ATimerActor::HidePlatform,
            DisappearDelay,
            false
        );
    }
}

// Called every frame
void ATimerActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


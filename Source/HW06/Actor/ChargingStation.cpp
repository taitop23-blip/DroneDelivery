#include "ChargingStation.h"
#include "ChargingStationUI.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DronePawn.h"
#include "GameFramework/PlayerController.h"

AChargingStation::AChargingStation()
{
    PrimaryActorTick.bCanEverTick = false;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    InteractVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractVolume"));
    InteractVolume->SetupAttachment(RootComponent);
    InteractVolume->SetBoxExtent(FVector(140.f, 140.f, 100.f));
    InteractVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractVolume->SetGenerateOverlapEvents(true);
}

void AChargingStation::BeginPlay()
{
    Super::BeginPlay();

    if (InteractVolume)
    {
        InteractVolume->OnComponentBeginOverlap.AddDynamic(this, &AChargingStation::OnOverlapBegin);
        InteractVolume->OnComponentEndOverlap.AddDynamic(this, &AChargingStation::OnOverlapEnd);
    }
}

FVector AChargingStation::GetWorkerDockLocation() const
{
    return GetActorLocation() + WorkerDockOffset;
}

void AChargingStation::OpenChargingUI(APlayerController* PC)
{
    if (!PC || !ChargingWidgetClass)
    {
        return;
    }

    if (!ChargingWidgetInstance)
    {
        ChargingWidgetInstance = CreateWidget<UChargingStationUI>(PC, ChargingWidgetClass);
        if (ChargingWidgetInstance)
        {
            ChargingWidgetInstance->SetOwningStation(this);
        }
    }

    if (!ChargingWidgetInstance)
    {
        return;
    }

    ChargingWidgetInstance->RefreshFromStation();

    if (!ChargingWidgetInstance->IsInViewport())
    {
        ChargingWidgetInstance->AddToViewport();
    }

    PC->bShowMouseCursor = true;
    FInputModeUIOnly InputMode;
    if (ChargingWidgetInstance->GetCachedWidget().IsValid())
    {
        InputMode.SetWidgetToFocus(ChargingWidgetInstance->GetCachedWidget());
    }
    PC->SetInputMode(InputMode);
}

void AChargingStation::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        Drone->ActiveChargingStation = this;
    }
}

void AChargingStation::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        if (Drone->ActiveChargingStation == this)
        {
            Drone->ActiveChargingStation = nullptr;
        }
    }
}

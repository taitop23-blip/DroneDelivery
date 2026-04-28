#include "QuestComputer.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "GameFramework/PlayerController.h"
#include "QuestStatusUI.h"
#include "QuestUI.h"

AQuestComputer::AQuestComputer()
{
    PrimaryActorTick.bCanEverTick = false;

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    RootComponent = MeshComp;

    InteractVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("InteractVolume"));
    InteractVolume->SetupAttachment(RootComponent);
    InteractVolume->SetBoxExtent(FVector(150.f, 150.f, 100.f));
    InteractVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractVolume->SetGenerateOverlapEvents(true);

    ParcelSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("ParcelSpawnPoint"));
    ParcelSpawnPoint->SetupAttachment(RootComponent);
    ParcelSpawnPoint->SetRelativeLocation(FVector(150.f, 0.f, 100.f));
}

void AQuestComputer::BeginPlay()
{
    Super::BeginPlay();

    if (InteractVolume)
    {
        InteractVolume->OnComponentBeginOverlap.AddDynamic(this, &AQuestComputer::OnOverlapBegin);
        InteractVolume->OnComponentEndOverlap.AddDynamic(this, &AQuestComputer::OnOverlapEnd);
    }

    if (StatusWidgetClass)
    {
        if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
        {
            StatusWidgetInstance = CreateWidget<UQuestStatusUI>(PC, StatusWidgetClass);
            if (StatusWidgetInstance)
            {
                StatusWidgetInstance->AddToViewport();
                StatusWidgetInstance->HideQuestStatus();
            }
        }
    }
}

void AQuestComputer::GenerateRandomQuest()
{
    if (bIsQuestActive || PossibleDestinations.Num() == 0)
    {
        return;
    }

    int32 RandomIndex = FMath::RandRange(0, PossibleDestinations.Num() - 1);

    if (PossibleDestinations.Num() > 1 && CurrentQuestDestination != NAME_None)
    {
        int32 SafetyCounter = 0;
        while (PossibleDestinations[RandomIndex].ZoneID == CurrentQuestDestination && SafetyCounter < 8)
        {
            RandomIndex = FMath::RandRange(0, PossibleDestinations.Num() - 1);
            ++SafetyCounter;
        }
    }

    const FQuestDestination& SelectedDestination = PossibleDestinations[RandomIndex];
    CurrentQuestDestination = SelectedDestination.ZoneID;
    CurrentQuestDisplayName = SelectedDestination.DisplayName;
    CurrentQuestReward = SelectedDestination.RewardGold;

    if (QuestWidgetInstance)
    {
        QuestWidgetInstance->RefreshFromComputer();
    }
}

bool AQuestComputer::AcceptQuest()
{
    if (bIsQuestActive || !HasGeneratedQuest() || CurrentQuestDisplayName.IsEmpty())
    {
        return false;
    }

    if (!ParcelClass || !GetWorld() || !ParcelSpawnPoint)
    {
        return false;
    }

    if (!StatusWidgetInstance && StatusWidgetClass)
    {
        if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
        {
            StatusWidgetInstance = CreateWidget<UQuestStatusUI>(PC, StatusWidgetClass);
            if (StatusWidgetInstance)
            {
                StatusWidgetInstance->AddToViewport();
            }
        }
    }

    AActor* SpawnedParcel = GetWorld()->SpawnActor<AActor>(ParcelClass, ParcelSpawnPoint->GetComponentLocation(), ParcelSpawnPoint->GetComponentRotation());
    if (!SpawnedParcel)
    {
        return false;
    }

    SpawnedParcel->Tags.AddUnique(FName("Parcel"));
    SpawnedParcel->Tags.AddUnique(CurrentQuestDestination);

    bIsQuestActive = true;
    QuestAcceptedTimeSeconds = GetWorld()->GetTimeSeconds();

    if (StatusWidgetInstance)
    {
        StatusWidgetInstance->ShowQuestStatus(CurrentQuestDisplayName, CurrentQuestReward);
    }

    if (QuestWidgetInstance)
    {
        QuestWidgetInstance->RefreshFromComputer();
    }

    return true;
}

FDeliveryRewardBreakdown AQuestComputer::CalculateRewardBreakdown() const
{
    FDeliveryRewardBreakdown Breakdown;
    Breakdown.BaseReward = CurrentQuestReward;
    Breakdown.ElapsedSeconds = (GetWorld() && QuestAcceptedTimeSeconds > 0.f) ? (GetWorld()->GetTimeSeconds() - QuestAcceptedTimeSeconds) : 0.f;

    float BonusRate = 0.f;
    if (Breakdown.ElapsedSeconds <= 35.f)
    {
        BonusRate = 0.35f;
        Breakdown.BonusDescription = FText::FromString(TEXT("초고속 배송 +35%"));
    }
    else if (Breakdown.ElapsedSeconds <= 60.f)
    {
        BonusRate = 0.15f;
        Breakdown.BonusDescription = FText::FromString(TEXT("빠른 배송 +15%"));
    }
    else if (Breakdown.ElapsedSeconds <= 90.f)
    {
        BonusRate = 0.05f;
        Breakdown.BonusDescription = FText::FromString(TEXT("안정 배송 +5%"));
    }
    else
    {
        Breakdown.BonusDescription = FText::FromString(TEXT("시간 보너스 없음"));
    }

    Breakdown.TimeBonus = FMath::RoundToInt(Breakdown.BaseReward * BonusRate);
    Breakdown.TotalReward = Breakdown.BaseReward + Breakdown.TimeBonus;
    return Breakdown;
}

int32 AQuestComputer::ResolveQuestSuccess(AActor* DeliveredParcel)
{
    const FDeliveryRewardBreakdown Breakdown = CalculateRewardBreakdown();

    if (APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr)
    {
        if (ADeliveryPlayerState* PlayerState = PC->GetPlayerState<ADeliveryPlayerState>())
        {
            PlayerState->RecordSuccessfulDelivery(Breakdown.TotalReward);
        }

        if (ADronePawn* Drone = Cast<ADronePawn>(PC->GetPawn()))
        {
            Drone->NotifyDeliveryReward(Breakdown.TotalReward, Breakdown.TimeBonus);
        }
    }

    if (DeliveredParcel)
    {
        DeliveredParcel->Destroy();
    }

    CompleteQuest();
    return Breakdown.TotalReward;
}

void AQuestComputer::CompleteQuest()
{
    bIsQuestActive = false;
    CurrentQuestDestination = NAME_None;
    CurrentQuestDisplayName = FText::GetEmpty();
    CurrentQuestReward = 0;
    QuestAcceptedTimeSeconds = 0.f;

    if (StatusWidgetInstance)
    {
        StatusWidgetInstance->HideQuestStatus();
    }

    if (QuestWidgetInstance)
    {
        QuestWidgetInstance->ResetQuestUI();
    }

    OnQuestFinished();
}

void AQuestComputer::OpenQuestUI(APlayerController* PC)
{
    if (!PC || !QuestWidgetClass)
    {
        return;
    }

    if (!QuestWidgetInstance)
    {
        QuestWidgetInstance = CreateWidget<UQuestUI>(PC, QuestWidgetClass);
    }

    if (!QuestWidgetInstance)
    {
        return;
    }

    QuestWidgetInstance->SetOwningComputer(this);
    QuestWidgetInstance->RefreshFromComputer();

    if (!QuestWidgetInstance->IsInViewport())
    {
        QuestWidgetInstance->AddToViewport();
    }

    PC->bShowMouseCursor = true;
    FInputModeUIOnly InputMode;
    if (QuestWidgetInstance->GetCachedWidget().IsValid())
    {
        InputMode.SetWidgetToFocus(QuestWidgetInstance->GetCachedWidget());
    }
    PC->SetInputMode(InputMode);
}

void AQuestComputer::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        Drone->ActiveComputer = this;
    }
}

void AQuestComputer::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        if (Drone->ActiveComputer == this)
        {
            Drone->ActiveComputer = nullptr;
        }
    }
}

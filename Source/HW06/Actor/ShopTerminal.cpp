#include "ShopTerminal.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "GameFramework/PlayerController.h"
#include "Pawn/WorkerDrone.h"
#include "ShopUI.h"

AShopTerminal::AShopTerminal()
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

void AShopTerminal::BeginPlay()
{
    Super::BeginPlay();

    if (InteractVolume)
    {
        InteractVolume->OnComponentBeginOverlap.AddDynamic(this, &AShopTerminal::OnOverlapBegin);
        InteractVolume->OnComponentEndOverlap.AddDynamic(this, &AShopTerminal::OnOverlapEnd);
    }
}

void AShopTerminal::CleanupWorkerDroneArray()
{
    for (int32 Index = SpawnedWorkerDrones.Num() - 1; Index >= 0; --Index)
    {
        if (!IsValid(SpawnedWorkerDrones[Index]))
        {
            SpawnedWorkerDrones.RemoveAt(Index);
        }
    }
}

int32 AShopTerminal::GetActiveWorkerDroneCount()
{
    CleanupWorkerDroneArray();
    return SpawnedWorkerDrones.Num();
}

void AShopTerminal::ApplyWorkerDroneUpgrades()
{
    CleanupWorkerDroneArray();

    for (AWorkerDrone* WorkerDrone : SpawnedWorkerDrones)
    {
        if (IsValid(WorkerDrone))
        {
            WorkerDrone->ApplyShopUpgradeState();
        }
    }
}

bool AShopTerminal::TryPurchaseWorkerDrone(APlayerController* PC, FText& OutMessage)
{
    CleanupWorkerDroneArray();

    if (!PC)
    {
        OutMessage = FText::FromString(TEXT("플레이어 컨트롤러를 찾을 수 없습니다."));
        return false;
    }

    ADeliveryPlayerState* PS = PC->GetPlayerState<ADeliveryPlayerState>();
    if (!PS)
    {
        OutMessage = FText::FromString(TEXT("플레이어 상태를 찾을 수 없습니다."));
        return false;
    }

    if (!WorkerDroneClass)
    {
        OutMessage = FText::FromString(TEXT("상점에 WorkerDroneClass가 설정되지 않았습니다."));
        return false;
    }

    const int32 CurrentCount = GetActiveWorkerDroneCount();
    const int32 MaxCount = PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerDrone);
    if (CurrentCount >= MaxCount)
    {
        OutMessage = FText::FromString(TEXT("AI 드론은 최대 2대까지 구매할 수 있습니다."));
        return false;
    }

    const int32 Cost = PS->GetUpgradeCost(EShopUpgradeType::WorkerDrone);
    if (!PS->SpendGold(Cost))
    {
        OutMessage = FText::Format(FText::FromString(TEXT("소지금이 부족합니다. 필요 금액: {0} G")), FText::AsNumber(Cost));
        return false;
    }

    const float SideSign = (CurrentCount % 2 == 0) ? 1.f : -1.f;
    const float ForwardStep = (CurrentCount / 2) * 120.f;
    const FVector SpawnOffset = (GetActorForwardVector() * (WorkerSpawnDistance + ForwardStep)) + (GetActorRightVector() * SideSign * 120.f) + FVector(0.f, 0.f, 80.f);
    const FVector SpawnLocation = GetActorLocation() + SpawnOffset;
    const FRotator SpawnRotation = GetActorRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    AWorkerDrone* SpawnedDrone = GetWorld() ? GetWorld()->SpawnActor<AWorkerDrone>(WorkerDroneClass, SpawnLocation, SpawnRotation, SpawnParams) : nullptr;
    if (!SpawnedDrone)
    {
        PS->RefundGold(Cost);
        OutMessage = FText::FromString(TEXT("AI 드론 생성에 실패했습니다."));
        return false;
    }

    if (!PS->FinalizeSpentUpgrade(EShopUpgradeType::WorkerDrone))
    {
        SpawnedDrone->Destroy();
        PS->RefundGold(Cost);
        OutMessage = FText::FromString(TEXT("AI 드론 구매 상태를 저장하지 못했습니다."));
        return false;
    }

    SpawnedWorkerDrones.Add(SpawnedDrone);
    SpawnedDrone->ApplyShopUpgradeState();

    OutMessage = FText::Format(
        FText::FromString(TEXT("AI 드론 구매 완료! (-{0} G)  현재 보유: {1}/2")),
        FText::AsNumber(Cost),
        FText::AsNumber(SpawnedWorkerDrones.Num())
    );
    return true;
}

void AShopTerminal::OpenShopUI(APlayerController* PC)
{
    if (!PC || !ShopWidgetClass)
    {
        return;
    }

    if (!ShopWidgetInstance)
    {
        ShopWidgetInstance = CreateWidget<UShopUI>(PC, ShopWidgetClass);
        if (ShopWidgetInstance)
        {
            ShopWidgetInstance->SetOwningTerminal(this);
        }
    }

    if (!ShopWidgetInstance)
    {
        return;
    }

    ShopWidgetInstance->RefreshFromPlayerState();

    if (!ShopWidgetInstance->IsInViewport())
    {
        ShopWidgetInstance->AddToViewport();
    }

    PC->bShowMouseCursor = true;
    FInputModeUIOnly InputMode;
    if (ShopWidgetInstance->GetCachedWidget().IsValid())
    {
        InputMode.SetWidgetToFocus(ShopWidgetInstance->GetCachedWidget());
    }
    PC->SetInputMode(InputMode);
}

void AShopTerminal::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        Drone->ActiveShopTerminal = this;
    }
}

void AShopTerminal::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (ADronePawn* Drone = Cast<ADronePawn>(OtherActor))
    {
        if (Drone->ActiveShopTerminal == this)
        {
            Drone->ActiveShopTerminal = nullptr;
        }
    }
}

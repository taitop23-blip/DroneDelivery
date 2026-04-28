#include "DroneStatComponent.h"
#include "DeliveryPlayerState.h"
#include "GameFramework/Pawn.h"

UDroneStatComponent::UDroneStatComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UDroneStatComponent::BeginPlay()
{
    Super::BeginPlay();
    MaxBattery = MaxBatteryLv0;
    CurrentBattery = MaxBattery;

    if (GetOwner())
    {
        LastOwnerLocation = GetOwner()->GetActorLocation();
        bHasInitializedLocation = true;
    }
}

void UDroneStatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!GetOwner())
    {
        return;
    }

    const FVector OwnerLocation = GetOwner()->GetActorLocation();
    if (!bHasInitializedLocation)
    {
        LastOwnerLocation = OwnerLocation;
        bHasInitializedLocation = true;
        return;
    }

    const FVector MovementDelta = OwnerLocation - LastOwnerLocation;
    LastOwnerLocation = OwnerLocation;

    ConsumeBattery(PassiveBatteryDrainPerSecond * DeltaTime);

    const float AscendDistance = FMath::Max(0.f, MovementDelta.Z);
    if (AscendDistance <= KINDA_SMALL_NUMBER)
    {
        return;
    }

    const float DrainAmount = (AscendDistance / 10.f) * MovementDrainPer100Units;
    ConsumeBattery(DrainAmount);
}


void UDroneStatComponent::ApplyUpgradesFromPlayerState(const ADeliveryPlayerState* PlayerState)
{
    if (!PlayerState)
    {
        return;
    }

    const float BatteryRatio = MaxBattery > KINDA_SMALL_NUMBER ? (CurrentBattery / MaxBattery) : 1.f;

    MaxBattery = GetMaxBatteryForLevel(PlayerState->GetUpgradeLevel(EShopUpgradeType::Battery));
    MaxCarryCount = 1 + PlayerState->GetUpgradeLevel(EShopUpgradeType::Cargo);
    CurrentBattery = FMath::Clamp(MaxBattery * BatteryRatio, 0.f, MaxBattery);
}

void UDroneStatComponent::RechargeToFull()
{
    CurrentBattery = MaxBattery;
}

void UDroneStatComponent::AddBattery(float Amount)
{
    if (Amount <= 0.f)
    {
        return;
    }

    CurrentBattery = FMath::Clamp(CurrentBattery + Amount, 0.f, MaxBattery);
}

void UDroneStatComponent::ConsumeBattery(float Amount)
{
    if (Amount <= 0.f)
    {
        return;
    }

    CurrentBattery = FMath::Clamp(CurrentBattery - Amount, 0.f, MaxBattery);
}

float UDroneStatComponent::GetBatteryPercent() const
{
    return MaxBattery > KINDA_SMALL_NUMBER ? CurrentBattery / MaxBattery : 0.f;
}

bool UDroneStatComponent::IsBatteryDepleted() const
{
    return CurrentBattery <= 0.1f;
}

float UDroneStatComponent::GetBaseSpeedMultiplierForLevel(int32 Level) const
{
    switch (Level)
    {
    case 1:
        return SpeedMultiplierLv1;
    case 2:
        return SpeedMultiplierLv2;
    case 3:
        return SpeedMultiplierLv3;
    default:
        return SpeedMultiplierLv0;
    }
}

float UDroneStatComponent::GetMaxBatteryForLevel(int32 Level) const
{
    switch (Level)
    {
    case 1:
        return MaxBatteryLv1;
    case 2:
        return MaxBatteryLv2;
    case 3:
        return MaxBatteryLv3;
    default:
        return MaxBatteryLv0;
    }
}

float UDroneStatComponent::GetEffectiveSpeedMultiplier() const
{
    const APawn* OwnerPawn = Cast<APawn>(GetOwner());
    const ADeliveryPlayerState* PlayerState = OwnerPawn ? OwnerPawn->GetPlayerState<ADeliveryPlayerState>() : nullptr;
    const int32 SpeedLevel = PlayerState ? PlayerState->GetUpgradeLevel(EShopUpgradeType::Speed) : 0;
    const float BaseMultiplier = GetBaseSpeedMultiplierForLevel(SpeedLevel);
    return IsBatteryDepleted() ? (BaseMultiplier * BatteryDepletedSpeedMultiplier) : BaseMultiplier;
}

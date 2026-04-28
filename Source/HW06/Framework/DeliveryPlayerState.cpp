#include "DeliveryPlayerState.h"

ADeliveryPlayerState::ADeliveryPlayerState()
{
    CurrentGold = StartingGold;
}

int32 ADeliveryPlayerState::GetUpgradeLevel(EShopUpgradeType UpgradeType) const
{
    switch (UpgradeType)
    {
    case EShopUpgradeType::Speed:
        return SpeedUpgradeLevel;
    case EShopUpgradeType::Cargo:
        return CargoUpgradeLevel;
    case EShopUpgradeType::Battery:
        return BatteryUpgradeLevel;
    case EShopUpgradeType::WorkerDrone:
        return WorkerDroneOwnedCount;
    case EShopUpgradeType::WorkerSpeed:
        return WorkerDroneSpeedUpgradeLevel;
    case EShopUpgradeType::WorkerCharge:
        return WorkerDroneChargeUpgradeLevel;
    default:
        return 0;
    }
}

int32 ADeliveryPlayerState::GetMaxUpgradeLevel(EShopUpgradeType UpgradeType) const
{
    switch (UpgradeType)
    {
    case EShopUpgradeType::Speed:
        return 3;
    case EShopUpgradeType::Cargo:
        return 2;
    case EShopUpgradeType::Battery:
        return 3;
    case EShopUpgradeType::WorkerDrone:
        return 2;
    case EShopUpgradeType::WorkerSpeed:
        return 3;
    case EShopUpgradeType::WorkerCharge:
        return 3;
    default:
        return 0;
    }
}

int32 ADeliveryPlayerState::GetUpgradeCost(EShopUpgradeType UpgradeType) const
{
    const int32 NextLevel = GetUpgradeLevel(UpgradeType) + 1;

    switch (UpgradeType)
    {
    case EShopUpgradeType::Speed:
        switch (NextLevel)
        {
        case 1: return 450;
        case 2: return 900;
        case 3: return 1600;
        default: return 0;
        }

    case EShopUpgradeType::Cargo:
        switch (NextLevel)
        {
        case 1: return 700;
        case 2: return 1400;
        default: return 0;
        }

    case EShopUpgradeType::Battery:
        switch (NextLevel)
        {
        case 1: return 500;
        case 2: return 1050;
        case 3: return 1800;
        default: return 0;
        }

    case EShopUpgradeType::WorkerDrone:
        switch (NextLevel)
        {
        case 1: return 900;
        case 2: return 1400;
        default: return 0;
        }

    case EShopUpgradeType::WorkerSpeed:
        switch (NextLevel)
        {
        case 1: return 500;
        case 2: return 900;
        case 3: return 1400;
        default: return 0;
        }

    case EShopUpgradeType::WorkerCharge:
        switch (NextLevel)
        {
        case 1: return 400;
        case 2: return 750;
        case 3: return 1200;
        default: return 0;
        }

    default:
        return 0;
    }
}

void ADeliveryPlayerState::AddGold(int32 Amount)
{
    if (Amount <= 0)
    {
        return;
    }

    CurrentGold += Amount;
    LifetimeEarnings += Amount;
}

bool ADeliveryPlayerState::SpendGold(int32 Amount)
{
    if (Amount <= 0)
    {
        return true;
    }

    if (CurrentGold < Amount)
    {
        return false;
    }

    CurrentGold -= Amount;
    return true;
}

void ADeliveryPlayerState::RefundGold(int32 Amount)
{
    if (Amount <= 0)
    {
        return;
    }

    CurrentGold += Amount;
}

bool ADeliveryPlayerState::ApplyUpgradeLevel(EShopUpgradeType UpgradeType)
{
    const int32 CurrentLevel = GetUpgradeLevel(UpgradeType);
    const int32 MaxLevel = GetMaxUpgradeLevel(UpgradeType);
    if (CurrentLevel >= MaxLevel)
    {
        return false;
    }

    switch (UpgradeType)
    {
    case EShopUpgradeType::Speed:
        ++SpeedUpgradeLevel;
        return true;
    case EShopUpgradeType::Cargo:
        ++CargoUpgradeLevel;
        return true;
    case EShopUpgradeType::Battery:
        ++BatteryUpgradeLevel;
        return true;
    case EShopUpgradeType::WorkerDrone:
        ++WorkerDroneOwnedCount;
        return true;
    case EShopUpgradeType::WorkerSpeed:
        ++WorkerDroneSpeedUpgradeLevel;
        return true;
    case EShopUpgradeType::WorkerCharge:
        ++WorkerDroneChargeUpgradeLevel;
        return true;
    default:
        return false;
    }
}

bool ADeliveryPlayerState::PurchaseUpgrade(EShopUpgradeType UpgradeType)
{
    const int32 Cost = GetUpgradeCost(UpgradeType);
    if (Cost <= 0 || !SpendGold(Cost))
    {
        return false;
    }

    if (!ApplyUpgradeLevel(UpgradeType))
    {
        CurrentGold += Cost;
        return false;
    }

    return true;
}

bool ADeliveryPlayerState::FinalizeSpentUpgrade(EShopUpgradeType UpgradeType)
{
    return ApplyUpgradeLevel(UpgradeType);
}

void ADeliveryPlayerState::RecordSuccessfulDelivery(int32 RewardAmount)
{
    ++SuccessfulDeliveries;
    AddGold(RewardAmount);
}

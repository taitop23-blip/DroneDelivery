#pragma once

#include "CoreMinimal.h"
#include "DeliveryTypes.generated.h"

UENUM(BlueprintType)
enum class EShopUpgradeType : uint8
{
    Speed UMETA(DisplayName = "Speed"),
    Cargo UMETA(DisplayName = "Cargo"),
    Battery UMETA(DisplayName = "Battery"),
    WorkerDrone UMETA(DisplayName = "Worker Drone"),
    WorkerSpeed UMETA(DisplayName = "Worker Drone Speed"),
    WorkerCharge UMETA(DisplayName = "Worker Drone Charge Speed")
};

USTRUCT(BlueprintType)
struct FDeliveryRewardBreakdown
{
    GENERATED_BODY()

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reward")
    int32 BaseReward = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reward")
    int32 TimeBonus = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reward")
    int32 TotalReward = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reward")
    float ElapsedSeconds = 0.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reward")
    FText BonusDescription;
};

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "DeliveryTypes.h"
#include "DeliveryPlayerState.generated.h"

UCLASS()
class HW06_API ADeliveryPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    ADeliveryPlayerState();

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 StartingGold = 1000;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Economy")
    int32 CurrentGold = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Economy")
    int32 LifetimeEarnings = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Economy")
    int32 SuccessfulDeliveries = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Upgrade")
    int32 SpeedUpgradeLevel = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Upgrade")
    int32 CargoUpgradeLevel = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Upgrade")
    int32 BatteryUpgradeLevel = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    int32 WorkerDroneOwnedCount = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    int32 WorkerDroneSpeedUpgradeLevel = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    int32 WorkerDroneChargeUpgradeLevel = 0;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 ChargeCost = 60;

    bool ApplyUpgradeLevel(EShopUpgradeType UpgradeType);

public:
    UFUNCTION(BlueprintCallable, Category = "Economy")
    int32 GetCurrentGold() const { return CurrentGold; }

    UFUNCTION(BlueprintCallable, Category = "Economy")
    int32 GetLifetimeEarnings() const { return LifetimeEarnings; }

    UFUNCTION(BlueprintCallable, Category = "Economy")
    int32 GetSuccessfulDeliveries() const { return SuccessfulDeliveries; }

    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    int32 GetUpgradeLevel(EShopUpgradeType UpgradeType) const;

    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    int32 GetUpgradeCost(EShopUpgradeType UpgradeType) const;

    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    int32 GetMaxUpgradeLevel(EShopUpgradeType UpgradeType) const;

    UFUNCTION(BlueprintCallable, Category = "Economy")
    int32 GetChargeCost() const { return ChargeCost; }

    UFUNCTION(BlueprintCallable, Category = "Worker Drone")
    int32 GetOwnedWorkerDroneCount() const { return WorkerDroneOwnedCount; }

    UFUNCTION(BlueprintCallable, Category = "Economy")
    void AddGold(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Economy")
    bool SpendGold(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Economy")
    void RefundGold(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    bool PurchaseUpgrade(EShopUpgradeType UpgradeType);

    UFUNCTION(BlueprintCallable, Category = "Upgrade")
    bool FinalizeSpentUpgrade(EShopUpgradeType UpgradeType);

    UFUNCTION(BlueprintCallable, Category = "Economy")
    void RecordSuccessfulDelivery(int32 RewardAmount);
};

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DroneStatComponent.generated.h"

class ADeliveryPlayerState;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class HW06_API UDroneStatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UDroneStatComponent();

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Speed")
    float SpeedMultiplierLv0 = 1.00f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Speed")
    float SpeedMultiplierLv1 = 1.15f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Speed")
    float SpeedMultiplierLv2 = 1.30f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Speed")
    float SpeedMultiplierLv3 = 1.50f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float MaxBatteryLv0 = 100.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float MaxBatteryLv1 = 145.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float MaxBatteryLv2 = 205.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float MaxBatteryLv3 = 280.f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float PassiveBatteryDrainPerSecond = 0.35f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float MovementDrainPer100Units = 0.12f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Battery")
    float CurrentBattery = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Battery")
    float MaxBattery = 100.f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cargo")
    int32 MaxCarryCount = 1;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Battery")
    float BatteryDepletedSpeedMultiplier = 0.5f;

    FVector LastOwnerLocation = FVector::ZeroVector;
    bool bHasInitializedLocation = false;

public:
    UFUNCTION(BlueprintCallable, Category = "Drone")
    void ApplyUpgradesFromPlayerState(const ADeliveryPlayerState* PlayerState);

    UFUNCTION(BlueprintCallable, Category = "Battery")
    void RechargeToFull();

    UFUNCTION(BlueprintCallable, Category = "Battery")
    void AddBattery(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Battery")
    void ConsumeBattery(float Amount);

    UFUNCTION(BlueprintCallable, Category = "Battery")
    float GetBatteryPercent() const;

    UFUNCTION(BlueprintCallable, Category = "Battery")
    bool IsBatteryDepleted() const;

    UFUNCTION(BlueprintCallable, Category = "Speed")
    float GetEffectiveSpeedMultiplier() const;

    UFUNCTION(BlueprintCallable, Category = "Speed")
    float GetBaseSpeedMultiplierForLevel(int32 Level) const;

    UFUNCTION(BlueprintCallable, Category = "Battery")
    float GetMaxBatteryForLevel(int32 Level) const;

    UFUNCTION(BlueprintCallable, Category = "Cargo")
    int32 GetMaxCarryCount() const { return MaxCarryCount; }

    UFUNCTION(BlueprintCallable, Category = "Battery")
    float GetCurrentBattery() const { return CurrentBattery; }

    UFUNCTION(BlueprintCallable, Category = "Battery")
    float GetMaxBattery() const { return MaxBattery; }
};

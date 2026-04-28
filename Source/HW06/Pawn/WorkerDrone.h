#pragma once

#include "CoreMinimal.h"
#include "Pawn/DronePawn.h"
#include "WorkerDrone.generated.h"

class AChargingStation;
class ADeliveryTriggerBox;

// 드론의 현재 AI 상태를 나타내는 열거형
UENUM(BlueprintType)
enum class EWorkerDroneState : uint8
{
    Idle,
    SeekingParcel,
    DeliveringParcel,
    ReturningToCharge,
    Charging
};

UCLASS()
class HW06_API AWorkerDrone : public ADronePawn
{
    GENERATED_BODY()

public:
    AWorkerDrone();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Worker Drone")
    void ApplyShopUpgradeState();

    UFUNCTION(BlueprintCallable, Category = "Worker Drone")
    AActor* FindBestAvailableParcel() const;

    UFUNCTION(BlueprintCallable, Category = "Worker Drone")
    bool TryGrabAssignedParcel();

protected:
    // --- 수치 및 임계값 설정 ---
    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float BasePerformanceScale = 0.60f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float PerformanceScalePerSpeedUpgrade = 0.12f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float LowBatteryThreshold = 0.22f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float EmergencyBatteryThreshold = 0.08f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float ParcelApproachHeight = 90.f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float ChargeRateLv0 = 10.f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float ChargeRateLv1 = 18.f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float ChargeRateLv2 = 26.f;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float ChargeRateLv3 = 36.f;

    // --- AI 상태 및 타겟 변수 ---
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    EWorkerDroneState CurrentState = EWorkerDroneState::Idle;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    TObjectPtr<AActor> CurrentTargetParcel = nullptr;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    TObjectPtr<ADeliveryTriggerBox> CurrentDeliveryZone = nullptr;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Worker Drone")
    TObjectPtr<AChargingStation> TargetChargingStation = nullptr;

    // --- 내부 연산용 캐시 변수 ---
    float CachedDefaultMoveForce = 0.f;
    float CachedDefaultLiftForce = 0.f;
    float CachedDefaultRotationSpeed = 0.f;
    float UpgradeRefreshAccumulator = 0.f;

    // --- AI 핵심 로직 함수 ---
    void UpdateAutonomousLogic(float DeltaTime);
    void PilotTowards(const FVector& WorldTarget, float AcceptanceRadius, float HeightDeadZone = 20.f);
    void HoverInPlace();
    void RefreshTargetsFromWorld();
    FVector GetNextPathPoint(const FVector& TargetLocation);

    // --- 헬퍼 함수 ---
    bool ShouldGoCharge() const;
    bool IsCloseEnough2D(const FVector& WorldTarget, float Radius) const;
    float GetCurrentPerformanceScale() const;
    float GetCurrentChargeRate() const;
    FName ExtractParcelZoneTag(const AActor* ParcelActor) const;
    ADeliveryTriggerBox* FindDeliveryZoneForParcel(const AActor* ParcelActor) const;

    float DockingWaitTimer = 0.f; 
    FVector TargetDockLocation;
};
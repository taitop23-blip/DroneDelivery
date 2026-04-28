#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ChargingStation.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UChargingStationUI;
class UPrimitiveComponent;
class APlayerController;

UCLASS()
class HW06_API AChargingStation : public AActor
{
    GENERATED_BODY()

public:
    AChargingStation();
    void OpenChargingUI(APlayerController* PC);
    int32 GetChargeCost() const { return ChargeCost; }

    UFUNCTION(BlueprintCallable, Category = "Charging")
    FVector GetWorkerDockLocation() const;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* InteractVolume;

    UPROPERTY(EditAnywhere, Category = "Charging")
    int32 ChargeCost = 60;

    UPROPERTY(EditAnywhere, Category = "Charging")
    FVector WorkerDockOffset = FVector(0.f, 0.f, 140.f);

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UChargingStationUI> ChargingWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UChargingStationUI* ChargingWidgetInstance = nullptr;

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};

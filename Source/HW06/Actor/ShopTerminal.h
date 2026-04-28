#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ShopTerminal.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class UShopUI;
class UPrimitiveComponent;
class APlayerController;
class AWorkerDrone;

UCLASS()
class HW06_API AShopTerminal : public AActor
{
    GENERATED_BODY()

public:
    AShopTerminal();
    void OpenShopUI(APlayerController* PC);

    bool TryPurchaseWorkerDrone(APlayerController* PC, FText& OutMessage);
    void ApplyWorkerDroneUpgrades();
    int32 GetActiveWorkerDroneCount();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* InteractVolume;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    TSubclassOf<AWorkerDrone> WorkerDroneClass;

    UPROPERTY(EditAnywhere, Category = "Worker Drone")
    float WorkerSpawnDistance = 260.f;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UShopUI> ShopWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UShopUI* ShopWidgetInstance = nullptr;

    UPROPERTY()
    TArray<TObjectPtr<AWorkerDrone>> SpawnedWorkerDrones;

    void CleanupWorkerDroneArray();

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};

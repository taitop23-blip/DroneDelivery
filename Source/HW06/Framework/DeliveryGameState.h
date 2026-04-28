#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "DeliveryGameState.generated.h"

UCLASS()
class HW06_API ADeliveryGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    int32 CurrentLevelIndex = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    int32 CurrentWaveIndex = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    int32 TotalWaveCountInLevel = 3;

    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    float RemainingWaveTime = 0.f;

    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    int32 SpawnedCountInWave = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Wave")
    bool bIsWaveActive = false;

    UFUNCTION(BlueprintCallable, Category = "Wave")
    void UpdateWaveProgress(int32 InLevel, int32 InWave, int32 InTotalWaves, float InRemainingTime, int32 InSpawnedCount, bool bInWaveActive);
};

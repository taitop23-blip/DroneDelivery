#include "DeliveryGameState.h"

void ADeliveryGameState::UpdateWaveProgress(int32 InLevel, int32 InWave, int32 InTotalWaves, float InRemainingTime, int32 InSpawnedCount, bool bInWaveActive)
{
    CurrentLevelIndex = FMath::Max(1, InLevel);
    CurrentWaveIndex = FMath::Max(1, InWave);
    TotalWaveCountInLevel = FMath::Max(1, InTotalWaves);
    RemainingWaveTime = FMath::Max(0.f, InRemainingTime);
    SpawnedCountInWave = FMath::Max(0, InSpawnedCount);
    bIsWaveActive = bInWaveActive;
}

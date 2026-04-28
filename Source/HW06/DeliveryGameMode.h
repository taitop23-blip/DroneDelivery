#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DeliveryGameMode.generated.h"

class AActor;
class ADeliveryGameState;

USTRUCT(BlueprintType)
struct FWaveConfig
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    float TimeLimitSeconds = 60.f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    int32 SpawnCount = 3;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    float SpawnIntervalSeconds = 2.f;
};

USTRUCT(BlueprintType)
struct FLevelWaveSet
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    TArray<FWaveConfig> Waves;
};

UCLASS()
class HW06_API ADeliveryGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ADeliveryGameMode();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression")
    int32 TotalLevels = 3;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression")
    TArray<FLevelWaveSet> LevelWaveConfigs;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression|Spawn")
    TSubclassOf<AActor> WaveItemClass;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Progression|Spawn")
    FName SpawnPointTag = TEXT("WaveSpawnPoint");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flow")
    bool bAutoStartOnBeginPlay = true;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flow")
    FName MainMenuLevelName = TEXT("MainMenu");

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flow")
    FName GameplayLevelName = TEXT("GamePlay");

    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    int32 CurrentLevelIndex = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    int32 CurrentWaveIndex = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    int32 SpawnedCountInWave = 0;

    UPROPERTY(BlueprintReadOnly, Category = "Progression")
    float RemainingWaveTime = 0.f;

    FTimerHandle WaveTickTimerHandle;
    FTimerHandle SpawnTimerHandle;

    void EnsureDefaultWaveConfig();
    void StartProgression();
    void StartLevel(int32 InLevelIndex);
    void StartWave(int32 InWaveIndex);
    void CompleteWave();
    void CompleteLevel();
    void FinishProgression();
    void TickWaveTimer();
    void SpawnWaveItem();
    const FWaveConfig* GetCurrentWaveConfig() const;
    ADeliveryGameState* GetDeliveryGameState() const;
    void PushProgressToGameState(bool bWaveActive);

public:
    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void StartGameFlow();

    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void RestartCurrentLevel();

    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void ReturnToMainMenu();

    UFUNCTION(BlueprintCallable, Category = "Game Flow")
    void QuitGame();

    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnWaveStarted(int32 LevelIndex, int32 WaveIndex, float TimeLimitSeconds, int32 SpawnCount);

    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnWaveEnded(int32 LevelIndex, int32 WaveIndex);

    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnLevelStarted(int32 LevelIndex);

    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnLevelEnded(int32 LevelIndex);

    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnGameFinished();

    // Existing SpawnVolume logic can be reused by overriding this event in Blueprint.
    UFUNCTION(BlueprintImplementableEvent, Category = "Progression")
    void OnRequestWaveSpawn(int32 LevelIndex, int32 WaveIndex, int32 SpawnedCount);
};

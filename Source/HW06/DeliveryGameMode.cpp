#include "DeliveryGameMode.h"
#include "DeliveryGameState.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

ADeliveryGameMode::ADeliveryGameMode()
{
    PlayerStateClass = ADeliveryPlayerState::StaticClass();
    DefaultPawnClass = ADronePawn::StaticClass();
    GameStateClass = ADeliveryGameState::StaticClass();
}

void ADeliveryGameMode::BeginPlay()
{
    Super::BeginPlay();

    EnsureDefaultWaveConfig();

    if (bAutoStartOnBeginPlay)
    {
        StartProgression();
    }
}

void ADeliveryGameMode::EnsureDefaultWaveConfig()
{
    if (LevelWaveConfigs.Num() > 0)
    {
        return;
    }

    LevelWaveConfigs.SetNum(TotalLevels);
    for (int32 LevelIdx = 0; LevelIdx < TotalLevels; ++LevelIdx)
    {
        FLevelWaveSet& LevelConfig = LevelWaveConfigs[LevelIdx];
        FWaveConfig Wave1;
        Wave1.TimeLimitSeconds = 60.f - (LevelIdx * 5.f);
        Wave1.SpawnCount = 3 + LevelIdx;
        Wave1.SpawnIntervalSeconds = 2.0f;
        LevelConfig.Waves.Add(Wave1);

        FWaveConfig Wave2;
        Wave2.TimeLimitSeconds = 50.f - (LevelIdx * 5.f);
        Wave2.SpawnCount = 4 + LevelIdx;
        Wave2.SpawnIntervalSeconds = 1.6f;
        LevelConfig.Waves.Add(Wave2);

        FWaveConfig Wave3;
        Wave3.TimeLimitSeconds = 40.f - (LevelIdx * 5.f);
        Wave3.SpawnCount = 5 + LevelIdx;
        Wave3.SpawnIntervalSeconds = 1.3f;
        LevelConfig.Waves.Add(Wave3);
    }
}

void ADeliveryGameMode::StartProgression()
{
    CurrentLevelIndex = 1;
    StartLevel(CurrentLevelIndex);
}

void ADeliveryGameMode::StartLevel(int32 InLevelIndex)
{
    CurrentLevelIndex = InLevelIndex;
    CurrentWaveIndex = 1;
    SpawnedCountInWave = 0;

    OnLevelStarted(CurrentLevelIndex);
    PushProgressToGameState(false);
    StartWave(CurrentWaveIndex);
}

void ADeliveryGameMode::StartWave(int32 InWaveIndex)
{
    CurrentWaveIndex = InWaveIndex;
    SpawnedCountInWave = 0;

    const FWaveConfig* WaveConfig = GetCurrentWaveConfig();
    if (!WaveConfig)
    {
        CompleteLevel();
        return;
    }

    RemainingWaveTime = WaveConfig->TimeLimitSeconds;
    GetWorldTimerManager().ClearTimer(WaveTickTimerHandle);
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    GetWorldTimerManager().SetTimer(WaveTickTimerHandle, this, &ADeliveryGameMode::TickWaveTimer, 1.0f, true);
    GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &ADeliveryGameMode::SpawnWaveItem, WaveConfig->SpawnIntervalSeconds, true, 0.2f);

    const FString StartMessage = FString::Printf(TEXT("Wave %d 시작!"), CurrentWaveIndex);
    UE_LOG(LogTemp, Log, TEXT("%s (Level %d)"), *StartMessage, CurrentLevelIndex);
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.5f, FColor::Yellow, StartMessage);
    }

    OnWaveStarted(CurrentLevelIndex, CurrentWaveIndex, WaveConfig->TimeLimitSeconds, WaveConfig->SpawnCount);
    PushProgressToGameState(true);
}

void ADeliveryGameMode::CompleteWave()
{
    GetWorldTimerManager().ClearTimer(WaveTickTimerHandle);
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);

    OnWaveEnded(CurrentLevelIndex, CurrentWaveIndex);
    PushProgressToGameState(false);

    const int32 NextWaveIndex = CurrentWaveIndex + 1;
    const FLevelWaveSet* CurrentLevelWaves = LevelWaveConfigs.IsValidIndex(CurrentLevelIndex - 1) ? &LevelWaveConfigs[CurrentLevelIndex - 1] : nullptr;
    if (!CurrentLevelWaves || NextWaveIndex > CurrentLevelWaves->Waves.Num())
    {
        CompleteLevel();
        return;
    }

    StartWave(NextWaveIndex);
}

void ADeliveryGameMode::CompleteLevel()
{
    OnLevelEnded(CurrentLevelIndex);
    PushProgressToGameState(false);

    const int32 NextLevelIndex = CurrentLevelIndex + 1;
    if (NextLevelIndex > TotalLevels)
    {
        FinishProgression();
        return;
    }

    StartLevel(NextLevelIndex);
}

void ADeliveryGameMode::FinishProgression()
{
    GetWorldTimerManager().ClearTimer(WaveTickTimerHandle);
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
    PushProgressToGameState(false);
    OnGameFinished();
}

void ADeliveryGameMode::TickWaveTimer()
{
    RemainingWaveTime = FMath::Max(0.f, RemainingWaveTime - 1.f);
    PushProgressToGameState(true);

    if (RemainingWaveTime <= 0.f)
    {
        CompleteWave();
    }
}

void ADeliveryGameMode::SpawnWaveItem()
{
    const FWaveConfig* WaveConfig = GetCurrentWaveConfig();
    if (!WaveConfig)
    {
        return;
    }

    if (SpawnedCountInWave >= WaveConfig->SpawnCount)
    {
        GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
        return;
    }

    ++SpawnedCountInWave;
    OnRequestWaveSpawn(CurrentLevelIndex, CurrentWaveIndex, SpawnedCountInWave);

    if (WaveItemClass)
    {
        TArray<AActor*> SpawnPoints;
        UGameplayStatics::GetAllActorsWithTag(this, SpawnPointTag, SpawnPoints);
        if (SpawnPoints.Num() > 0)
        {
            const int32 RandomIndex = FMath::RandRange(0, SpawnPoints.Num() - 1);
            AActor* SpawnPoint = SpawnPoints[RandomIndex];
            if (SpawnPoint)
            {
                GetWorld()->SpawnActor<AActor>(WaveItemClass, SpawnPoint->GetActorTransform());
            }
        }
    }

    PushProgressToGameState(true);
}

const FWaveConfig* ADeliveryGameMode::GetCurrentWaveConfig() const
{
    if (!LevelWaveConfigs.IsValidIndex(CurrentLevelIndex - 1))
    {
        return nullptr;
    }

    const FLevelWaveSet& WaveSet = LevelWaveConfigs[CurrentLevelIndex - 1];
    if (!WaveSet.Waves.IsValidIndex(CurrentWaveIndex - 1))
    {
        return nullptr;
    }

    return &WaveSet.Waves[CurrentWaveIndex - 1];
}

ADeliveryGameState* ADeliveryGameMode::GetDeliveryGameState() const
{
    return GetGameState<ADeliveryGameState>();
}

void ADeliveryGameMode::PushProgressToGameState(bool bWaveActive)
{
    if (ADeliveryGameState* GS = GetDeliveryGameState())
    {
        int32 TotalWaveCount = 0;
        if (LevelWaveConfigs.IsValidIndex(CurrentLevelIndex - 1))
        {
            TotalWaveCount = LevelWaveConfigs[CurrentLevelIndex - 1].Waves.Num();
        }

        GS->UpdateWaveProgress(CurrentLevelIndex, CurrentWaveIndex, TotalWaveCount, RemainingWaveTime, SpawnedCountInWave, bWaveActive);
    }
}

void ADeliveryGameMode::StartGameFlow()
{
    if (GameplayLevelName != NAME_None)
    {
        UGameplayStatics::OpenLevel(this, GameplayLevelName);
    }
}

void ADeliveryGameMode::RestartCurrentLevel()
{
    UWorld* World = GetWorld();
    if (!World)
    {
        return;
    }

    UGameplayStatics::OpenLevel(this, FName(*World->GetName()));
}

void ADeliveryGameMode::ReturnToMainMenu()
{
    if (MainMenuLevelName != NAME_None)
    {
        UGameplayStatics::OpenLevel(this, MainMenuLevelName);
    }
}

void ADeliveryGameMode::QuitGame()
{
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
    {
        UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, true);
    }
}
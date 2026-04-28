#pragma once

#include "CoreMinimal.h"
#include "DeliveryTypes.h"
#include "GameFramework/Actor.h"
#include "QuestComputer.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USceneComponent;
class UQuestUI;
class UQuestStatusUI;
class UPrimitiveComponent;
class ADronePawn;
class APlayerController;

USTRUCT(BlueprintType)
struct FQuestDestination
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
    FName ZoneID;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
    int32 RewardGold = 500;
};

UCLASS()
class HW06_API AQuestComputer : public AActor
{
    GENERATED_BODY()

public:
    AQuestComputer();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
    TArray<FQuestDestination> PossibleDestinations;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
    FName CurrentQuestDestination;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
    bool bIsQuestActive = false;

    void OpenQuestUI(APlayerController* PC);
    void GenerateRandomQuest();
    bool AcceptQuest();
    void CompleteQuest();
    int32 ResolveQuestSuccess(AActor* DeliveredParcel);
    bool HasGeneratedQuest() const { return CurrentQuestDestination != NAME_None; }
    FText GetCurrentQuestDisplayName() const { return CurrentQuestDisplayName; }
    int32 GetCurrentQuestReward() const { return CurrentQuestReward; }
    float GetAcceptedTimeSeconds() const { return QuestAcceptedTimeSeconds; }
    FDeliveryRewardBreakdown CalculateRewardBreakdown() const;

    UFUNCTION(BlueprintImplementableEvent, Category = "Quest")
    void OnQuestFinished();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UBoxComponent* InteractVolume;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* ParcelSpawnPoint;

    UPROPERTY(EditAnywhere, Category = "Quest")
    TSubclassOf<AActor> ParcelClass;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UQuestUI> QuestWidgetClass;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UQuestStatusUI> StatusWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UQuestUI* QuestWidgetInstance = nullptr;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UQuestStatusUI* StatusWidgetInstance = nullptr;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
    FText CurrentQuestDisplayName;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
    int32 CurrentQuestReward = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
    float QuestAcceptedTimeSeconds = 0.f;

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};

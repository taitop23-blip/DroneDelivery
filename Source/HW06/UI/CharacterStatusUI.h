#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterStatusUI.generated.h"

class UTextBlock;
class UProgressBar;

UCLASS()
class HW06_API UCharacterStatusUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WalletAmountText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* BatteryText;

    UPROPERTY(meta = (BindWidgetOptional))
    UProgressBar* BatteryProgressBar;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* CargoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* SpeedStateText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* RewardToastText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* ScoreText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* TimeText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* HPText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* LevelWaveText;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

    FTimerHandle RewardToastTimerHandle;

    void RefreshStatus();

public:
    UFUNCTION(BlueprintCallable, Category = "UI")
    void ShowRewardToast(int32 TotalReward, int32 TimeBonus);

    UFUNCTION(BlueprintCallable, Category = "UI")
    void HideRewardToast();
};

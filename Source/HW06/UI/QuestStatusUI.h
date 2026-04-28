#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "QuestStatusUI.generated.h"

class UTextBlock;
class UVerticalBox;

UCLASS()
class HW06_API UQuestStatusUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidgetOptional))
    UVerticalBox* QuestStatusBox;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* StatusTitleText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* StatusDestinationText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* StatusRewardText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* StatusHintText;

    virtual void NativeConstruct() override;

public:
    void ShowQuestStatus(const FText& DestinationName, int32 RewardGold);
    void HideQuestStatus();
};

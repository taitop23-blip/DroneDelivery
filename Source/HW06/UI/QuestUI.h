#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "QuestUI.generated.h"

class UButton;
class UTextBlock;
class UHorizontalBox;
class AQuestComputer;

UCLASS()
class HW06_API UQuestUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidget))
    UButton* Btn_Close;

    UPROPERTY(meta = (BindWidget))
    UButton* Btn_Generate;

    UPROPERTY(meta = (BindWidget))
    UButton* Btn_Accept;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* QuestDescText;

    UPROPERTY(meta = (BindWidget))
    UHorizontalBox* QuestInfoBox;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* AcceptBtnText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* QuestRewardText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* QuestTimeBonusText;

    virtual void NativeConstruct() override;

private:
    UPROPERTY()
    AQuestComputer* OwningComputer;

    UFUNCTION()
    void OnCloseClicked();

    UFUNCTION()
    void OnGenerateClicked();

    UFUNCTION()
    void OnAcceptClicked();

public:
    void SetOwningComputer(AQuestComputer* InComputer);
    void RefreshFromComputer();
    void ResetQuestUI();
};

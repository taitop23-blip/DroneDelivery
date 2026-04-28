#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameMenuUI.generated.h"

class UButton;
class UTextBlock;

UCLASS()
class HW06_API UGameMenuUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_StartGame;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_Restart;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_MainMenu;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_Quit;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* StatusMessageText;

    virtual void NativeConstruct() override;

    UFUNCTION()
    void OnStartClicked();

    UFUNCTION()
    void OnRestartClicked();

    UFUNCTION()
    void OnMainMenuClicked();

    UFUNCTION()
    void OnQuitClicked();
};

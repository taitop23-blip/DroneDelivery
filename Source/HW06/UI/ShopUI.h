#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeliveryTypes.h"
#include "ShopUI.generated.h"

class UButton;
class UTextBlock;
class AShopTerminal;

UCLASS()
class HW06_API UShopUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_Close;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuySpeed;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuyCargo;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuyBattery;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuyWorkerDrone;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuyWorkerSpeed;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_BuyWorkerCharge;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WalletText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* SpeedInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* CargoInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* BatteryInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WorkerDroneInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WorkerSpeedInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WorkerChargeInfoText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* ShopMessageText;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    AShopTerminal* OwningTerminal = nullptr;

    void HandleUpgradePurchase(EShopUpgradeType UpgradeType);

    UFUNCTION()
    void OnCloseClicked();

    UFUNCTION()
    void OnBuySpeedClicked();

    UFUNCTION()
    void OnBuyCargoClicked();

    UFUNCTION()
    void OnBuyBatteryClicked();

    UFUNCTION()
    void OnBuyWorkerDroneClicked();

    UFUNCTION()
    void OnBuyWorkerSpeedClicked();

    UFUNCTION()
    void OnBuyWorkerChargeClicked();

public:
    void SetOwningTerminal(AShopTerminal* InTerminal);
    void RefreshFromPlayerState();
};

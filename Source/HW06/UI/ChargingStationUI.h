#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ChargingStationUI.generated.h"

class UButton;
class UTextBlock;
class AChargingStation;

UCLASS()
class HW06_API UChargingStationUI : public UUserWidget
{
    GENERATED_BODY()

protected:
    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_Close;

    UPROPERTY(meta = (BindWidgetOptional))
    UButton* Btn_Charge;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* WalletText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* BatteryText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* ChargeCostText;

    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* ChargeStatusText;

    virtual void NativeConstruct() override;
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    AChargingStation* OwningStation = nullptr;

    UFUNCTION()
    void OnCloseClicked();

    UFUNCTION()
    void OnChargeClicked();

public:
    void SetOwningStation(AChargingStation* InStation);
    void RefreshFromStation();
};

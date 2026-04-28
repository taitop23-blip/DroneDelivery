#include "ChargingStationUI.h"
#include "ChargingStation.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "DroneStatComponent.h"
#include "GameFramework/PlayerController.h"

void UChargingStationUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (Btn_Close)
    {
        Btn_Close->OnClicked.AddDynamic(this, &UChargingStationUI::OnCloseClicked);
    }

    if (Btn_Charge)
    {
        Btn_Charge->OnClicked.AddDynamic(this, &UChargingStationUI::OnChargeClicked);
    }

    RefreshFromStation();
}

void UChargingStationUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    RefreshFromStation();
}

void UChargingStationUI::SetOwningStation(AChargingStation* InStation)
{
    OwningStation = InStation;
}

void UChargingStationUI::RefreshFromStation()
{
    APlayerController* PC = GetOwningPlayer();
    ADeliveryPlayerState* PS = PC ? PC->GetPlayerState<ADeliveryPlayerState>() : nullptr;
    ADronePawn* Drone = PC ? Cast<ADronePawn>(PC->GetPawn()) : nullptr;
    UDroneStatComponent* Stats = Drone ? Drone->GetDroneStatComponent() : nullptr;

    if (WalletText)
    {
        WalletText->SetText(FText::Format(FText::FromString(TEXT("소지금 : {0} G")), FText::AsNumber(PS ? PS->GetCurrentGold() : 0)));
    }

    if (BatteryText)
    {
        const int32 CurrentBattery = Stats ? FMath::RoundToInt(Stats->GetCurrentBattery()) : 0;
        const int32 MaxBattery = Stats ? FMath::RoundToInt(Stats->GetMaxBattery()) : 0;
        BatteryText->SetText(FText::Format(FText::FromString(TEXT("현재 배터리 : {0} / {1}")), FText::AsNumber(CurrentBattery), FText::AsNumber(MaxBattery)));
    }

    if (ChargeCostText)
    {
        ChargeCostText->SetText(FText::Format(FText::FromString(TEXT("완충 비용 : {0} G")), FText::AsNumber(OwningStation ? OwningStation->GetChargeCost() : 0)));
    }
}

void UChargingStationUI::OnCloseClicked()
{
    RemoveFromParent();

    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}

void UChargingStationUI::OnChargeClicked()
{
    if (!OwningStation)
    {
        return;
    }

    APlayerController* PC = GetOwningPlayer();
    ADeliveryPlayerState* PS = PC ? PC->GetPlayerState<ADeliveryPlayerState>() : nullptr;
    ADronePawn* Drone = PC ? Cast<ADronePawn>(PC->GetPawn()) : nullptr;
    UDroneStatComponent* Stats = Drone ? Drone->GetDroneStatComponent() : nullptr;

    if (!PS || !Stats)
    {
        return;
    }

    if (Stats->GetCurrentBattery() >= Stats->GetMaxBattery())
    {
        if (ChargeStatusText)
        {
            ChargeStatusText->SetText(FText::FromString(TEXT("이미 배터리가 가득 찼습니다.")));
        }
        return;
    }

    if (!PS->SpendGold(OwningStation->GetChargeCost()))
    {
        if (ChargeStatusText)
        {
            ChargeStatusText->SetText(FText::FromString(TEXT("충전 실패: 소지금이 부족합니다.")));
        }
        return;
    }

    Stats->RechargeToFull();

    if (ChargeStatusText)
    {
        ChargeStatusText->SetText(FText::Format(FText::FromString(TEXT("충전 완료! (-{0} G)")), FText::AsNumber(OwningStation->GetChargeCost())));
    }

    RefreshFromStation();
}

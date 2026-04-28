#include "ShopUI.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "DroneStatComponent.h"
#include "GameFramework/PlayerController.h"
#include "ShopTerminal.h"

namespace
{
    static FString BuildUpgradeLine(const TCHAR* Label, int32 Level, int32 MaxLevel, int32 NextCost, const FString& EffectText)
    {
        if (Level >= MaxLevel)
        {
            return FString::Printf(TEXT("%s Lv.%d/%d  |  MAX\n%s"), Label, Level, MaxLevel, *EffectText);
        }

        return FString::Printf(TEXT("%s Lv.%d/%d  |  다음 비용 %d G\n%s"), Label, Level, MaxLevel, NextCost, *EffectText);
    }
}

void UShopUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (Btn_Close)
    {
        Btn_Close->OnClicked.AddDynamic(this, &UShopUI::OnCloseClicked);
    }
    if (Btn_BuySpeed)
    {
        Btn_BuySpeed->OnClicked.AddDynamic(this, &UShopUI::OnBuySpeedClicked);
    }
    if (Btn_BuyCargo)
    {
        Btn_BuyCargo->OnClicked.AddDynamic(this, &UShopUI::OnBuyCargoClicked);
    }
    if (Btn_BuyBattery)
    {
        Btn_BuyBattery->OnClicked.AddDynamic(this, &UShopUI::OnBuyBatteryClicked);
    }
    if (Btn_BuyWorkerDrone)
    {
        Btn_BuyWorkerDrone->OnClicked.AddDynamic(this, &UShopUI::OnBuyWorkerDroneClicked);
    }
    if (Btn_BuyWorkerSpeed)
    {
        Btn_BuyWorkerSpeed->OnClicked.AddDynamic(this, &UShopUI::OnBuyWorkerSpeedClicked);
    }
    if (Btn_BuyWorkerCharge)
    {
        Btn_BuyWorkerCharge->OnClicked.AddDynamic(this, &UShopUI::OnBuyWorkerChargeClicked);
    }

    RefreshFromPlayerState();
}

void UShopUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    RefreshFromPlayerState();
}

void UShopUI::SetOwningTerminal(AShopTerminal* InTerminal)
{
    OwningTerminal = InTerminal;
}

void UShopUI::RefreshFromPlayerState()
{
    APlayerController* PC = GetOwningPlayer();
    ADeliveryPlayerState* PS = PC ? PC->GetPlayerState<ADeliveryPlayerState>() : nullptr;

    if (WalletText)
    {
        WalletText->SetText(FText::Format(FText::FromString(TEXT("소지금 : {0} G")), FText::AsNumber(PS ? PS->GetCurrentGold() : 0)));
    }

    if (!PS)
    {
        return;
    }

    const int32 WorkerCount = OwningTerminal ? OwningTerminal->GetActiveWorkerDroneCount() : PS->GetOwnedWorkerDroneCount();
    const bool bHasWorkerDrone = WorkerCount > 0;

    if (SpeedInfoText)
    {
        SpeedInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("속도 업그레이드"),
            PS->GetUpgradeLevel(EShopUpgradeType::Speed),
            PS->GetMaxUpgradeLevel(EShopUpgradeType::Speed),
            PS->GetUpgradeCost(EShopUpgradeType::Speed),
            TEXT("Lv1 15% / Lv2 30% / Lv3 50% 속도 증가"))));
    }

    if (CargoInfoText)
    {
        CargoInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("적재량 업그레이드"),
            PS->GetUpgradeLevel(EShopUpgradeType::Cargo),
            PS->GetMaxUpgradeLevel(EShopUpgradeType::Cargo),
            PS->GetUpgradeCost(EShopUpgradeType::Cargo),
            TEXT("Lv1 최대 2개 / Lv2 최대 3개 적재"))));
    }

    if (BatteryInfoText)
    {
        BatteryInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("배터리 업그레이드"),
            PS->GetUpgradeLevel(EShopUpgradeType::Battery),
            PS->GetMaxUpgradeLevel(EShopUpgradeType::Battery),
            PS->GetUpgradeCost(EShopUpgradeType::Battery),
            TEXT("Lv1 145 / Lv2 205 / Lv3 280 최대 배터리"))));
    }

    if (WorkerDroneInfoText)
    {
        WorkerDroneInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("AI 드론 구매"),
            WorkerCount,
            PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerDrone),
            PS->GetUpgradeCost(EShopUpgradeType::WorkerDrone),
            TEXT("기본 성능 60% / 최대 2대 / 자동 배송 시작"))));
    }

    if (WorkerSpeedInfoText)
    {
        WorkerSpeedInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("AI 드론 속도 업그레이드"),
            PS->GetUpgradeLevel(EShopUpgradeType::WorkerSpeed),
            PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerSpeed),
            PS->GetUpgradeCost(EShopUpgradeType::WorkerSpeed),
            TEXT("Lv1 72% / Lv2 84% / Lv3 96% 성능까지 향상"))));
    }

    if (WorkerChargeInfoText)
    {
        WorkerChargeInfoText->SetText(FText::FromString(BuildUpgradeLine(
            TEXT("AI 드론 충전 속도 업그레이드"),
            PS->GetUpgradeLevel(EShopUpgradeType::WorkerCharge),
            PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerCharge),
            PS->GetUpgradeCost(EShopUpgradeType::WorkerCharge),
            TEXT("차징 스테이션 자동 복귀 / 무료 / 단계별 충전 속도 증가"))));
    }

    if (Btn_BuySpeed)
    {
        Btn_BuySpeed->SetIsEnabled(PS->GetUpgradeLevel(EShopUpgradeType::Speed) < PS->GetMaxUpgradeLevel(EShopUpgradeType::Speed));
    }
    if (Btn_BuyCargo)
    {
        Btn_BuyCargo->SetIsEnabled(PS->GetUpgradeLevel(EShopUpgradeType::Cargo) < PS->GetMaxUpgradeLevel(EShopUpgradeType::Cargo));
    }
    if (Btn_BuyBattery)
    {
        Btn_BuyBattery->SetIsEnabled(PS->GetUpgradeLevel(EShopUpgradeType::Battery) < PS->GetMaxUpgradeLevel(EShopUpgradeType::Battery));
    }
    if (Btn_BuyWorkerDrone)
    {
        Btn_BuyWorkerDrone->SetIsEnabled(WorkerCount < PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerDrone));
    }
    if (Btn_BuyWorkerSpeed)
    {
        Btn_BuyWorkerSpeed->SetIsEnabled(bHasWorkerDrone && PS->GetUpgradeLevel(EShopUpgradeType::WorkerSpeed) < PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerSpeed));
    }
    if (Btn_BuyWorkerCharge)
    {
        Btn_BuyWorkerCharge->SetIsEnabled(bHasWorkerDrone && PS->GetUpgradeLevel(EShopUpgradeType::WorkerCharge) < PS->GetMaxUpgradeLevel(EShopUpgradeType::WorkerCharge));
    }
}

void UShopUI::HandleUpgradePurchase(EShopUpgradeType UpgradeType)
{
    APlayerController* PC = GetOwningPlayer();
    ADeliveryPlayerState* PS = PC ? PC->GetPlayerState<ADeliveryPlayerState>() : nullptr;
    ADronePawn* Drone = PC ? Cast<ADronePawn>(PC->GetPawn()) : nullptr;
    UDroneStatComponent* Stats = Drone ? Drone->GetDroneStatComponent() : nullptr;

    if (!PS)
    {
        return;
    }

    const int32 Cost = PS->GetUpgradeCost(UpgradeType);
    if (PS->PurchaseUpgrade(UpgradeType))
    {
        if (Stats)
        {
            Stats->ApplyUpgradesFromPlayerState(PS);
        }

        if (OwningTerminal && (UpgradeType == EShopUpgradeType::WorkerSpeed || UpgradeType == EShopUpgradeType::WorkerCharge))
        {
            OwningTerminal->ApplyWorkerDroneUpgrades();
        }

        if (ShopMessageText)
        {
            ShopMessageText->SetText(FText::Format(FText::FromString(TEXT("구매 완료! (-{0} G)")), FText::AsNumber(Cost)));
        }
    }
    else if (ShopMessageText)
    {
        ShopMessageText->SetText(FText::FromString(TEXT("구매 실패: 소지금 부족 또는 최대 레벨입니다.")));
    }

    RefreshFromPlayerState();
}

void UShopUI::OnCloseClicked()
{
    RemoveFromParent();

    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}

void UShopUI::OnBuySpeedClicked()
{
    HandleUpgradePurchase(EShopUpgradeType::Speed);
}

void UShopUI::OnBuyCargoClicked()
{
    HandleUpgradePurchase(EShopUpgradeType::Cargo);
}

void UShopUI::OnBuyBatteryClicked()
{
    HandleUpgradePurchase(EShopUpgradeType::Battery);
}

void UShopUI::OnBuyWorkerDroneClicked()
{
    if (!OwningTerminal)
    {
        return;
    }

    FText ResultMessage;
    OwningTerminal->TryPurchaseWorkerDrone(GetOwningPlayer(), ResultMessage);
    if (ShopMessageText)
    {
        ShopMessageText->SetText(ResultMessage);
    }

    RefreshFromPlayerState();
}

void UShopUI::OnBuyWorkerSpeedClicked()
{
    HandleUpgradePurchase(EShopUpgradeType::WorkerSpeed);
}

void UShopUI::OnBuyWorkerChargeClicked()
{
    HandleUpgradePurchase(EShopUpgradeType::WorkerCharge);
}

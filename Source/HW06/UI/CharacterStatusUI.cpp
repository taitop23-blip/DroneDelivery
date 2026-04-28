#include "CharacterStatusUI.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "DeliveryPlayerState.h"
#include "DronePawn.h"
#include "DroneStatComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

void UCharacterStatusUI::NativeConstruct()
{
    Super::NativeConstruct();
    HideRewardToast();
    RefreshStatus();
}

void UCharacterStatusUI::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);
    RefreshStatus();
}

void UCharacterStatusUI::RefreshStatus()
{
    APlayerController* PC = GetOwningPlayer();
    ADeliveryPlayerState* PS = PC ? PC->GetPlayerState<ADeliveryPlayerState>() : nullptr;
    ADronePawn* Drone = PC ? Cast<ADronePawn>(PC->GetPawn()) : nullptr;
    UDroneStatComponent* Stats = Drone ? Drone->GetDroneStatComponent() : nullptr;

    if (WalletAmountText)
    {
        WalletAmountText->SetText(FText::Format(FText::FromString(TEXT("소지금 : {0} G")), FText::AsNumber(PS ? PS->GetCurrentGold() : 0)));
    }

    if (BatteryText)
    {
        const int32 CurrentBattery = Stats ? FMath::RoundToInt(Stats->GetCurrentBattery()) : 0;
        const int32 MaxBattery = Stats ? FMath::RoundToInt(Stats->GetMaxBattery()) : 0;
        BatteryText->SetText(FText::Format(FText::FromString(TEXT("배터리 : {0} / {1}")), FText::AsNumber(CurrentBattery), FText::AsNumber(MaxBattery)));
    }

    if (BatteryProgressBar)
    {
        BatteryProgressBar->SetPercent(Stats ? Stats->GetBatteryPercent() : 0.f);
    }

    if (CargoText)
    {
        const int32 CurrentCargo = Drone ? Drone->GetHeldParcelCount() : 0;
        const int32 MaxCargo = Stats ? Stats->GetMaxCarryCount() : 1;
        CargoText->SetText(FText::Format(FText::FromString(TEXT("적재량 : {0} / {1}")), FText::AsNumber(CurrentCargo), FText::AsNumber(MaxCargo)));
    }

    if (SpeedStateText)
    {
        if (Stats && Stats->IsBatteryDepleted())
        {
            SpeedStateText->SetText(FText::FromString(TEXT("출력 저하 : 배터리 방전으로 속도 50%")));
        }
        else
        {
            const int32 SpeedLevel = PS ? PS->GetUpgradeLevel(EShopUpgradeType::Speed) : 0;
            SpeedStateText->SetText(FText::Format(FText::FromString(TEXT("드론 상태 : 속도 업그레이드 Lv.{0}")), FText::AsNumber(SpeedLevel)));
        }
    }
}

void UCharacterStatusUI::ShowRewardToast(int32 TotalReward, int32 TimeBonus)
{
    if (!RewardToastText)
    {
        return;
    }

    const FText ToastText = TimeBonus > 0
        ? FText::Format(FText::FromString(TEXT("배달 완료! +{0} G  (시간 보너스 +{1})")), FText::AsNumber(TotalReward), FText::AsNumber(TimeBonus))
        : FText::Format(FText::FromString(TEXT("배달 완료! +{0} G")), FText::AsNumber(TotalReward));

    RewardToastText->SetText(ToastText);
    RewardToastText->SetVisibility(ESlateVisibility::HitTestInvisible);

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(RewardToastTimerHandle);
        GetWorld()->GetTimerManager().SetTimer(RewardToastTimerHandle, this, &UCharacterStatusUI::HideRewardToast, 1.8f, false);
    }
}

void UCharacterStatusUI::HideRewardToast()
{
    if (RewardToastText)
    {
        RewardToastText->SetText(FText::GetEmpty());
        RewardToastText->SetVisibility(ESlateVisibility::Collapsed);
    }
}

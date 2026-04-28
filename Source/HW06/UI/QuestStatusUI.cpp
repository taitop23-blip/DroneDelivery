#include "QuestStatusUI.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"

void UQuestStatusUI::NativeConstruct()
{
    Super::NativeConstruct();
    HideQuestStatus();
}

void UQuestStatusUI::ShowQuestStatus(const FText& DestinationName, int32 RewardGold)
{
    const FText SafeDestinationName = DestinationName.IsEmpty() ? FText::FromString(TEXT("배송지 정보 없음")) : DestinationName;
    const FText RewardLine = FText::Format(FText::FromString(TEXT("예상 보상 : {0} G")), FText::AsNumber(RewardGold));
    const FText HintLine = FText::FromString(TEXT("35초 이내 +35%, 60초 이내 +15%, 90초 이내 +5%"));

    if (StatusTitleText)
    {
        StatusTitleText->SetText(FText::FromString(TEXT("진행 중인 배송")));
    }

    if (StatusDestinationText)
    {
        StatusDestinationText->SetText(FText::Format(FText::FromString(TEXT("배송지 : {0}")), SafeDestinationName));
    }

    if (StatusRewardText)
    {
        StatusRewardText->SetText(RewardLine);
    }

    if (StatusHintText)
    {
        StatusHintText->SetText(HintLine);
    }

    if (!StatusRewardText && StatusDestinationText)
    {
        const FText FullText = FText::Format(
            FText::FromString(TEXT("[진행 중인 배송]\n배송지 : {0}\n예상 보상 : {1} G\n35초 이내 +35%, 60초 이내 +15%, 90초 이내 +5%")),
            SafeDestinationName,
            FText::AsNumber(RewardGold));
        StatusDestinationText->SetText(FullText);
    }

    SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    if (QuestStatusBox)
    {
        QuestStatusBox->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
    }
}

void UQuestStatusUI::HideQuestStatus()
{
    if (StatusTitleText)
    {
        StatusTitleText->SetText(FText::GetEmpty());
    }

    if (StatusDestinationText)
    {
        StatusDestinationText->SetText(FText::GetEmpty());
    }

    if (StatusRewardText)
    {
        StatusRewardText->SetText(FText::GetEmpty());
    }

    if (StatusHintText)
    {
        StatusHintText->SetText(FText::GetEmpty());
    }

    if (QuestStatusBox)
    {
        QuestStatusBox->SetVisibility(ESlateVisibility::Collapsed);
    }

    SetVisibility(ESlateVisibility::Collapsed);
}

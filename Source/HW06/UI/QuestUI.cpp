#include "QuestUI.h"
#include "Components/Button.h"
#include "Components/HorizontalBox.h"
#include "Components/TextBlock.h"
#include "QuestComputer.h"

void UQuestUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (Btn_Close)
    {
        Btn_Close->OnClicked.AddDynamic(this, &UQuestUI::OnCloseClicked);
    }

    if (Btn_Generate)
    {
        Btn_Generate->OnClicked.AddDynamic(this, &UQuestUI::OnGenerateClicked);
    }

    if (Btn_Accept)
    {
        Btn_Accept->OnClicked.AddDynamic(this, &UQuestUI::OnAcceptClicked);
    }

    if (QuestInfoBox)
    {
        QuestInfoBox->SetVisibility(ESlateVisibility::Collapsed);
    }

    RefreshFromComputer();
}

void UQuestUI::OnCloseClicked()
{
    RemoveFromParent();

    if (APlayerController* PC = GetOwningPlayer())
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());
    }
}

void UQuestUI::OnGenerateClicked()
{
    if (!OwningComputer || OwningComputer->bIsQuestActive)
    {
        return;
    }

    OwningComputer->GenerateRandomQuest();
    RefreshFromComputer();
}

void UQuestUI::OnAcceptClicked()
{
    if (!OwningComputer)
    {
        return;
    }

    if (OwningComputer->AcceptQuest())
    {
        RefreshFromComputer();
        OnCloseClicked();
    }
}

void UQuestUI::SetOwningComputer(AQuestComputer* InComputer)
{
    OwningComputer = InComputer;
    RefreshFromComputer();
}

void UQuestUI::RefreshFromComputer()
{
    if (!OwningComputer)
    {
        if (QuestInfoBox)
        {
            QuestInfoBox->SetVisibility(ESlateVisibility::Collapsed);
        }
        if (QuestDescText)
        {
            QuestDescText->SetText(FText::FromString(TEXT("퀘스트를 생성해 주세요.")));
        }
        if (QuestRewardText)
        {
            QuestRewardText->SetText(FText::GetEmpty());
        }
        if (QuestTimeBonusText)
        {
            QuestTimeBonusText->SetText(FText::GetEmpty());
        }
        if (AcceptBtnText)
        {
            AcceptBtnText->SetText(FText::FromString(TEXT("수락하기")));
        }
        if (Btn_Accept)
        {
            Btn_Accept->SetIsEnabled(false);
        }
        return;
    }

    const bool bHasQuest = OwningComputer->HasGeneratedQuest();
    const bool bActive = OwningComputer->bIsQuestActive;

    if (QuestInfoBox)
    {
        QuestInfoBox->SetVisibility(bHasQuest ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
    }

    if (QuestDescText)
    {
        QuestDescText->SetText(bHasQuest ? OwningComputer->GetCurrentQuestDisplayName() : FText::FromString(TEXT("퀘스트를 생성해 주세요.")));
    }

    if (QuestRewardText)
    {
        QuestRewardText->SetText(bHasQuest
            ? FText::Format(FText::FromString(TEXT("기본 보상 : {0} G")), FText::AsNumber(OwningComputer->GetCurrentQuestReward()))
            : FText::GetEmpty());
    }

    if (QuestTimeBonusText)
    {
        QuestTimeBonusText->SetText(bHasQuest
            ? FText::FromString(TEXT("35초 이내 +35%, 60초 이내 +15%, 90초 이내 +5%"))
            : FText::GetEmpty());
    }

    if (AcceptBtnText)
    {
        AcceptBtnText->SetText(bActive ? FText::FromString(TEXT("배달 중...")) : FText::FromString(TEXT("수락하기")));
    }

    if (Btn_Accept)
    {
        Btn_Accept->SetIsEnabled(!bActive && bHasQuest);
    }

    if (Btn_Generate)
    {
        Btn_Generate->SetIsEnabled(!bActive);
    }
}

void UQuestUI::ResetQuestUI()
{
    if (QuestDescText)
    {
        QuestDescText->SetText(FText::FromString(TEXT("퀘스트를 생성해 주세요.")));
    }

    if (QuestRewardText)
    {
        QuestRewardText->SetText(FText::GetEmpty());
    }

    if (QuestTimeBonusText)
    {
        QuestTimeBonusText->SetText(FText::GetEmpty());
    }

    if (AcceptBtnText)
    {
        AcceptBtnText->SetText(FText::FromString(TEXT("수락하기")));
    }

    if (Btn_Accept)
    {
        Btn_Accept->SetIsEnabled(false);
    }

    if (Btn_Generate)
    {
        Btn_Generate->SetIsEnabled(true);
    }

    if (QuestInfoBox)
    {
        QuestInfoBox->SetVisibility(ESlateVisibility::Collapsed);
    }
}

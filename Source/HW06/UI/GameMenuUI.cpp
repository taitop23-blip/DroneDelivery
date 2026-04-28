#include "GameMenuUI.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "DeliveryGameMode.h"
#include "Kismet/GameplayStatics.h"

void UGameMenuUI::NativeConstruct()
{
    Super::NativeConstruct();

    if (Btn_StartGame)
    {
        Btn_StartGame->OnClicked.AddDynamic(this, &UGameMenuUI::OnStartClicked);
    }
    if (Btn_Restart)
    {
        Btn_Restart->OnClicked.AddDynamic(this, &UGameMenuUI::OnRestartClicked);
    }
    if (Btn_MainMenu)
    {
        Btn_MainMenu->OnClicked.AddDynamic(this, &UGameMenuUI::OnMainMenuClicked);
    }
    if (Btn_Quit)
    {
        Btn_Quit->OnClicked.AddDynamic(this, &UGameMenuUI::OnQuitClicked);
    }
}

void UGameMenuUI::OnStartClicked()
{
    if (ADeliveryGameMode* GM = GetWorld() ? Cast<ADeliveryGameMode>(UGameplayStatics::GetGameMode(this)) : nullptr)
    {
        GM->StartGameFlow();
    }
}

void UGameMenuUI::OnRestartClicked()
{
    if (ADeliveryGameMode* GM = GetWorld() ? Cast<ADeliveryGameMode>(UGameplayStatics::GetGameMode(this)) : nullptr)
    {
        GM->RestartCurrentLevel();
    }
}

void UGameMenuUI::OnMainMenuClicked()
{
    if (ADeliveryGameMode* GM = GetWorld() ? Cast<ADeliveryGameMode>(UGameplayStatics::GetGameMode(this)) : nullptr)
    {
        GM->ReturnToMainMenu();
    }
}

void UGameMenuUI::OnQuitClicked()
{
    if (ADeliveryGameMode* GM = GetWorld() ? Cast<ADeliveryGameMode>(UGameplayStatics::GetGameMode(this)) : nullptr)
    {
        GM->QuitGame();
    }
}

#include "DeliveryTriggerBox.h"
#include "Kismet/GameplayStatics.h"
#include "QuestComputer.h"

ADeliveryTriggerBox::ADeliveryTriggerBox()
{
    OnActorBeginOverlap.AddDynamic(this, &ADeliveryTriggerBox::OnDeliveryOverlap);
}

void ADeliveryTriggerBox::OnDeliveryOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
    if (!OtherActor || !OtherActor->ActorHasTag(FName("Parcel")) || !OtherActor->ActorHasTag(ZoneID))
    {
        return;
    }

    TArray<AActor*> FoundComputers;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AQuestComputer::StaticClass(), FoundComputers);

    for (AActor* Actor : FoundComputers)
    {
        AQuestComputer* Computer = Cast<AQuestComputer>(Actor);
        if (!Computer)
        {
            continue;
        }

        if (Computer->bIsQuestActive && Computer->CurrentQuestDestination == ZoneID)
        {
            Computer->ResolveQuestSuccess(OtherActor);
            break;
        }
    }
}

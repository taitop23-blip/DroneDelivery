#pragma once

#include "CoreMinimal.h"
#include "Engine/TriggerBox.h"
#include "DeliveryTriggerBox.generated.h"

UCLASS()
class HW06_API ADeliveryTriggerBox : public ATriggerBox
{
    GENERATED_BODY()

public:
    ADeliveryTriggerBox();

    UFUNCTION(BlueprintCallable, Category = "Delivery")
    FName GetZoneID() const { return ZoneID; }

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Delivery")
    FName ZoneID;

    UFUNCTION()
    void OnDeliveryOverlap(AActor* OverlappedActor, AActor* OtherActor);
};

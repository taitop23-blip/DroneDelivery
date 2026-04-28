#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_GrabParcel.generated.h"

UCLASS()
class HW06_API UBTTask_GrabParcel : public UBTTaskNode
{
    GENERATED_BODY()

public:
    UBTTask_GrabParcel();
    virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "WorkerAIController.generated.h"

class UBehaviorTree;
class UBlackboardData;

UCLASS()
class HW06_API AWorkerAIController : public AAIController
{
    GENERATED_BODY()

public:
    virtual void OnPossess(APawn* InPawn) override;

protected:
    UPROPERTY(EditAnywhere, Category = "AI")
    TObjectPtr<UBehaviorTree> BehaviorTreeAsset = nullptr;

    UPROPERTY(EditAnywhere, Category = "AI")
    TObjectPtr<UBlackboardData> BlackboardAsset = nullptr;
};

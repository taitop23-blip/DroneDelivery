#include "Framework/BTTask_GrabParcel.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Framework/WorkerAIController.h"
#include "Pawn/WorkerDrone.h"

UBTTask_GrabParcel::UBTTask_GrabParcel()
{
    NodeName = TEXT("Grab Parcel");
}

EBTNodeResult::Type UBTTask_GrabParcel::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AWorkerAIController* AIController = Cast<AWorkerAIController>(OwnerComp.GetAIOwner());
    AWorkerDrone* WorkerDrone = AIController ? Cast<AWorkerDrone>(AIController->GetPawn()) : nullptr;

    if (!WorkerDrone)
    {
        return EBTNodeResult::Failed;
    }

    return WorkerDrone->TryGrabAssignedParcel()
        ? EBTNodeResult::Succeeded
        : EBTNodeResult::Failed;
}

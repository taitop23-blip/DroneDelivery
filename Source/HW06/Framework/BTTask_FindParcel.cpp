#include "Framework/BTTask_FindParcel.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "Framework/WorkerAIController.h"
#include "Pawn/WorkerDrone.h"

UBTTask_FindParcel::UBTTask_FindParcel()
{
    NodeName = TEXT("Find Parcel");
}

EBTNodeResult::Type UBTTask_FindParcel::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
    AWorkerAIController* AIController = Cast<AWorkerAIController>(OwnerComp.GetAIOwner());
    AWorkerDrone* WorkerDrone = AIController ? Cast<AWorkerDrone>(AIController->GetPawn()) : nullptr;
    UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();

    if (!WorkerDrone || !BlackboardComp)
    {
        return EBTNodeResult::Failed;
    }

    AActor* ParcelActor = WorkerDrone->FindBestAvailableParcel();
    if (!ParcelActor)
    {
        BlackboardComp->ClearValue(TargetParcelKey.SelectedKeyName);
        BlackboardComp->ClearValue(TargetLocationKey.SelectedKeyName);
        return EBTNodeResult::Failed;
    }

    BlackboardComp->SetValueAsObject(TargetParcelKey.SelectedKeyName, ParcelActor);
    BlackboardComp->SetValueAsVector(TargetLocationKey.SelectedKeyName, ParcelActor->GetActorLocation());
    return EBTNodeResult::Succeeded;
}

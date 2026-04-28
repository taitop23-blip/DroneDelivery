#include "Pawn/WorkerDrone.h"
#include "NavigationSystem.h"
#include "NavigationPath.h"
#include "DrawDebugHelpers.h"
#include "Camera/CameraComponent.h"        
#include "GameFramework/SpringArmComponent.h" 
#include "DroneStatComponent.h"
#include "Actor/ChargingStation.h"
#include "Framework/WorkerAIController.h"
#include "Framework/DeliveryPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "TriggerBox/DeliveryTriggerBox.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/FloatingPawnMovement.h" 

AWorkerDrone::AWorkerDrone()
{
    AIControllerClass = AWorkerAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    DropForwardVelocityBoost = 0.f;
    ParcelAttachGap = 10.f;
}

void AWorkerDrone::BeginPlay()
{
    CachedDefaultMoveForce = MoveForce;
    CachedDefaultLiftForce = LiftForce;
    CachedDefaultRotationSpeed = RotationSpeed;

    Super::BeginPlay();

    UActorComponent* FoundCamera = GetComponentByClass(UCameraComponent::StaticClass());
    if (FoundCamera) FoundCamera->Deactivate();

    UActorComponent* FoundSpringArm = GetComponentByClass(USpringArmComponent::StaticClass());
    if (FoundSpringArm) FoundSpringArm->Deactivate();

    ApplyShopUpgradeState();
}

void AWorkerDrone::Tick(float DeltaTime)
{
    UpgradeRefreshAccumulator += DeltaTime;
    if (UpgradeRefreshAccumulator >= 1.0f)
    {
        UpgradeRefreshAccumulator = 0.f;
        ApplyShopUpgradeState();
    }

    UpdateAutonomousLogic(DeltaTime);
    Super::Tick(DeltaTime);
}

FVector AWorkerDrone::GetNextPathPoint(const FVector& TargetLocation)
{
    UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    if (!NavSys) return TargetLocation;

    FVector QueryExtent(500.f, 500.f, 3000.f);
    FNavLocation ProjectedLocation, ProjectedTarget;

    NavSys->ProjectPointToNavigation(GetActorLocation(), ProjectedLocation, QueryExtent);
    NavSys->ProjectPointToNavigation(TargetLocation, ProjectedTarget, QueryExtent);

    UNavigationPath* NavPath = NavSys->FindPathToLocationSynchronously(GetWorld(), ProjectedLocation.Location, ProjectedTarget.Location);

    if (NavPath && NavPath->PathPoints.Num() > 1)
    {
        FVector CurrentGoal = NavPath->PathPoints[1];

        if (NavPath->PathPoints.Num() > 2)
        {
            float DistanceToNextPoint = FVector::Dist(GetActorLocation(), CurrentGoal);
            if (DistanceToNextPoint < 350.f)
            {
                CurrentGoal = NavPath->PathPoints[2];
            }
        }

        DrawDebugLine(GetWorld(), GetActorLocation(), CurrentGoal + FVector(0, 0, 100), FColor::Cyan, false, 0.1f, 0, 5.f);

        FVector NextWayPoint = CurrentGoal;
        NextWayPoint.Z = GetActorLocation().Z;
        return NextWayPoint;
    }

    return TargetLocation;
}

void AWorkerDrone::UpdateAutonomousLogic(float DeltaTime)
{
    if (!DroneStats) return;

    //  도킹 대기 로직 
    if (DockingWaitTimer > 0.f)
    {
        DockingWaitTimer -= DeltaTime;
        SetActorLocation(TargetDockLocation); // 위치 강제 고정
        HoverInPlace(); // 조작 입력 차단

        // 속도 물리적으로 강제 0 초기화
        if (UFloatingPawnMovement* MoveComp = Cast<UFloatingPawnMovement>(GetMovementComponent()))
        {
            MoveComp->StopMovementImmediately();
        }
        return;
    }

    //  충전소 복귀 상태
    if (ShouldGoCharge() || CurrentState == EWorkerDroneState::ReturningToCharge)
    {
        CurrentState = EWorkerDroneState::ReturningToCharge;

        if (!TargetChargingStation)
        {
            TArray<AActor*> FoundStations;
            UGameplayStatics::GetAllActorsOfClass(GetWorld(), AChargingStation::StaticClass(), FoundStations);

            float MinDistSq = FLT_MAX;
            for (AActor* Station : FoundStations)
            {
                float DistSq = FVector::DistSquared(GetActorLocation(), Station->GetActorLocation());
                if (DistSq < MinDistSq)
                {
                    MinDistSq = DistSq;
                    TargetChargingStation = Cast<AChargingStation>(Station);
                }
            }
        }

        if (TargetChargingStation)
        {
            FVector ChargePoint = TargetChargingStation->GetActorLocation() + FVector(0, 0, 180.f);
            TArray<USceneComponent*> Components;
            TargetChargingStation->GetComponents(Components);
            for (USceneComponent* Comp : Components)
            {
                if (Comp && Comp->GetName() == TEXT("DockPort"))
                {
                    ChargePoint = Comp->GetComponentLocation();
                    break;
                }
            }

            float Dist2D = (FVector2D(GetActorLocation()) - FVector2D(ChargePoint)).Size();

            // 💡 [탈출 로직] 박스 안에서 못 나오는 문제 해결 (일단 위로 상승)
            if (GetActorLocation().Z < ChargePoint.Z - 50.f && Dist2D > 150.f)
            {
                HoverInPlace();
                LiftInput = 1.0f;
            }
            else
            {
                if (Dist2D < 400.f) PilotTowards(ChargePoint, 30.f, 20.f);
                else PilotTowards(GetNextPathPoint(ChargePoint), 50.f, 20.f);
            }

            // 도착 판정
            if (Dist2D < 60.f && FMath::Abs(ChargePoint.Z - GetActorLocation().Z) < 50.f)
            {
                //  [관성 제거 및 2초 고정 시작]
                TargetDockLocation = ChargePoint;
                DockingWaitTimer = 2.0f; // 1초 동안 고정

                if (UFloatingPawnMovement* MoveComp = Cast<UFloatingPawnMovement>(GetMovementComponent()))
                {
                    MoveComp->StopMovementImmediately();
                }

                CurrentState = EWorkerDroneState::Charging;
            }
        }
        return;
    }

    //  충전 중
    if (CurrentState == EWorkerDroneState::Charging)
    {
        HoverInPlace();
        DroneStats->AddBattery(GetCurrentChargeRate() * DeltaTime);
        if (DroneStats->GetBatteryPercent() >= 0.99f)
        {
            CurrentState = EWorkerDroneState::Idle;
            TargetChargingStation = nullptr;
        }
        return;
    }

    //  배송 중 상태
    if (CurrentState == EWorkerDroneState::DeliveringParcel && CurrentDeliveryZone)
    {
        FVector DeliveryPoint = CurrentDeliveryZone->GetActorLocation() + FVector(0, 0, 150.f);
        float Dist2D = (FVector2D(GetActorLocation()) - FVector2D(DeliveryPoint)).Size();
        float CurrentSpeed = GetVelocity().Size();

        if (Dist2D < 800.f) PilotTowards(DeliveryPoint, 10.f, 10.f);
        else PilotTowards(GetNextPathPoint(DeliveryPoint), 85.f, 18.f);

        if (Dist2D < 100.f && FMath::Abs(GetActorLocation().Z - DeliveryPoint.Z) < 60.f && CurrentSpeed < 150.f)
        {
            if (HeldParcels.Num() > 0 && HeldParcels[0].ParcelActor)
            {
                HeldParcels[0].ParcelActor->Tags.Add(FName("Delivered"));
            }

            ReleaseParcel();
            CurrentTargetParcel = nullptr;
            CurrentDeliveryZone = nullptr;

            // 배달 완료 후 즉시 복귀 상태로 변경 (상승 로직 작동 시작)
            CurrentState = EWorkerDroneState::ReturningToCharge;
        }
        return;
    }

    //  택배 탐색 및 수거
    if (CurrentState == EWorkerDroneState::Idle || CurrentState == EWorkerDroneState::SeekingParcel)
    {
        if (!CurrentTargetParcel)
        {
            CurrentTargetParcel = FindBestAvailableParcel();
        }

        if (CurrentTargetParcel)
        {
            CurrentState = EWorkerDroneState::SeekingParcel;
            FVector ParcelPoint = CurrentTargetParcel->GetActorLocation() + FVector(0.f, 0.f, ParcelApproachHeight);

            if (IsCloseEnough2D(ParcelPoint, 800.f)) PilotTowards(ParcelPoint, 10.f, 10.f);
            else PilotTowards(GetNextPathPoint(ParcelPoint), 85.f, 18.f);

            if (IsCloseEnough2D(ParcelPoint, 85.f) && FMath::Abs(GetActorLocation().Z - ParcelPoint.Z) < 55.f)
            {
                if (TryGrabAssignedParcel())
                {
                    CurrentTargetParcel = nullptr;
                    if (HeldParcels.Num() > 0)
                    {
                        CurrentDeliveryZone = FindDeliveryZoneForParcel(HeldParcels[0].ParcelActor);
                    }
                    CurrentState = EWorkerDroneState::DeliveringParcel;
                }
            }
            return;
        }
    }

    CurrentState = EWorkerDroneState::Idle;
    HoverInPlace();
}

void AWorkerDrone::PilotTowards(const FVector& WorldTarget, float AcceptanceRadius, float HeightDeadZone)
{
    FVector CurrentLoc = GetActorLocation();
    FVector DirectionToTarget = WorldTarget - CurrentLoc;
    float Distance2D = FVector2D(DirectionToTarget.X, DirectionToTarget.Y).Size();

    MoveInput = FVector2D::ZeroVector;
    LiftInput = 0.f;

    if (Distance2D > AcceptanceRadius)
    {
        FVector2D Dir2D = FVector2D(DirectionToTarget.X, DirectionToTarget.Y).GetSafeNormal();
        FVector WorldDir = FVector(Dir2D.X, Dir2D.Y, 0.f);

        float BrakeFactor = FMath::Clamp(Distance2D / 400.f, 0.2f, 1.0f);
        FVector LocalDir = GetActorTransform().InverseTransformVectorNoScale(WorldDir);

        MoveInput = FVector2D(LocalDir.Y, LocalDir.X) * BrakeFactor;

        FRotator TargetRot = WorldDir.Rotation();
        SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRot, GetWorld()->GetDeltaSeconds(), 18.f));
    }

    if (FMath::Abs(DirectionToTarget.Z) > HeightDeadZone)
        LiftInput = FMath::Sign(DirectionToTarget.Z);
}

void AWorkerDrone::HoverInPlace()
{
    MoveInput = FVector2D::ZeroVector;
    LiftInput = 0.f;
}

bool AWorkerDrone::ShouldGoCharge() const
{
    return DroneStats && DroneStats->GetBatteryPercent() <= LowBatteryThreshold;
}

bool AWorkerDrone::IsCloseEnough2D(const FVector& WorldTarget, float Radius) const
{
    return FVector2D::DistSquared(FVector2D(GetActorLocation()), FVector2D(WorldTarget)) <= (Radius * Radius);
}

void AWorkerDrone::ApplyShopUpgradeState()
{
    if (DroneStats)
    {
        MoveForce = CachedDefaultMoveForce * GetCurrentPerformanceScale();
        LiftForce = CachedDefaultLiftForce * GetCurrentPerformanceScale();
    }
}

float AWorkerDrone::GetCurrentPerformanceScale() const { return BasePerformanceScale; }
float AWorkerDrone::GetCurrentChargeRate() const { return 30.f; }

AActor* AWorkerDrone::FindBestAvailableParcel() const
{
    TArray<AActor*> FoundParcels;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("Parcel"), FoundParcels);
    for (AActor* Parcel : FoundParcels)
    {
        if (Parcel && Parcel->GetAttachParentActor() == nullptr && !Parcel->ActorHasTag(FName("Delivered")))
            return Parcel;
    }
    return nullptr;
}

bool AWorkerDrone::TryGrabAssignedParcel()
{
    GrabParcel();
    return IsHoldingAnyParcel();
}

FName AWorkerDrone::ExtractParcelZoneTag(const AActor* ParcelActor) const
{
    if (!ParcelActor) return NAME_None;

    for (const FName& Tag : ParcelActor->Tags)
    {
        if (Tag != FName("Parcel") && Tag != FName("Delivered"))
        {
            return Tag;
        }
    }
    return NAME_None;
}

ADeliveryTriggerBox* AWorkerDrone::FindDeliveryZoneForParcel(const AActor* ParcelActor) const
{
    if (!ParcelActor) return nullptr;

    FName TargetStreet = ExtractParcelZoneTag(ParcelActor);

    TArray<AActor*> FoundZones;
    UGameplayStatics::GetAllActorsWithTag(GetWorld(), FName("DeliveryZone"), FoundZones);

    for (AActor* Zone : FoundZones)
    {
        if (TargetStreet != NAME_None && Zone->ActorHasTag(TargetStreet))
        {
            return Cast<ADeliveryTriggerBox>(Zone);
        }
    }

    return FoundZones.Num() > 0 ? Cast<ADeliveryTriggerBox>(FoundZones[0]) : nullptr;
}
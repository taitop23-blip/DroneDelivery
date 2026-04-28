#include "DronePawn.h"
#include "Camera/CameraComponent.h"
#include "CharacterStatusUI.h"
#include "ChargingStation.h"
#include "Components/CapsuleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DeliveryPlayerState.h"
#include "DroneStatComponent.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "QuestComputer.h"
#include "ShopTerminal.h"

ADronePawn::ADronePawn()
{
    PrimaryActorTick.bCanEverTick = true;

    CollisionComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionComp"));
    RootComponent = CollisionComp;
    CollisionComp->SetCapsuleRadius(20.f);
    CollisionComp->SetCapsuleHalfHeight(20.f);
    CollisionComp->SetSimulatePhysics(false);

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DroneMesh_New"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    CarryPoint = CreateDefaultSubobject<USceneComponent>(TEXT("CarryPoint"));
    CarryPoint->SetupAttachment(RootComponent);
    CarryPoint->SetRelativeLocation(FVector(0.f, 0.f, -9.f));

    DroneStats = CreateDefaultSubobject<UDroneStatComponent>(TEXT("DroneStats"));

    SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(RootComponent);
    SpringArmComp->TargetArmLength = 400.f;
    SpringArmComp->bUsePawnControlRotation = false;
    SpringArmComp->bDoCollisionTest = false;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp);
}

void ADronePawn::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->bShowMouseCursor = false;
        PC->SetInputMode(FInputModeGameOnly());

        if (CharacterStatusWidgetClass)
        {
            CharacterStatusWidgetInstance = CreateWidget<UCharacterStatusUI>(PC, CharacterStatusWidgetClass);
            if (CharacterStatusWidgetInstance)
            {
                CharacterStatusWidgetInstance->AddToViewport();
            }
        }
    }

    if (DroneStats)
    {
        if (const ADeliveryPlayerState* PS = GetPlayerState<ADeliveryPlayerState>())
        {
            DroneStats->ApplyUpgradesFromPlayerState(PS);
        }
    }
}

void ADronePawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const bool bBatteryDepleted = DroneStats && DroneStats->IsBatteryDepleted();
    if (bBatteryDepleted)
    {
        LiftInput = 0.f;
        CurrentVelocity.Z = FMath::Min(CurrentVelocity.Z, 0.f);

        const float FallSpeed = 200.f;
        CurrentVelocity.Z -= FallSpeed * DeltaTime;
    }

    const float SpeedMultiplier = DroneStats ? DroneStats->GetEffectiveSpeedMultiplier() : 1.f;

    CurrentVelocity.Z -= Gravity * DeltaTime;
    if (!bBatteryDepleted && !FMath::IsNearlyZero(LiftInput))
    {
        CurrentVelocity.Z += LiftInput * LiftForce * SpeedMultiplier * DeltaTime;
    }

    if (!MoveInput.IsZero())
    {
        float CurrentMoveForce = MoveForce * SpeedMultiplier;

        FHitResult GroundCheck;
        const FVector GStart = GetActorLocation();
        const FVector GEnd = GStart - FVector(0, 0, CollisionComp->GetScaledCapsuleHalfHeight() + 10.f);
        FCollisionQueryParams GParams;
        GParams.AddIgnoredActor(this);

        if (!GetWorld()->LineTraceSingleByChannel(GroundCheck, GStart, GEnd, ECC_Visibility, GParams))
        {
            CurrentMoveForce *= AirControlEfficiency;
        }

        FVector ForwardDir = GetActorForwardVector();
        FVector RightDir = GetActorRightVector();
        FVector MoveDirection = (ForwardDir * MoveInput.Y) + (RightDir * MoveInput.X);
        MoveDirection.Normalize();
        CurrentVelocity += MoveDirection * CurrentMoveForce * DeltaTime;
    }

    CurrentVelocity -= CurrentVelocity * Friction * DeltaTime;
    FVector DesiredDelta = CurrentVelocity * DeltaTime;

    FHitResult VHit;
    AddActorWorldOffset(FVector(0, 0, DesiredDelta.Z), true, &VHit);
    if (VHit.IsValidBlockingHit())
    {
        CurrentVelocity.Z = 0.f;
    }

    FHitResult HHit;
    const FVector HorizontalDelta = FVector(DesiredDelta.X, DesiredDelta.Y, 0.f);
    AddActorWorldOffset(HorizontalDelta, true, &HHit);

    if (HHit.IsValidBlockingHit())
    {
        const FVector SlideVelocity = FVector::VectorPlaneProject(HorizontalDelta, HHit.Normal);
        AddActorWorldOffset(SlideVelocity, true);
        CurrentVelocity = FVector::VectorPlaneProject(CurrentVelocity, HHit.Normal);
    }

    FHitResult GroundHit;
    const FVector RayStart = GetActorLocation() + FVector(0, 0, 30.0f);
    const FVector RayEnd = RayStart - FVector(0, 0, 300.0f);
    FCollisionQueryParams RayParams;
    RayParams.AddIgnoredActor(this);

    if (GetWorld()->LineTraceSingleByChannel(GroundHit, RayStart, RayEnd, ECC_Visibility, RayParams))
    {
        float RequiredClearance = CollisionComp->GetScaledCapsuleHalfHeight();
        RequiredClearance = FMath::Max(RequiredClearance, GetHeldParcelStackDepth() + ParcelGroundClearance);

        const float GroundZ = GroundHit.Location.Z + RequiredClearance + 0.5f;
        if (GetActorLocation().Z <= GroundZ && CurrentVelocity.Z <= 0.0f)
        {
            FVector NewLoc = GetActorLocation();
            NewLoc.Z = GroundZ;
            SetActorLocation(NewLoc);
            CurrentVelocity.Z = 0.0f;
        }
    }

    if (!LookInput.IsZero())
    {
        const float YawAmount = LookInput.X * RotationSpeed * DeltaTime;
        AddActorLocalRotation(FRotator(0.f, YawAmount, 0.f));

        const float PitchAmount = LookInput.Y * RotationSpeed * DeltaTime;
        const float NewPitch = FMath::Clamp(SpringArmComp->GetRelativeRotation().Pitch + PitchAmount, -60.f, 15.f);
        SpringArmComp->SetRelativeRotation(FRotator(NewPitch, 0.f, 0.f));
    }

    UpdateHeldParcels();
}


void ADronePawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(DefaultMappingContext, 0);
        }
    }

    if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADronePawn::Move);
        EIC->BindAction(MoveAction, ETriggerEvent::Completed, this, &ADronePawn::Move);
        EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADronePawn::Look);
        EIC->BindAction(LookAction, ETriggerEvent::Completed, this, &ADronePawn::Look);
        EIC->BindAction(LiftAction, ETriggerEvent::Triggered, this, &ADronePawn::Lift);
        EIC->BindAction(LiftAction, ETriggerEvent::Completed, this, &ADronePawn::Lift);
        EIC->BindAction(InteractionAction, ETriggerEvent::Started, this, &ADronePawn::Interact);
    }
}

void ADronePawn::Move(const FInputActionValue& Value)
{
    MoveInput = Value.Get<FVector2D>();
}

void ADronePawn::Look(const FInputActionValue& Value)
{
    LookInput = Value.Get<FVector2D>();
}

void ADronePawn::Lift(const FInputActionValue& Value)
{
    if (DroneStats && DroneStats->IsBatteryDepleted())
    {
        LiftInput = 0.f;
        return;
    }

    LiftInput = Value.Get<float>();
}

void ADronePawn::GrabParcel()
{
    if (!GetWorld() || !CarryPoint || !DroneStats)
    {
        return;
    }

    if (HeldParcels.Num() >= DroneStats->GetMaxCarryCount())
    {
        return;
    }

    FHitResult Hit;
    const FVector Start = CarryPoint->GetComponentLocation();
    const FVector End = Start - FVector(0.f, 0.f, GrabDistance);

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    for (const FHeldParcelInfo& Info : HeldParcels)
    {
        if (Info.ParcelActor)
        {
            Params.AddIgnoredActor(Info.ParcelActor);
        }
    }

    const FCollisionShape GrabShape = FCollisionShape::MakeSphere(35.f);
    if (!GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility, GrabShape, Params))
    {
        return;
    }

    AActor* BestActor = Hit.GetActor();
    if (!BestActor || !BestActor->ActorHasTag(FName("Parcel")))
    {
        return;
    }

    UPrimitiveComponent* BestComponent = Cast<UPrimitiveComponent>(BestActor->GetRootComponent());
    if (!BestComponent)
    {
        return;
    }

    FVector Origin, BoxExtent;
    BestActor->GetActorBounds(false, Origin, BoxExtent);

    FHeldParcelInfo NewInfo;
    NewInfo.ParcelActor = BestActor;
    NewInfo.ParcelComponent = BestComponent;
    NewInfo.HalfHeight = BoxExtent.Z;
    NewInfo.CachedCollisionEnabled = BestComponent->GetCollisionEnabled();
    NewInfo.bCachedSimulatePhysics = BestComponent->IsSimulatingPhysics();

    BestComponent->SetSimulatePhysics(false);
    BestComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    BestActor->AttachToComponent(CarryPoint, FAttachmentTransformRules::KeepWorldTransform);
    HeldParcels.Add(NewInfo);
    RepositionHeldParcels();
}

void ADronePawn::ReleaseParcel()
{
    if (HeldParcels.Num() <= 0)
    {
        return;
    }

    FHeldParcelInfo ReleasedInfo = HeldParcels.Last();
    HeldParcels.RemoveAt(HeldParcels.Num() - 1);

    if (ReleasedInfo.ParcelActor)
    {
        ReleasedInfo.ParcelActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
    }

    if (ReleasedInfo.ParcelComponent)
    {
        ReleasedInfo.ParcelComponent->SetCollisionEnabled(ReleasedInfo.CachedCollisionEnabled);
        ReleasedInfo.ParcelComponent->SetSimulatePhysics(ReleasedInfo.bCachedSimulatePhysics);

        if (ReleasedInfo.bCachedSimulatePhysics)
        {
            ReleasedInfo.ParcelComponent->SetPhysicsLinearVelocity(CurrentVelocity + (GetActorForwardVector() * DropForwardVelocityBoost));
            ReleasedInfo.ParcelComponent->WakeAllRigidBodies();
        }
    }

    RepositionHeldParcels();
}

void ADronePawn::UpdateHeldParcels()
{
    for (int32 Index = HeldParcels.Num() - 1; Index >= 0; --Index)
    {
        const FHeldParcelInfo& Info = HeldParcels[Index];
        if (!Info.ParcelActor || !Info.ParcelComponent || Info.ParcelActor->GetAttachParentActor() != this)
        {
            HeldParcels.RemoveAt(Index);
        }
    }

    RepositionHeldParcels();
}

void ADronePawn::RepositionHeldParcels()
{
    float CurrentDepth = 0.f;

    for (FHeldParcelInfo& Info : HeldParcels)
    {
        if (!Info.ParcelActor)
        {
            continue;
        }

        CurrentDepth += Info.HalfHeight;
        Info.ParcelActor->SetActorRelativeLocation(FVector(0.f, 0.f, -CurrentDepth));
        Info.ParcelActor->SetActorRelativeRotation(FRotator::ZeroRotator);
        CurrentDepth += Info.HalfHeight + ParcelAttachGap;
    }
}

float ADronePawn::GetHeldParcelStackDepth() const
{
    float Depth = 0.f;
    for (const FHeldParcelInfo& Info : HeldParcels)
    {
        Depth += (Info.HalfHeight * 2.f) + ParcelAttachGap;
    }

    return FMath::Max(0.f, Depth);
}

void ADronePawn::Interact()
{
    if (ActiveChargingStation)
    {
        ActiveChargingStation->OpenChargingUI(Cast<APlayerController>(GetController()));
        return;
    }

    if (ActiveShopTerminal)
    {
        ActiveShopTerminal->OpenShopUI(Cast<APlayerController>(GetController()));
        return;
    }

    if (ActiveComputer)
    {
        ActiveComputer->OpenQuestUI(Cast<APlayerController>(GetController()));
        return;
    }

    if (IsHoldingAnyParcel())
    {
        ReleaseParcel();
        return;
    }

    GrabParcel();
}

void ADronePawn::NotifyDeliveryReward(int32 TotalReward, int32 TimeBonus)
{
    if (CharacterStatusWidgetInstance)
    {
        CharacterStatusWidgetInstance->ShowRewardToast(TotalReward, TimeBonus);
    }
}

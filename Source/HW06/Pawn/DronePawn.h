#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Pawn.h"
#include "DronePawn.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class USceneComponent;
class UInputMappingContext;
class UInputAction;
class UPrimitiveComponent;
class AQuestComputer;
class AShopTerminal;
class AChargingStation;
class UDroneStatComponent;
class UCharacterStatusUI;
struct FInputActionValue;

USTRUCT()
struct FHeldParcelInfo
{
    GENERATED_BODY()

    UPROPERTY()
    AActor* ParcelActor = nullptr;

    UPROPERTY()
    UPrimitiveComponent* ParcelComponent = nullptr;

    UPROPERTY()
    float HalfHeight = 0.f;

    ECollisionEnabled::Type CachedCollisionEnabled = ECollisionEnabled::QueryAndPhysics;
    bool bCachedSimulatePhysics = false;
};

UCLASS()
class HW06_API ADronePawn : public APawn
{
    GENERATED_BODY()

public:
    ADronePawn();

    UPROPERTY(VisibleAnywhere, Category = "Interaction")
    AQuestComputer* ActiveComputer = nullptr;

    UPROPERTY(VisibleAnywhere, Category = "Interaction")
    AShopTerminal* ActiveShopTerminal = nullptr;

    UPROPERTY(VisibleAnywhere, Category = "Interaction")
    AChargingStation* ActiveChargingStation = nullptr;

protected:
    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCapsuleComponent* CollisionComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UStaticMeshComponent* MeshComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    USpringArmComponent* SpringArmComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    UCameraComponent* CameraComp;

    UPROPERTY(VisibleAnywhere, Category = "Components")
    USceneComponent* CarryPoint;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    UDroneStatComponent* DroneStats;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float MoveForce = 1500.f;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float LiftForce = 3000.f;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float Gravity = 980.f;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float Friction = 2.0f;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float RotationSpeed = 100.f;

    UPROPERTY(EditAnywhere, Category = "Flight")
    float AirControlEfficiency = 0.4f;

    UPROPERTY(EditAnywhere, Category = "Delivery")
    float GrabDistance = 150.f;

    UPROPERTY(EditAnywhere, Category = "Delivery")
    float DropForwardVelocityBoost = 50.f;

    UPROPERTY(EditAnywhere, Category = "Delivery")
    float ParcelAttachGap = 8.f;

    UPROPERTY(EditAnywhere, Category = "Delivery")
    float ParcelGroundClearance = 5.f;

    UPROPERTY(VisibleAnywhere, Category = "Delivery")
    TArray<FHeldParcelInfo> HeldParcels;

    UPROPERTY(EditAnywhere, Category = "Input")
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* LookAction;

    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* LiftAction;

    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* InteractionAction;

    UPROPERTY(EditAnywhere, Category = "UI")
    TSubclassOf<UCharacterStatusUI> CharacterStatusWidgetClass;

    UPROPERTY(BlueprintReadOnly, Category = "UI")
    UCharacterStatusUI* CharacterStatusWidgetInstance = nullptr;

    FVector CurrentVelocity = FVector::ZeroVector;
    FVector2D MoveInput = FVector2D::ZeroVector;
    FVector2D LookInput = FVector2D::ZeroVector;
    float LiftInput = 0.f;

    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Lift(const FInputActionValue& Value);
    void Interact();

    void GrabParcel();
    void ReleaseParcel();
    void UpdateHeldParcels();
    void RepositionHeldParcels();
    float GetHeldParcelStackDepth() const;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UFUNCTION(BlueprintCallable, Category = "Drone")
    bool IsHoldingAnyParcel() const { return HeldParcels.Num() > 0; }

    UFUNCTION(BlueprintCallable, Category = "Drone")
    int32 GetHeldParcelCount() const { return HeldParcels.Num(); }

    UFUNCTION(BlueprintCallable, Category = "Drone")
    UDroneStatComponent* GetDroneStatComponent() const { return DroneStats; }

    UFUNCTION(BlueprintCallable, Category = "UI")
    void NotifyDeliveryReward(int32 TotalReward, int32 TimeBonus);
};

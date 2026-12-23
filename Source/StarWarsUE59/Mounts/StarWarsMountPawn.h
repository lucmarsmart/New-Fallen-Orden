// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "InputActionValue.h"
#include "StarWarsMountPawn.generated.h"

class UBoxComponent;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
class USkeletalMeshComponent;
class USpringArmComponent;

UENUM(BlueprintType)
enum class EMountKind : uint8
{
	BiologicalCreature	UMETA(DisplayName = "Biological Creature"),
	RepulsorSpeeder		UMETA(DisplayName = "Repulsor Speeder")
};

/** Per-frame terrain IK sample data exposed to Animation Blueprints / Control Rig. */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FMountTerrainIKData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	FVector FrontLeftFootLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	FVector FrontRightFootLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	FVector RearLeftFootLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	FVector RearRightFootLocation = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	FVector AverageGroundNormal = FVector::UpVector;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	float GroundClearanceCm = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Mount|IK")
	bool bIsGrounded = true;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnMountSpeedChanged, float, ForwardSpeedCmPerSec, float, NormalizedSpeed, bool, bIsBoosting);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMountBoostEnergyChanged, float, CurrentBoostEnergy, float, MaxBoostEnergy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMountCollisionImpact, const FHitResult&, HitResult, float, ImpactSpeed);

/**
 * AAA Star Wars Mount Pawn supporting both Biological Creatures (gallop, obstacle jump,
 * lateral dodge, 4-point terrain IK) and Repulsor Speeders (4-thruster physics raycast hover,
 * turbo boost, lateral drift, anti-penetration collision sliding).
 */
UCLASS()
class STARWARSUE59_API AStarWarsMountPawn : public APawn
{
	GENERATED_BODY()

public:
	AStarWarsMountPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// ---- Rider Lifecycle ----

	UFUNCTION(BlueprintCallable, Category = "Mount|Rider")
	void OnRiderMounted(ACharacter* NewRider);

	UFUNCTION(BlueprintCallable, Category = "Mount|Rider")
	void OnRiderDismounted();

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	ACharacter* GetCurrentRider() const { return CurrentRider.Get(); }

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	bool IsOccupied() const { return CurrentRider.IsValid(); }

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	FTransform GetRiderSeatWorldTransform() const;

	// ---- Direct Controls (also bound to Enhanced Input) ----

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void SetMoveInput(FVector2D InMoveInput);

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void RequestJumpOrBoostStart();

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void RequestBoostStop();

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void RequestLateralDodgeOrDriftStart(float DirectionSign);

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void RequestDriftStop();

	UFUNCTION(BlueprintCallable, Category = "Mount|Controls")
	void RequestDismountFromRider();

	// ---- Queries ----

	UFUNCTION(BlueprintPure, Category = "Mount|State")
	EMountKind GetMountKind() const { return MountKind; }

	UFUNCTION(BlueprintPure, Category = "Mount|State")
	float GetCurrentForwardSpeed() const { return CurrentForwardSpeed; }

	UFUNCTION(BlueprintPure, Category = "Mount|State")
	const FMountTerrainIKData& GetTerrainIKData() const { return TerrainIKData; }

	UFUNCTION(BlueprintPure, Category = "Mount|Components")
	USkeletalMeshComponent* GetMountMesh() const { return MountMesh; }

	UFUNCTION(BlueprintPure, Category = "Mount|Components")
	USpringArmComponent* GetMountSpringArm() const { return CameraBoom; }

public:
	// ---- Components ----

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mount|Components")
	TObjectPtr<UBoxComponent> CollisionHull;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mount|Components")
	TObjectPtr<USkeletalMeshComponent> MountMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mount|Components")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mount|Components")
	TObjectPtr<UCameraComponent> FollowCamera;

	// ---- Mount Configuration ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Config")
	EMountKind MountKind = EMountKind::BiologicalCreature;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Config")
	FName RiderSeatSocketName = TEXT("Rider_Seat");

	// ---- Enhanced Input Assets ----

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputMappingContext> MountInputMappingContext = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputAction> MoveAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputAction> LookAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputAction> JumpOrBoostAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputAction> DodgeOrDriftAction = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Mount|Input")
	TObjectPtr<UInputAction> DismountAction = nullptr;

	// ---- Biological Creature Parameters ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureTrotSpeed = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureGallopSpeed = 1280.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureAcceleration = 1800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureTurnRateDegPerSec = 115.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureJumpVelocityZ = 760.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureGravityZ = -1960.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureLateralDodgeSpeed = 1050.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Biological")
	float CreatureLateralDodgeCooldown = 1.1f;

	// ---- Repulsor Speeder Parameters ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SpeederCruiseSpeed = 1650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SpeederBoostSpeed = 2750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SpeederAcceleration = 2400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SpeederTurnRateDegPerSec = 95.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SpeederDriftTurnMultiplier = 1.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float HoverTargetHeightCm = 115.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float HoverMaxRayLengthCm = 280.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SuspensionStiffness = 28.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float SuspensionDamping = 6.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float MaxBoostEnergy = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float BoostDrainPerSecond = 28.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Speeder")
	float BoostRegenPerSecond = 18.0f;

	// ---- Dynamic SpringArm Camera Parameters ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Camera")
	float BaseCameraArmLength = 420.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Camera")
	float MaxSpeedCameraArmLength = 580.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Camera")
	float BaseCameraFOV = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Camera")
	float BoostCameraFOV = 108.0f;

	// ---- Delegates ----

	UPROPERTY(BlueprintAssignable, Category = "Mount|Events")
	FOnMountSpeedChanged OnMountSpeedChanged;

	UPROPERTY(BlueprintAssignable, Category = "Mount|Events")
	FOnMountBoostEnergyChanged OnMountBoostEnergyChanged;

	UPROPERTY(BlueprintAssignable, Category = "Mount|Events")
	FOnMountCollisionImpact OnMountCollisionImpact;

protected:
	void TickBiologicalCreature(float DeltaTime);
	void TickRepulsorSpeeder(float DeltaTime);
	void UpdateTerrainIKSamples();
	void MoveWithAntiPenetrationSweep(const FVector& DeltaMove);
	void UpdateDynamicCamera(float DeltaTime);

	// Input callbacks
	void HandleMoveInput(const FInputActionValue& Value);
	void HandleLookInput(const FInputActionValue& Value);
	void HandleJumpOrBoostStarted(const FInputActionValue& Value);
	void HandleJumpOrBoostCompleted(const FInputActionValue& Value);
	void HandleDodgeOrDriftStarted(const FInputActionValue& Value);
	void HandleDodgeOrDriftCompleted(const FInputActionValue& Value);
	void HandleDismountTriggered(const FInputActionValue& Value);

private:
	TWeakObjectPtr<ACharacter> CurrentRider;

	FVector2D CachedMoveInput = FVector2D::ZeroVector;
	FVector Velocity = FVector::ZeroVector;
	float CurrentForwardSpeed = 0.0f;
	float VerticalVelocityZ = 0.0f;
	float CurrentBoostEnergy = 100.0f;

	bool bIsBoosting = false;
	bool bIsDrifting = false;
	bool bIsGrounded = true;

	double LastLateralDodgeTime = -10.0;
	FMountTerrainIKData TerrainIKData;
};

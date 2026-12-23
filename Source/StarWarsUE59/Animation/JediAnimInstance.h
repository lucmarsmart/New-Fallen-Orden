#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "JediAnimInstance.generated.h"

class ACharacter;
class UCharacterMovementComponent;
class USkeletalMeshComponent;
class UMeshComponent;

UENUM(BlueprintType)
enum class EJediAnimStance : uint8
{
	Unarmed			UMETA(DisplayName = "Unarmed"),
	SingleBlade		UMETA(DisplayName = "Single Blade"),
	DoubleBladed	UMETA(DisplayName = "Double-Bladed"),
	DualWield		UMETA(DisplayName = "Dual Wield"),
	Crossguard		UMETA(DisplayName = "Crossguard")
};

UENUM(BlueprintType)
enum class EJediWallRunSide : uint8
{
	None	UMETA(DisplayName = "None"),
	Left	UMETA(DisplayName = "Left Wall"),
	Right	UMETA(DisplayName = "Right Wall")
};

UENUM(BlueprintType)
enum class EJediLocomotionGait : uint8
{
	Idle	UMETA(DisplayName = "Idle"),
	Walk	UMETA(DisplayName = "Walk"),
	Jog		UMETA(DisplayName = "Jog"),
	Sprint	UMETA(DisplayName = "Sprint")
};

UENUM(BlueprintType)
enum class EJediHandIKMode : uint8
{
	None			UMETA(DisplayName = "None"),
	TwoHandedSaber	UMETA(DisplayName = "Two-Handed Lightsaber"),
	MountReins		UMETA(DisplayName = "Mount Reins / Handlebars"),
	LedgeClimb		UMETA(DisplayName = "Ledge Climb")
};

USTRUCT(BlueprintType)
struct STARWARSUE59_API FJediMotionMatchingData
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	FVector Velocity = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	FVector Velocity2D = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	float GroundSpeed = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	FVector Acceleration = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	FVector Acceleration2D = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	float LocomotionDirection = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	float AimYawOffset = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	float AimPitchOffset = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	EJediLocomotionGait CurrentGait = EJediLocomotionGait::Idle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bHasVelocity = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bHasAcceleration = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bIsInAir = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bIsFalling = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bIsCrouching = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	bool bShouldPivot = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "MotionMatching")
	FName ActivePoseSearchDatabaseTag = NAME_None;
};

USTRUCT(BlueprintType)
struct STARWARSUE59_API FJediFootIKData
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	FVector LeftFootEffectorLocation = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	FVector RightFootEffectorLocation = FVector::ZeroVector;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	FRotator LeftFootRotationOffset = FRotator::ZeroRotator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	FRotator RightFootRotationOffset = FRotator::ZeroRotator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	float PelvisOffsetZ = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	float LeftFootIKAlpha = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Foot")
	float RightFootIKAlpha = 0.0f;
};

USTRUCT(BlueprintType)
struct STARWARSUE59_API FJediHandIKData
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Hand")
	FTransform LeftHandEffectorTransform = FTransform::Identity;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Hand")
	FTransform RightHandEffectorTransform = FTransform::Identity;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Hand")
	float LeftHandIKAlpha = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Hand")
	float RightHandIKAlpha = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IK|Hand")
	EJediHandIKMode HandIKMode = EJediHandIKMode::None;
};

USTRUCT(BlueprintType)
struct STARWARSUE59_API FSaberTraceHitPayload
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	FHitResult HitResult;

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	FVector BladeVelocity = FVector::ZeroVector;

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	FVector BladeDirection = FVector::UpVector;

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	FName AttackTag = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	float DamageMultiplier = 1.0f;

	UPROPERTY(BlueprintReadOnly, Category = "SaberTrace")
	bool bIsEnvironmentHit = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnJediSaberTraceHit, const FSaberTraceHitPayload&, HitPayload);

/**
 * Core UAnimInstance for the AAA MetaHuman Jedi protagonist (and compatible humanoid rigs) in UE 5.9.
 * Drives Motion Matching / Pose Search / Chooser Tables, Combat Stances, Mount Riding,
 * Wall-Running, Foot IK (stairs/slopes), Hand IK (1H/2H saber, mount reins, ledges),
 * Layered Blend Per Bone from spine_01, and Root Motion synchronization.
 */
UCLASS(Blueprintable, BlueprintType)
class STARWARSUE59_API UJediAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	UJediAnimInstance();

	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds) override;

	// --- State Setters (Called from Combat, Mount, Traversal components or Blueprints) ---

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|Combat")
	void SetCombatState(EJediAnimStance NewStance, bool bNewIsInCombat, bool bNewIsBlocking, bool bNewIsParrying, bool bNewIsUsingForce);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|Mount")
	void SetMountState(bool bNewIsMounted, bool bNewIsBiologicalMount, float NewMountSpeed, float NewMountTurnLean, UMeshComponent* NewMountMesh);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|Traversal")
	void SetWallRunState(bool bNewIsWallRunning, EJediWallRunSide NewWallRunSide);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|Traversal")
	void SetTraversalFlags(bool bNewIsClimbingLedge, bool bNewIsOnZipline);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|IK")
	void SetActiveWeaponMesh(UMeshComponent* NewWeaponMesh);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|IK")
	void SetLedgeHandTargets(const FTransform& LeftHandWorldTransform, const FTransform& RightHandWorldTransform);

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|Blend")
	void SetUpperBodyBlendOverride(bool bEnableOverride, float OverrideAlpha);

	// --- Saber Trace Bridge (Invoked by UAnimNotifyState_SaberTrace) ---

	UFUNCTION(BlueprintCallable, Category = "Jedi|Animation|SaberTrace")
	void NotifySaberTraceHit(const FSaberTraceHitPayload& HitPayload);

	UFUNCTION(BlueprintPure, Category = "Jedi|Animation|MotionMatching")
	FName ResolvePoseSearchDatabaseTag() const;

	// --- Delegates ---

	UPROPERTY(BlueprintAssignable, Category = "Jedi|Animation|SaberTrace")
	FOnJediSaberTraceHit OnSaberCombatHit;

	UPROPERTY(BlueprintAssignable, Category = "Jedi|Animation|SaberTrace")
	FOnJediSaberTraceHit OnSaberEnvironmentContact;

	// --- Motion Matching & Pose Search State ---

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|MotionMatching")
	FJediMotionMatchingData MotionMatchingData;

	// --- Combat State ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	EJediAnimStance Stance = EJediAnimStance::SingleBlade;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	bool bIsInCombat = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	bool bIsBlocking = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	bool bIsParrying = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	bool bIsUsingForce = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	bool bIsRootMotionActive = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|Combat")
	float RootMotionWeight = 0.0f;

	/** Drives MetaHuman hand vein/tendon tension material parameter (0..1). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|Lookdev")
	float HandGripTension = 0.0f;

	// --- Mount State ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Mount")
	bool bIsMounted = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Mount")
	bool bIsBiologicalMount = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Mount")
	float MountSpeed = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Mount")
	float MountTurnLean = 0.0f;

	// --- Parkour / Traversal State ---

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Traversal")
	bool bIsWallRunning = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Traversal")
	EJediWallRunSide WallRunSide = EJediWallRunSide::None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|Traversal")
	float WallRunRollAngle = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Traversal")
	bool bIsClimbingLedge = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Jedi|Traversal")
	bool bIsOnZipline = false;

	// --- Layered Blend Per Bone (from spine_01) ---

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|LayeredBlend")
	FName UpperBodyBlendRootBone = FName(TEXT("spine_01"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|LayeredBlend")
	bool bUseMeshSpaceRotationBlend = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|LayeredBlend")
	float UpperBodyBlendAlpha = 0.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|LayeredBlend")
	float UpperBodyBlendInterpSpeed = 12.0f;

	// --- Foot IK & Hand IK Outputs ---

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|IK")
	FJediFootIKData FootIKData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Jedi|IK")
	FJediHandIKData HandIKData;

protected:
	// --- Configuration Parameters ---

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|Gait")
	float WalkSpeedThreshold = 20.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|Gait")
	float JogSpeedThreshold = 240.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|Gait")
	float SprintSpeedThreshold = 520.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	bool bEnableFootIK = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	FName LeftFootSocketName = FName(TEXT("foot_l"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	FName RightFootSocketName = FName(TEXT("foot_r"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	float FootIKTraceUpDistance = 45.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	float FootIKTraceDownDistance = 55.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	float FootHeightOffset = 5.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	float MaxFootRotationDegrees = 35.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	float FootIKInterpSpeed = 16.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|FootIK")
	TEnumAsByte<ECollisionChannel> FootIKTraceChannel = ECC_Visibility;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|HandIK")
	FName SaberOffHandSocketName = FName(TEXT("Saber_OffHandGrip"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|HandIK")
	FName MountLeftReinSocketName = FName(TEXT("Mount_LeftRein"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|HandIK")
	FName MountRightReinSocketName = FName(TEXT("Mount_RightRein"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|HandIK")
	float HandIKInterpSpeed = 14.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Jedi|Config|Traversal")
	float MaxWallRunRollAngle = 22.0f;

private:
	void UpdateMovementAndMotionMatching(float DeltaSeconds);
	void UpdateFootIK(float DeltaSeconds);
	bool TraceFoot(const USkeletalMeshComponent* MeshComp, const FName& FootSocketName, float& OutOffsetZ, FRotator& OutRotationOffset) const;
	void UpdateHandIK(float DeltaSeconds);
	void SyncRootMotionState();

	UPROPERTY(Transient)
	TWeakObjectPtr<ACharacter> CachedCharacter;

	UPROPERTY(Transient)
	TWeakObjectPtr<UCharacterMovementComponent> CachedMovementComponent;

	UPROPERTY(Transient)
	TWeakObjectPtr<UMeshComponent> ActiveWeaponMesh;

	UPROPERTY(Transient)
	TWeakObjectPtr<UMeshComponent> ActiveMountMesh;

	// Thread-safe intermediate targets computed on game thread and smoothed on worker thread
	float TargetUpperBodyBlendAlpha = 0.0f;
	bool bHasUpperBodyBlendOverride = false;
	float UpperBodyBlendOverrideAlpha = 0.0f;

	float TargetPelvisOffsetZ = 0.0f;
	FVector TargetLeftFootEffector = FVector::ZeroVector;
	FVector TargetRightFootEffector = FVector::ZeroVector;
	FRotator TargetLeftFootRotation = FRotator::ZeroRotator;
	FRotator TargetRightFootRotation = FRotator::ZeroRotator;
	float TargetFootIKAlpha = 0.0f;

	FTransform TargetLeftHandTransform = FTransform::Identity;
	FTransform TargetRightHandTransform = FTransform::Identity;
	float TargetLeftHandIKAlpha = 0.0f;
	float TargetRightHandIKAlpha = 0.0f;
	EJediHandIKMode TargetHandIKMode = EJediHandIKMode::None;

	FTransform LedgeLeftHandWorldTransform = FTransform::Identity;
	FTransform LedgeRightHandWorldTransform = FTransform::Identity;
};

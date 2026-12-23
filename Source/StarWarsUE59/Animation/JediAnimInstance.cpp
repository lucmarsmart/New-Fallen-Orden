#include "Animation/JediAnimInstance.h"

#include "Animation/AnimMontage.h"
#include "Components/CapsuleComponent.h"
#include "Components/MeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

UJediAnimInstance::UJediAnimInstance()
{
	Stance = EJediAnimStance::SingleBlade;
	UpperBodyBlendRootBone = FName(TEXT("spine_01"));
	bUseMeshSpaceRotationBlend = true;
}

void UJediAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	APawn* OwnerPawn = TryGetPawnOwner();
	if (ACharacter* OwnerChar = Cast<ACharacter>(OwnerPawn))
	{
		CachedCharacter = OwnerChar;
		CachedMovementComponent = OwnerChar->GetCharacterMovement();
	}
}

void UJediAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (DeltaSeconds <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	if (!CachedCharacter.IsValid())
	{
		if (ACharacter* OwnerChar = Cast<ACharacter>(TryGetPawnOwner()))
		{
			CachedCharacter = OwnerChar;
			CachedMovementComponent = OwnerChar->GetCharacterMovement();
		}
	}

	SyncRootMotionState();
	UpdateMovementAndMotionMatching(DeltaSeconds);
	UpdateFootIK(DeltaSeconds);
	UpdateHandIK(DeltaSeconds);
}

void UJediAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);

	if (DeltaSeconds <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	// Smooth Layered Blend Per Bone alpha (from spine_01)
	const float DesiredUpperAlpha = bHasUpperBodyBlendOverride ? UpperBodyBlendOverrideAlpha : TargetUpperBodyBlendAlpha;
	UpperBodyBlendAlpha = FMath::FInterpTo(UpperBodyBlendAlpha, DesiredUpperAlpha, DeltaSeconds, UpperBodyBlendInterpSpeed);

	// Smooth Foot IK outputs
	FootIKData.PelvisOffsetZ = FMath::FInterpTo(FootIKData.PelvisOffsetZ, TargetPelvisOffsetZ, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.LeftFootEffectorLocation = FMath::VInterpTo(FootIKData.LeftFootEffectorLocation, TargetLeftFootEffector, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.RightFootEffectorLocation = FMath::VInterpTo(FootIKData.RightFootEffectorLocation, TargetRightFootEffector, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.LeftFootRotationOffset = FMath::RInterpTo(FootIKData.LeftFootRotationOffset, TargetLeftFootRotation, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.RightFootRotationOffset = FMath::RInterpTo(FootIKData.RightFootRotationOffset, TargetRightFootRotation, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.LeftFootIKAlpha = FMath::FInterpTo(FootIKData.LeftFootIKAlpha, TargetFootIKAlpha, DeltaSeconds, FootIKInterpSpeed);
	FootIKData.RightFootIKAlpha = FMath::FInterpTo(FootIKData.RightFootIKAlpha, TargetFootIKAlpha, DeltaSeconds, FootIKInterpSpeed);

	// Smooth Hand IK outputs
	HandIKData.HandIKMode = TargetHandIKMode;
	HandIKData.LeftHandIKAlpha = FMath::FInterpTo(HandIKData.LeftHandIKAlpha, TargetLeftHandIKAlpha, DeltaSeconds, HandIKInterpSpeed);
	HandIKData.RightHandIKAlpha = FMath::FInterpTo(HandIKData.RightHandIKAlpha, TargetRightHandIKAlpha, DeltaSeconds, HandIKInterpSpeed);
	HandIKData.LeftHandEffectorTransform.Blend(HandIKData.LeftHandEffectorTransform, TargetLeftHandTransform, FMath::Clamp(DeltaSeconds * HandIKInterpSpeed, 0.0f, 1.0f));
	HandIKData.RightHandEffectorTransform.Blend(HandIKData.RightHandEffectorTransform, TargetRightHandTransform, FMath::Clamp(DeltaSeconds * HandIKInterpSpeed, 0.0f, 1.0f));

	// Smooth Wall-Run roll angle
	float DesiredWallRoll = 0.0f;
	if (bIsWallRunning)
	{
		DesiredWallRoll = (WallRunSide == EJediWallRunSide::Left) ? -MaxWallRunRollAngle : MaxWallRunRollAngle;
	}
	WallRunRollAngle = FMath::FInterpTo(WallRunRollAngle, DesiredWallRoll, DeltaSeconds, 10.0f);

	// Drive MetaHuman forearm/hand tendon & vein tension material parameter
	const float DesiredGripTension = (bIsBlocking || bIsParrying || bIsRootMotionActive || bIsClimbingLedge)
		? 1.0f
		: ((Stance != EJediAnimStance::Unarmed && bIsInCombat) ? 0.65f : (bIsMounted ? 0.5f : 0.1f));
	HandGripTension = FMath::FInterpTo(HandGripTension, DesiredGripTension, DeltaSeconds, 8.0f);
}

void UJediAnimInstance::SetCombatState(EJediAnimStance NewStance, bool bNewIsInCombat, bool bNewIsBlocking, bool bNewIsParrying, bool bNewIsUsingForce)
{
	Stance = NewStance;
	bIsInCombat = bNewIsInCombat;
	bIsBlocking = bNewIsBlocking;
	bIsParrying = bNewIsParrying;
	bIsUsingForce = bNewIsUsingForce;
}

void UJediAnimInstance::SetMountState(bool bNewIsMounted, bool bNewIsBiologicalMount, float NewMountSpeed, float NewMountTurnLean, UMeshComponent* NewMountMesh)
{
	bIsMounted = bNewIsMounted;
	bIsBiologicalMount = bNewIsBiologicalMount;
	MountSpeed = FMath::Max(0.0f, NewMountSpeed);
	MountTurnLean = FMath::Clamp(NewMountTurnLean, -1.0f, 1.0f);
	ActiveMountMesh = NewMountMesh;
}

void UJediAnimInstance::SetWallRunState(bool bNewIsWallRunning, EJediWallRunSide NewWallRunSide)
{
	bIsWallRunning = bNewIsWallRunning;
	WallRunSide = bNewIsWallRunning ? NewWallRunSide : EJediWallRunSide::None;
}

void UJediAnimInstance::SetTraversalFlags(bool bNewIsClimbingLedge, bool bNewIsOnZipline)
{
	bIsClimbingLedge = bNewIsClimbingLedge;
	bIsOnZipline = bNewIsOnZipline;
}

void UJediAnimInstance::SetActiveWeaponMesh(UMeshComponent* NewWeaponMesh)
{
	ActiveWeaponMesh = NewWeaponMesh;
}

void UJediAnimInstance::SetLedgeHandTargets(const FTransform& LeftHandWorldTransform, const FTransform& RightHandWorldTransform)
{
	LedgeLeftHandWorldTransform = LeftHandWorldTransform;
	LedgeRightHandWorldTransform = RightHandWorldTransform;
}

void UJediAnimInstance::SetUpperBodyBlendOverride(bool bEnableOverride, float OverrideAlpha)
{
	bHasUpperBodyBlendOverride = bEnableOverride;
	UpperBodyBlendOverrideAlpha = FMath::Clamp(OverrideAlpha, 0.0f, 1.0f);
}

void UJediAnimInstance::NotifySaberTraceHit(const FSaberTraceHitPayload& HitPayload)
{
	if (HitPayload.bIsEnvironmentHit)
	{
		OnSaberEnvironmentContact.Broadcast(HitPayload);
	}
	else
	{
		OnSaberCombatHit.Broadcast(HitPayload);
	}
}

FName UJediAnimInstance::ResolvePoseSearchDatabaseTag() const
{
	if (bIsMounted)
	{
		return bIsBiologicalMount ? FName(TEXT("PSD_Mounted_Creature")) : FName(TEXT("PSD_Mounted_Speeder"));
	}

	if (bIsWallRunning || bIsClimbingLedge || bIsOnZipline)
	{
		return FName(TEXT("PSD_Jedi_Traversal"));
	}

	if (!bIsInCombat || Stance == EJediAnimStance::Unarmed)
	{
		return FName(TEXT("PSD_Jedi_Unarmed_Exploration"));
	}

	switch (Stance)
	{
	case EJediAnimStance::DoubleBladed:
		return FName(TEXT("PSD_Jedi_Combat_DoubleBladed"));
	case EJediAnimStance::DualWield:
		return FName(TEXT("PSD_Jedi_Combat_DualWield"));
	case EJediAnimStance::Crossguard:
		return FName(TEXT("PSD_Jedi_Combat_Crossguard"));
	case EJediAnimStance::SingleBlade:
	default:
		return FName(TEXT("PSD_Jedi_Combat_SingleBlade"));
	}
}

void UJediAnimInstance::SyncRootMotionState()
{
	UAnimMontage* ActiveMontage = GetCurrentActiveMontage();
	const bool bMontageHasRootMotion = (ActiveMontage != nullptr) && ActiveMontage->HasRootMotion();
	bIsRootMotionActive = bMontageHasRootMotion || (RootMotionMode == ERootMotionMode::RootMotionFromEverything);
	RootMotionWeight = bIsRootMotionActive ? 1.0f : 0.0f;

	// Layered Blend Per Bone from spine_01:
	// Full-body Root Motion attacks/dodges/rolls take priority (alpha = 0).
	// Moving while blocking, using Force powers, or riding mounts activates upper-body layer (alpha = 1).
	if (bIsRootMotionActive && !bIsUsingForce)
	{
		TargetUpperBodyBlendAlpha = 0.0f;
	}
	else if (bIsBlocking || bIsParrying || bIsUsingForce || (bIsInCombat && MotionMatchingData.bHasVelocity))
	{
		TargetUpperBodyBlendAlpha = 1.0f;
	}
	else
	{
		TargetUpperBodyBlendAlpha = 0.0f;
	}
}

void UJediAnimInstance::UpdateMovementAndMotionMatching(float DeltaSeconds)
{
	ACharacter* OwnerChar = CachedCharacter.Get();
	UCharacterMovementComponent* MoveComp = CachedMovementComponent.Get();
	if (!OwnerChar || !MoveComp)
	{
		return;
	}

	const FVector Vel = OwnerChar->GetVelocity();
	const FVector Vel2D(Vel.X, Vel.Y, 0.0f);
	const float Speed2D = Vel2D.Size();

	const FVector Accel = MoveComp->GetCurrentAcceleration();
	const FVector Accel2D(Accel.X, Accel.Y, 0.0f);

	MotionMatchingData.Velocity = Vel;
	MotionMatchingData.Velocity2D = Vel2D;
	MotionMatchingData.GroundSpeed = Speed2D;
	MotionMatchingData.Acceleration = Accel;
	MotionMatchingData.Acceleration2D = Accel2D;
	MotionMatchingData.bHasVelocity = Speed2D > 3.0f;
	MotionMatchingData.bHasAcceleration = Accel2D.SizeSquared() > 1.0f;
	MotionMatchingData.bIsInAir = MoveComp->IsFalling();
	MotionMatchingData.bIsFalling = MotionMatchingData.bIsInAir && (Vel.Z < -100.0f);
	MotionMatchingData.bIsCrouching = OwnerChar->bIsCrouched;

	// Compute locomotion angle relative to actor facing (-180..180)
	if (MotionMatchingData.bHasVelocity)
	{
		const FVector LocalVel = OwnerChar->GetActorRotation().UnrotateVector(Vel2D);
		MotionMatchingData.LocomotionDirection = FMath::RadiansToDegrees(FMath::Atan2(LocalVel.Y, LocalVel.X));
	}
	else
	{
		MotionMatchingData.LocomotionDirection = 0.0f;
	}

	// Detect 180-degree pivot intent for Motion Matching Pose Search
	if (MotionMatchingData.bHasVelocity && MotionMatchingData.bHasAcceleration)
	{
		const float DotVelAccel = FVector::DotProduct(Vel2D.GetSafeNormal(), Accel2D.GetSafeNormal());
		MotionMatchingData.bShouldPivot = (DotVelAccel < -0.5f) && (Speed2D > WalkSpeedThreshold);
	}
	else
	{
		MotionMatchingData.bShouldPivot = false;
	}

	// Aim Offset relative to actor rotation
	const FRotator DeltaAim = (OwnerChar->GetBaseAimRotation() - OwnerChar->GetActorRotation()).GetNormalized();
	MotionMatchingData.AimYawOffset = FMath::Clamp(DeltaAim.Yaw, -90.0f, 90.0f);
	MotionMatchingData.AimPitchOffset = FMath::Clamp(DeltaAim.Pitch, -75.0f, 75.0f);

	// Resolve gait bucket for Chooser Table
	if (Speed2D < WalkSpeedThreshold)
	{
		MotionMatchingData.CurrentGait = EJediLocomotionGait::Idle;
	}
	else if (Speed2D < JogSpeedThreshold)
	{
		MotionMatchingData.CurrentGait = EJediLocomotionGait::Walk;
	}
	else if (Speed2D < SprintSpeedThreshold)
	{
		MotionMatchingData.CurrentGait = EJediLocomotionGait::Jog;
	}
	else
	{
		MotionMatchingData.CurrentGait = EJediLocomotionGait::Sprint;
	}

	MotionMatchingData.ActivePoseSearchDatabaseTag = ResolvePoseSearchDatabaseTag();
}

void UJediAnimInstance::UpdateFootIK(float DeltaSeconds)
{
	const USkeletalMeshComponent* MeshComp = GetSkelMeshComponent();
	const bool bCanUseFootIK = bEnableFootIK
		&& MeshComp != nullptr
		&& !MotionMatchingData.bIsInAir
		&& !bIsMounted
		&& !bIsWallRunning
		&& !bIsClimbingLedge
		&& !bIsOnZipline
		&& !bIsRootMotionActive;

	if (!bCanUseFootIK)
	{
		TargetFootIKAlpha = 0.0f;
		TargetPelvisOffsetZ = 0.0f;
		TargetLeftFootEffector = FVector::ZeroVector;
		TargetRightFootEffector = FVector::ZeroVector;
		TargetLeftFootRotation = FRotator::ZeroRotator;
		TargetRightFootRotation = FRotator::ZeroRotator;
		return;
	}

	float LeftOffsetZ = 0.0f;
	float RightOffsetZ = 0.0f;
	FRotator LeftRot = FRotator::ZeroRotator;
	FRotator RightRot = FRotator::ZeroRotator;

	const bool bLeftHit = TraceFoot(MeshComp, LeftFootSocketName, LeftOffsetZ, LeftRot);
	const bool bRightHit = TraceFoot(MeshComp, RightFootSocketName, RightOffsetZ, RightRot);

	if (!bLeftHit && !bRightHit)
	{
		TargetFootIKAlpha = 0.0f;
		TargetPelvisOffsetZ = 0.0f;
		return;
	}

	// Drop pelvis to match the lowest foot so neither leg hyper-extends on stairs/slopes
	const float MinOffsetZ = FMath::Min(bLeftHit ? LeftOffsetZ : 0.0f, bRightHit ? RightOffsetZ : 0.0f);
	TargetPelvisOffsetZ = FMath::Clamp(MinOffsetZ, -45.0f, 15.0f);

	// Express each foot effector offset relative to the shifted pelvis
	const float LeftEffectorZ = bLeftHit ? (LeftOffsetZ - TargetPelvisOffsetZ) : 0.0f;
	const float RightEffectorZ = bRightHit ? (RightOffsetZ - TargetPelvisOffsetZ) : 0.0f;

	TargetLeftFootEffector = FVector(0.0f, 0.0f, LeftEffectorZ);
	TargetRightFootEffector = FVector(0.0f, 0.0f, RightEffectorZ);
	TargetLeftFootRotation = LeftRot;
	TargetRightFootRotation = RightRot;
	TargetFootIKAlpha = 1.0f;
}

bool UJediAnimInstance::TraceFoot(const USkeletalMeshComponent* MeshComp, const FName& FootSocketName, float& OutOffsetZ, FRotator& OutRotationOffset) const
{
	UWorld* World = GetWorld();
	const ACharacter* OwnerChar = CachedCharacter.Get();
	if (!World || !OwnerChar || !MeshComp || !MeshComp->DoesSocketExist(FootSocketName))
	{
		return false;
	}

	const FVector FootLocation = MeshComp->GetSocketLocation(FootSocketName);
	const float CapsuleBottomZ = OwnerChar->GetActorLocation().Z - (OwnerChar->GetCapsuleComponent() ? OwnerChar->GetCapsuleComponent()->GetScaledCapsuleHalfHeight() : 88.0f);

	const FVector TraceStart(FootLocation.X, FootLocation.Y, CapsuleBottomZ + FootIKTraceUpDistance);
	const FVector TraceEnd(FootLocation.X, FootLocation.Y, CapsuleBottomZ - FootIKTraceDownDistance);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(JediFootIKTrace), false, OwnerChar);
	QueryParams.bReturnPhysicalMaterial = false;

	FHitResult HitResult;
	if (!World->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, FootIKTraceChannel, QueryParams))
	{
		return false;
	}

	OutOffsetZ = (HitResult.ImpactPoint.Z - CapsuleBottomZ) + FootHeightOffset;

	// Convert surface normal into local pitch/roll foot alignment
	const FVector LocalNormal = OwnerChar->GetActorTransform().InverseTransformVectorNoScale(HitResult.ImpactNormal);
	const float RollDeg = FMath::Clamp(FMath::RadiansToDegrees(FMath::Atan2(LocalNormal.Y, LocalNormal.Z)), -MaxFootRotationDegrees, MaxFootRotationDegrees);
	const float PitchDeg = FMath::Clamp(-FMath::RadiansToDegrees(FMath::Atan2(LocalNormal.X, LocalNormal.Z)), -MaxFootRotationDegrees, MaxFootRotationDegrees);
	OutRotationOffset = FRotator(PitchDeg, 0.0f, RollDeg);

	return true;
}

void UJediAnimInstance::UpdateHandIK(float DeltaSeconds)
{
	// Priority 1: Ledge Climbing
	if (bIsClimbingLedge)
	{
		TargetHandIKMode = EJediHandIKMode::LedgeClimb;
		TargetLeftHandTransform = LedgeLeftHandWorldTransform;
		TargetRightHandTransform = LedgeRightHandWorldTransform;
		TargetLeftHandIKAlpha = 1.0f;
		TargetRightHandIKAlpha = 1.0f;
		return;
	}

	// Priority 2: Mount Reins / Speeder Handlebars
	if (bIsMounted && ActiveMountMesh.IsValid())
	{
		const UMeshComponent* MountMesh = ActiveMountMesh.Get();
		const bool bHasLeft = MountMesh->DoesSocketExist(MountLeftReinSocketName);
		const bool bHasRight = MountMesh->DoesSocketExist(MountRightReinSocketName);

		TargetHandIKMode = EJediHandIKMode::MountReins;
		TargetLeftHandTransform = bHasLeft ? MountMesh->GetSocketTransform(MountLeftReinSocketName, RTS_World) : FTransform::Identity;
		TargetRightHandTransform = bHasRight ? MountMesh->GetSocketTransform(MountRightReinSocketName, RTS_World) : FTransform::Identity;
		TargetLeftHandIKAlpha = bHasLeft ? 1.0f : 0.0f;
		TargetRightHandIKAlpha = bHasRight ? 1.0f : 0.0f;
		return;
	}

	// Priority 3: Two-Handed Lightsaber Grip (SingleBlade, DoubleBladed, Crossguard)
	const bool bRequiresTwoHands = (Stance == EJediAnimStance::SingleBlade
		|| Stance == EJediAnimStance::DoubleBladed
		|| Stance == EJediAnimStance::Crossguard)
		&& !bIsUsingForce;

	if (bRequiresTwoHands)
	{
		const UMeshComponent* SocketSource = ActiveWeaponMesh.IsValid() ? ActiveWeaponMesh.Get() : Cast<UMeshComponent>(GetSkelMeshComponent());
		if (SocketSource && SocketSource->DoesSocketExist(SaberOffHandSocketName))
		{
			TargetHandIKMode = EJediHandIKMode::TwoHandedSaber;
			TargetLeftHandTransform = SocketSource->GetSocketTransform(SaberOffHandSocketName, RTS_World);
			TargetLeftHandIKAlpha = 1.0f;
			TargetRightHandIKAlpha = 0.0f;
			return;
		}
	}

	// Default: No Hand IK override (e.g., Unarmed, DualWield, or Force Push)
	TargetHandIKMode = EJediHandIKMode::None;
	TargetLeftHandIKAlpha = 0.0f;
	TargetRightHandIKAlpha = 0.0f;
}

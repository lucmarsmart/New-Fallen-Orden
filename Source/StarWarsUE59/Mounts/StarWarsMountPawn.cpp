// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "Mounts/StarWarsMountPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "Mounts/MountRiderComponent.h"
#include "StarWarsUE59.h"

AStarWarsMountPawn::AStarWarsMountPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionHull = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionHull"));
	CollisionHull->InitBoxExtent(FVector(120.0f, 55.0f, 65.0f));
	CollisionHull->SetCollisionProfileName(TEXT("Pawn"));
	CollisionHull->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionHull->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);
	RootComponent = CollisionHull;

	MountMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("MountMesh"));
	MountMesh->SetupAttachment(CollisionHull);
	MountMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(CollisionHull);
	CameraBoom->TargetArmLength = BaseCameraArmLength;
	CameraBoom->SocketOffset = FVector(0.0f, 0.0f, 95.0f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 8.5f;
	CameraBoom->bEnableCameraRotationLag = true;
	CameraBoom->CameraRotationLagSpeed = 10.0f;
	CameraBoom->bDoCollisionTest = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	FollowCamera->FieldOfView = BaseCameraFOV;

	AutoPossessPlayer = EAutoReceiveInput::Disabled;
}

void AStarWarsMountPawn::BeginPlay()
{
	Super::BeginPlay();
	CurrentBoostEnergy = MaxBoostEnergy;
	UpdateTerrainIKSamples();
}

void AStarWarsMountPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (MountKind == EMountKind::BiologicalCreature)
	{
		TickBiologicalCreature(DeltaTime);
	}
	else
	{
		TickRepulsorSpeeder(DeltaTime);
	}

	UpdateDynamicCamera(DeltaTime);

	const float MaxRefSpeed = (MountKind == EMountKind::BiologicalCreature) ? CreatureGallopSpeed : SpeederBoostSpeed;
	const float Normalized = FMath::Clamp(FMath::Abs(CurrentForwardSpeed) / FMath::Max(1.0f, MaxRefSpeed), 0.0f, 1.0f);
	OnMountSpeedChanged.Broadcast(CurrentForwardSpeed, Normalized, bIsBoosting);
}

void AStarWarsMountPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AStarWarsMountPawn::HandleMoveInput);
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Completed, this, &AStarWarsMountPawn::HandleMoveInput);
		}
		if (LookAction)
		{
			EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AStarWarsMountPawn::HandleLookInput);
		}
		if (JumpOrBoostAction)
		{
			EnhancedInput->BindAction(JumpOrBoostAction, ETriggerEvent::Started, this, &AStarWarsMountPawn::HandleJumpOrBoostStarted);
			EnhancedInput->BindAction(JumpOrBoostAction, ETriggerEvent::Completed, this, &AStarWarsMountPawn::HandleJumpOrBoostCompleted);
		}
		if (DodgeOrDriftAction)
		{
			EnhancedInput->BindAction(DodgeOrDriftAction, ETriggerEvent::Started, this, &AStarWarsMountPawn::HandleDodgeOrDriftStarted);
			EnhancedInput->BindAction(DodgeOrDriftAction, ETriggerEvent::Completed, this, &AStarWarsMountPawn::HandleDodgeOrDriftCompleted);
		}
		if (DismountAction)
		{
			EnhancedInput->BindAction(DismountAction, ETriggerEvent::Started, this, &AStarWarsMountPawn::HandleDismountTriggered);
		}
	}
}

void AStarWarsMountPawn::OnRiderMounted(ACharacter* NewRider)
{
	CurrentRider = NewRider;
	CachedMoveInput = FVector2D::ZeroVector;
}

void AStarWarsMountPawn::OnRiderDismounted()
{
	CurrentRider.Reset();
	CachedMoveInput = FVector2D::ZeroVector;
	bIsBoosting = false;
	bIsDrifting = false;
}

FTransform AStarWarsMountPawn::GetRiderSeatWorldTransform() const
{
	if (MountMesh && MountMesh->DoesSocketExist(RiderSeatSocketName))
	{
		return MountMesh->GetSocketTransform(RiderSeatSocketName, RTS_World);
	}
	return FTransform(GetActorRotation(), GetActorLocation() + FVector(0.0f, 0.0f, 85.0f));
}

void AStarWarsMountPawn::SetMoveInput(FVector2D InMoveInput)
{
	CachedMoveInput.X = FMath::Clamp(InMoveInput.X, -1.0f, 1.0f);
	CachedMoveInput.Y = FMath::Clamp(InMoveInput.Y, -1.0f, 1.0f);
}

void AStarWarsMountPawn::RequestJumpOrBoostStart()
{
	if (MountKind == EMountKind::BiologicalCreature)
	{
		if (bIsGrounded)
		{
			VerticalVelocityZ = CreatureJumpVelocityZ;
			bIsGrounded = false;
		}
		else
		{
			bIsBoosting = true;
		}
	}
	else
	{
		if (CurrentBoostEnergy > 10.0f)
		{
			bIsBoosting = true;
		}
	}
}

void AStarWarsMountPawn::RequestBoostStop()
{
	bIsBoosting = false;
}

void AStarWarsMountPawn::RequestLateralDodgeOrDriftStart(float DirectionSign)
{
	if (MountKind == EMountKind::BiologicalCreature)
	{
		const UWorld* World = GetWorld();
		if (World && (World->GetTimeSeconds() - LastLateralDodgeTime) >= CreatureLateralDodgeCooldown)
		{
			LastLateralDodgeTime = World->GetTimeSeconds();
			const float Sign = (FMath::Abs(DirectionSign) > 0.1f) ? FMath::Sign(DirectionSign) : 1.0f;
			Velocity += GetActorRightVector() * (CreatureLateralDodgeSpeed * Sign);
		}
	}
	else
	{
		bIsDrifting = true;
	}
}

void AStarWarsMountPawn::RequestDriftStop()
{
	bIsDrifting = false;
}

void AStarWarsMountPawn::RequestDismountFromRider()
{
	if (ACharacter* Rider = CurrentRider.Get())
	{
		if (UMountRiderComponent* RiderComp = Rider->FindComponentByClass<UMountRiderComponent>())
		{
			RiderComp->TryDismount();
		}
	}
}

void AStarWarsMountPawn::TickBiologicalCreature(float DeltaTime)
{
	const float ForwardAxis = IsOccupied() ? CachedMoveInput.Y : 0.0f;
	const float TurnAxis = IsOccupied() ? CachedMoveInput.X : 0.0f;

	// Yaw turning.
	if (FMath::Abs(TurnAxis) > KINDA_SMALL_NUMBER)
	{
		AddActorWorldRotation(FRotator(0.0f, TurnAxis * CreatureTurnRateDegPerSec * DeltaTime, 0.0f));
	}

	// Gallop / trot speed integration.
	const float TargetMaxSpeed = bIsBoosting ? CreatureGallopSpeed : CreatureTrotSpeed;
	const float DesiredSpeed = (ForwardAxis >= 0.0f)
		? (ForwardAxis * TargetMaxSpeed)
		: (ForwardAxis * CreatureTrotSpeed * 0.45f);

	CurrentForwardSpeed = FMath::FInterpConstantTo(CurrentForwardSpeed, DesiredSpeed, DeltaTime, CreatureAcceleration);

	// Decay lateral dodge velocity smoothly.
	const FVector LateralVel = Velocity - Velocity.ProjectOnToNormal(GetActorForwardVector());
	const FVector DecayedLateral = FMath::VInterpTo(LateralVel, FVector::ZeroVector, DeltaTime, 7.0f);

	// Gravity & ground clamping.
	UpdateTerrainIKSamples();
	if (!bIsGrounded)
	{
		VerticalVelocityZ += CreatureGravityZ * DeltaTime;
	}

	Velocity = GetActorForwardVector() * CurrentForwardSpeed + DecayedLateral;
	const FVector DeltaMove = FVector(Velocity.X, Velocity.Y, VerticalVelocityZ) * DeltaTime;
	MoveWithAntiPenetrationSweep(DeltaMove);

	// Re-check ground snap if descending.
	if (VerticalVelocityZ <= 0.0f && TerrainIKData.bIsGrounded && TerrainIKData.GroundClearanceCm <= 12.0f)
	{
		bIsGrounded = true;
		VerticalVelocityZ = 0.0f;
	}
	else if (!TerrainIKData.bIsGrounded)
	{
		bIsGrounded = false;
	}

	// Align pitch & roll smoothly to terrain normal.
	const FVector UpVec = TerrainIKData.bIsGrounded ? TerrainIKData.AverageGroundNormal : FVector::UpVector;
	const FVector ForwardProjected = FVector::VectorPlaneProject(GetActorForwardVector(), UpVec).GetSafeNormal();
	if (!ForwardProjected.IsNearlyZero())
	{
		const FRotator TargetRot = FRotationMatrix::MakeFromXZ(ForwardProjected, UpVec).Rotator();
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRot, DeltaTime, 7.5f));
	}
}

void AStarWarsMountPawn::TickRepulsorSpeeder(float DeltaTime)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const float ForwardAxis = IsOccupied() ? CachedMoveInput.Y : 0.0f;
	const float TurnAxis = IsOccupied() ? CachedMoveInput.X : 0.0f;

	// Boost energy management.
	if (bIsBoosting && ForwardAxis > 0.1f)
	{
		CurrentBoostEnergy = FMath::Max(0.0f, CurrentBoostEnergy - BoostDrainPerSecond * DeltaTime);
		if (CurrentBoostEnergy <= KINDA_SMALL_NUMBER)
		{
			bIsBoosting = false;
		}
		OnMountBoostEnergyChanged.Broadcast(CurrentBoostEnergy, MaxBoostEnergy);
	}
	else if (CurrentBoostEnergy < MaxBoostEnergy)
	{
		CurrentBoostEnergy = FMath::Min(MaxBoostEnergy, CurrentBoostEnergy + BoostRegenPerSecond * DeltaTime);
		OnMountBoostEnergyChanged.Broadcast(CurrentBoostEnergy, MaxBoostEnergy);
	}

	// Yaw steering with drift authority boost.
	const float EffectiveTurnRate = SpeederTurnRateDegPerSec * (bIsDrifting ? SpeederDriftTurnMultiplier : 1.0f);
	if (FMath::Abs(TurnAxis) > KINDA_SMALL_NUMBER)
	{
		AddActorWorldRotation(FRotator(0.0f, TurnAxis * EffectiveTurnRate * DeltaTime, 0.0f));
	}

	// Forward thrust & lateral drift physics.
	const float TargetTopSpeed = bIsBoosting ? SpeederBoostSpeed : SpeederCruiseSpeed;
	const float DesiredForwardSpeed = (ForwardAxis >= 0.0f)
		? (ForwardAxis * TargetTopSpeed)
		: (ForwardAxis * SpeederCruiseSpeed * 0.4f);

	const FVector ForwardDir = GetActorForwardVector();
	const FVector RightDir = GetActorRightVector();

	float ForwardComp = FVector::DotProduct(Velocity, ForwardDir);
	float LateralComp = FVector::DotProduct(Velocity, RightDir);

	ForwardComp = FMath::FInterpConstantTo(ForwardComp, DesiredForwardSpeed, DeltaTime, SpeederAcceleration);
	// Low lateral grip when drifting -> wide controllable power-slide!
	const float LateralGrip = bIsDrifting ? 1.8f : 7.5f;
	LateralComp = FMath::FInterpTo(LateralComp, 0.0f, DeltaTime, LateralGrip);

	CurrentForwardSpeed = ForwardComp;
	Velocity = ForwardDir * ForwardComp + RightDir * LateralComp;

	// 4-point physics suspension raycast hover solver.
	const FVector HullExtent = CollisionHull->GetScaledBoxExtent();
	const FVector LocalThrusters[4] = {
		FVector(HullExtent.X * 0.8f, -HullExtent.Y * 0.75f, 0.0f),
		FVector(HullExtent.X * 0.8f,  HullExtent.Y * 0.75f, 0.0f),
		FVector(-HullExtent.X * 0.8f, -HullExtent.Y * 0.75f, 0.0f),
		FVector(-HullExtent.X * 0.8f,  HullExtent.Y * 0.75f, 0.0f)
	};

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SpeederHoverSuspension), false, this);
	if (CurrentRider.IsValid())
	{
		QueryParams.AddIgnoredActor(CurrentRider.Get());
	}

	float TotalHoverAccelZ = 0.0f;
	int32 GroundedThrusters = 0;
	FVector SumNormals = FVector::ZeroVector;
	float AverageClearance = HoverMaxRayLengthCm;

	for (int32 i = 0; i < 4; ++i)
	{
		const FVector Start = GetActorTransform().TransformPosition(LocalThrusters[i]);
		const FVector End = Start - FVector::UpVector * HoverMaxRayLengthCm;
		FHitResult Hit;
		if (World->LineTraceSingleByChannel(Hit, Start, End, StarWarsConstants::MountGroundChannel, QueryParams))
		{
			const float CurrentHeight = Hit.Distance;
			const float CompressionError = HoverTargetHeightCm - CurrentHeight;
			// Spring-damper hover equation: a = k * x - c * v_z
			TotalHoverAccelZ += (CompressionError * SuspensionStiffness) - (VerticalVelocityZ * SuspensionDamping);
			SumNormals += Hit.ImpactNormal;
			AverageClearance = FMath::Min(AverageClearance, CurrentHeight);
			++GroundedThrusters;
		}
	}

	if (GroundedThrusters > 0)
	{
		bIsGrounded = true;
		VerticalVelocityZ += (TotalHoverAccelZ / static_cast<float>(GroundedThrusters)) * DeltaTime;
		VerticalVelocityZ = FMath::Clamp(VerticalVelocityZ, -1200.0f, 1200.0f);
		TerrainIKData.AverageGroundNormal = SumNormals.GetSafeNormal();
		TerrainIKData.GroundClearanceCm = AverageClearance;
		TerrainIKData.bIsGrounded = true;
	}
	else
	{
		bIsGrounded = false;
		VerticalVelocityZ += CreatureGravityZ * 0.75f * DeltaTime;
		TerrainIKData.AverageGroundNormal = FVector::UpVector;
		TerrainIKData.bIsGrounded = false;
	}

	const FVector DeltaMove = FVector(Velocity.X, Velocity.Y, VerticalVelocityZ) * DeltaTime;
	MoveWithAntiPenetrationSweep(DeltaMove);

	// Align speeder pitch to terrain and roll/bank into turns.
	const FVector SurfaceUp = TerrainIKData.AverageGroundNormal;
	const FVector ProjectedFwd = FVector::VectorPlaneProject(GetActorForwardVector(), SurfaceUp).GetSafeNormal();
	if (!ProjectedFwd.IsNearlyZero())
	{
		FRotator TargetRot = FRotationMatrix::MakeFromXZ(ProjectedFwd, SurfaceUp).Rotator();
		const float BankRollAngle = TurnAxis * (bIsDrifting ? 26.0f : 16.0f) * FMath::Clamp(FMath::Abs(CurrentForwardSpeed) / 900.0f, 0.0f, 1.0f);
		TargetRot.Roll += BankRollAngle;
		SetActorRotation(FMath::RInterpTo(GetActorRotation(), TargetRot, DeltaTime, 8.0f));
	}
}

void AStarWarsMountPawn::UpdateTerrainIKSamples()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector Extent = CollisionHull->GetScaledBoxExtent();
	const FVector FootOffsets[4] = {
		FVector(Extent.X * 0.65f, -Extent.Y * 0.7f, 20.0f),
		FVector(Extent.X * 0.65f,  Extent.Y * 0.7f, 20.0f),
		FVector(-Extent.X * 0.65f, -Extent.Y * 0.7f, 20.0f),
		FVector(-Extent.X * 0.65f,  Extent.Y * 0.7f, 20.0f)
	};

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(MountFootIK), false, this);
	if (CurrentRider.IsValid())
	{
		QueryParams.AddIgnoredActor(CurrentRider.Get());
	}

	FVector HitLocations[4];
	FVector SumNormals = FVector::ZeroVector;
	float MinClearance = FLT_MAX;
	int32 HitsCount = 0;

	for (int32 i = 0; i < 4; ++i)
	{
		const FVector Start = GetActorTransform().TransformPosition(FootOffsets[i]);
		const FVector End = Start - FVector::UpVector * (Extent.Z + 120.0f);
		FHitResult Hit;
		if (World->LineTraceSingleByChannel(Hit, Start, End, StarWarsConstants::MountGroundChannel, QueryParams))
		{
			HitLocations[i] = Hit.ImpactPoint;
			SumNormals += Hit.ImpactNormal;
			const float Clearance = FMath::Max(0.0f, Hit.Distance - (Extent.Z + 20.0f));
			MinClearance = FMath::Min(MinClearance, Clearance);
			++HitsCount;
		}
		else
		{
			HitLocations[i] = End;
		}
	}

	TerrainIKData.FrontLeftFootLocation = HitLocations[0];
	TerrainIKData.FrontRightFootLocation = HitLocations[1];
	TerrainIKData.RearLeftFootLocation = HitLocations[2];
	TerrainIKData.RearRightFootLocation = HitLocations[3];
	TerrainIKData.bIsGrounded = (HitsCount > 0);
	TerrainIKData.AverageGroundNormal = (HitsCount > 0) ? SumNormals.GetSafeNormal() : FVector::UpVector;
	TerrainIKData.GroundClearanceCm = (HitsCount > 0) ? MinClearance : 999.0f;
}

void AStarWarsMountPawn::MoveWithAntiPenetrationSweep(const FVector& DeltaMove)
{
	if (DeltaMove.IsNearlyZero())
	{
		return;
	}

	FHitResult Hit;
	AddActorWorldOffset(DeltaMove, true, &Hit, ETeleportType::None);

	if (Hit.bBlockingHit)
	{
		const float ImpactSpeed = FMath::Abs(FVector::DotProduct(Velocity, Hit.ImpactNormal));
		if (ImpactSpeed > 320.0f)
		{
			OnMountCollisionImpact.Broadcast(Hit, ImpactSpeed);
		}

		// Project remaining movement along the obstacle surface so mounts slide off canyon rocks/walls without clipping.
		const FVector Remaining = DeltaMove * (1.0f - Hit.Time);
		const FVector SlideDelta = FVector::VectorPlaneProject(Remaining, Hit.ImpactNormal);

		FHitResult SlideHit;
		AddActorWorldOffset(SlideDelta, true, &SlideHit, ETeleportType::None);

		// Dampen velocity component pushing into the wall and add gentle anti-penetration push-out.
		Velocity = FVector::VectorPlaneProject(Velocity, Hit.ImpactNormal) * 0.85f + Hit.ImpactNormal * 35.0f;
		CurrentForwardSpeed = FVector::DotProduct(Velocity, GetActorForwardVector());

		if (Hit.ImpactNormal.Z > 0.65f && VerticalVelocityZ < 0.0f)
		{
			VerticalVelocityZ = 0.0f;
			bIsGrounded = true;
		}
	}
}

void AStarWarsMountPawn::UpdateDynamicCamera(float DeltaTime)
{
	if (!CameraBoom || !FollowCamera)
	{
		return;
	}

	const float MaxRefSpeed = (MountKind == EMountKind::BiologicalCreature) ? CreatureGallopSpeed : SpeederBoostSpeed;
	const float SpeedAlpha = FMath::Clamp(FMath::Abs(CurrentForwardSpeed) / FMath::Max(1.0f, MaxRefSpeed), 0.0f, 1.0f);

	const float TargetArm = FMath::Lerp(BaseCameraArmLength, MaxSpeedCameraArmLength, SpeedAlpha);
	CameraBoom->TargetArmLength = FMath::FInterpTo(CameraBoom->TargetArmLength, TargetArm, DeltaTime, 4.5f);

	const float TargetFOV = bIsBoosting ? BoostCameraFOV : FMath::Lerp(BaseCameraFOV, BaseCameraFOV + 10.0f, SpeedAlpha);
	FollowCamera->SetFieldOfView(FMath::FInterpTo(FollowCamera->FieldOfView, TargetFOV, DeltaTime, 5.5f));
}

void AStarWarsMountPawn::HandleMoveInput(const FInputActionValue& Value)
{
	SetMoveInput(Value.Get<FVector2D>());
}

void AStarWarsMountPawn::HandleLookInput(const FInputActionValue& Value)
{
	const FVector2D LookAxis = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxis.X);
	AddControllerPitchInput(LookAxis.Y);
}

void AStarWarsMountPawn::HandleJumpOrBoostStarted(const FInputActionValue& Value)
{
	RequestJumpOrBoostStart();
}

void AStarWarsMountPawn::HandleJumpOrBoostCompleted(const FInputActionValue& Value)
{
	RequestBoostStop();
}

void AStarWarsMountPawn::HandleDodgeOrDriftStarted(const FInputActionValue& Value)
{
	RequestLateralDodgeOrDriftStart(CachedMoveInput.X);
}

void AStarWarsMountPawn::HandleDodgeOrDriftCompleted(const FInputActionValue& Value)
{
	RequestDriftStop();
}

void AStarWarsMountPawn::HandleDismountTriggered(const FInputActionValue& Value)
{
	RequestDismountFromRider();
}

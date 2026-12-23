// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "Mounts/MountRiderComponent.h"

#include "Components/CapsuleComponent.h"
#include "Engine/LocalPlayer.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "StarWarsUE59.h"

UMountRiderComponent::UMountRiderComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UMountRiderComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	AStarWarsMountPawn* Mount = ActiveMount.Get();
	if (!OwnerChar || !Mount)
	{
		return;
	}

	if (RiderState == EMountRiderState::Mounting)
	{
		TransitionElapsedSeconds += DeltaTime;
		const float Alpha = FMath::Clamp(TransitionElapsedSeconds / FMath::Max(0.05f, MountTransitionDurationSeconds), 0.0f, 1.0f);
		const float SmoothAlpha = FMath::SmoothStep(0.0f, 1.0f, Alpha);

		const FTransform SeatTransform = Mount->GetRiderSeatWorldTransform();
		FVector InterpLoc = FMath::Lerp(TransitionStartTransform.GetLocation(), SeatTransform.GetLocation(), SmoothAlpha);
		// Gentle arc upward during saddle leap.
		InterpLoc.Z += FMath::Sin(SmoothAlpha * PI) * 45.0f;
		const FQuat InterpRot = FQuat::Slerp(TransitionStartTransform.GetRotation(), SeatTransform.GetRotation(), SmoothAlpha);

		OwnerChar->SetActorLocationAndRotation(InterpLoc, InterpRot, false, nullptr, ETeleportType::TeleportPhysics);

		if (Alpha >= 1.0f)
		{
			FinishMounting();
		}
	}
	else if (RiderState == EMountRiderState::Dismounting)
	{
		TransitionElapsedSeconds += DeltaTime;
		const float Alpha = FMath::Clamp(TransitionElapsedSeconds / FMath::Max(0.05f, MountTransitionDurationSeconds * 0.85f), 0.0f, 1.0f);
		const float SmoothAlpha = FMath::SmoothStep(0.0f, 1.0f, Alpha);

		FVector InterpLoc = FMath::Lerp(TransitionStartTransform.GetLocation(), SafeDismountTargetLocation, SmoothAlpha);
		InterpLoc.Z += FMath::Sin(SmoothAlpha * PI) * 38.0f;
		OwnerChar->SetActorLocation(InterpLoc, false, nullptr, ETeleportType::TeleportPhysics);

		if (Alpha >= 1.0f)
		{
			FinishDismounting();
		}
	}
}

bool UMountRiderComponent::TryMountNearest()
{
	if (RiderState != EMountRiderState::Unmounted)
	{
		return false;
	}

	if (AStarWarsMountPawn* Candidate = FindNearestAvailableMount())
	{
		return MountTarget(Candidate);
	}
	return false;
}

bool UMountRiderComponent::MountTarget(AStarWarsMountPawn* TargetMount)
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar || !TargetMount || RiderState != EMountRiderState::Unmounted || TargetMount->IsOccupied())
	{
		return false;
	}

	ActiveMount = TargetMount;
	RiderState = EMountRiderState::Mounting;
	TransitionElapsedSeconds = 0.0f;
	TransitionStartTransform = OwnerChar->GetActorTransform();

	// Disable character movement & capsule collision against mount during transition.
	if (UCharacterMovementComponent* MoveComp = OwnerChar->GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}
	if (UCapsuleComponent* Capsule = OwnerChar->GetCapsuleComponent())
	{
		Capsule->IgnoreActorWhenMoving(TargetMount, true);
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	// Smoothly blend camera to the mount's dynamic SpringArm.
	if (APlayerController* PC = Cast<APlayerController>(OwnerChar->GetController()))
	{
		PC->SetViewTargetWithBlend(TargetMount, CameraBlendDurationSeconds, VTBlend_Cubic, 0.0f, true);
	}

	UE_LOG(LogStarWarsMounts, Log, TEXT("%s mounting %s."), *GetNameSafe(OwnerChar), *GetNameSafe(TargetMount));
	return true;
}

bool UMountRiderComponent::TryDismount()
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	AStarWarsMountPawn* Mount = ActiveMount.Get();
	if (!OwnerChar || !Mount || RiderState != EMountRiderState::Mounted)
	{
		return false;
	}

	FVector SafeLocation;
	if (!FindSafeDismountLocation(Mount, SafeLocation))
	{
		UE_LOG(LogStarWarsMounts, Warning, TEXT("Dismount blocked: no collision-free dismount point around %s."), *GetNameSafe(Mount));
		return false;
	}

	SafeDismountTargetLocation = SafeLocation;
	TransitionStartTransform = OwnerChar->GetActorTransform();
	TransitionElapsedSeconds = 0.0f;
	RiderState = EMountRiderState::Dismounting;

	// Detach from saddle and reclaim player control immediately for responsive camera blend back.
	OwnerChar->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

	if (APlayerController* PC = Cast<APlayerController>(Mount->GetController()))
	{
		ApplyMountInputContext(PC, Mount, false);
		PC->Possess(OwnerChar);
		PC->SetViewTargetWithBlend(OwnerChar, CameraBlendDurationSeconds, VTBlend_Cubic, 0.0f, true);
	}

	Mount->OnRiderDismounted();
	return true;
}

AStarWarsMountPawn* UMountRiderComponent::FindNearestAvailableMount() const
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World)
	{
		return nullptr;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(FindNearestMount), false, Owner);
	World->OverlapMultiByChannel(
		Overlaps,
		Owner->GetActorLocation(),
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(MountInteractionRadiusCm),
		Params);

	AStarWarsMountPawn* BestMount = nullptr;
	float BestDistSq = FLT_MAX;

	for (const FOverlapResult& Result : Overlaps)
	{
		AStarWarsMountPawn* Candidate = Cast<AStarWarsMountPawn>(Result.GetActor());
		if (!Candidate || Candidate->IsOccupied())
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(Owner->GetActorLocation(), Candidate->GetActorLocation());
		if (DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestMount = Candidate;
		}
	}

	return BestMount;
}

bool UMountRiderComponent::FindSafeDismountLocation(AStarWarsMountPawn* Mount, FVector& OutSafeLocation) const
{
	const ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	UWorld* World = GetWorld();
	if (!OwnerChar || !Mount || !World || !OwnerChar->GetCapsuleComponent())
	{
		return false;
	}

	const float CapsuleRadius = OwnerChar->GetCapsuleComponent()->GetScaledCapsuleRadius();
	const float CapsuleHalfHeight = OwnerChar->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	const FCollisionShape RiderShape = FCollisionShape::MakeCapsule(CapsuleRadius, CapsuleHalfHeight);

	const FVector MountLoc = Mount->GetActorLocation();
	const FVector Right = Mount->GetActorRightVector();
	const FVector Forward = Mount->GetActorForwardVector();

	// Candidate dismount positions: Left, Right, Rear, Front-Left, Above-Rear (prevents clipping into walls/rocks).
	const TArray<FVector> CandidateOffsets = {
		-Right * 145.0f + FVector(0.0f, 0.0f, 25.0f),
		 Right * 145.0f + FVector(0.0f, 0.0f, 25.0f),
		-Forward * 195.0f + FVector(0.0f, 0.0f, 25.0f),
		(Forward - Right).GetSafeNormal() * 165.0f + FVector(0.0f, 0.0f, 25.0f),
		-Forward * 120.0f + FVector(0.0f, 0.0f, 145.0f)
	};

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SafeDismountTest), false, OwnerChar);
	QueryParams.AddIgnoredActor(Mount);

	for (const FVector& Offset : CandidateOffsets)
	{
		const FVector CandidateStart = MountLoc + Offset;

		// Ensure line of sight from mount center to candidate (don't dismount through a solid wall).
		FHitResult WallCheck;
		if (World->LineTraceSingleByChannel(WallCheck, MountLoc + FVector(0.0f, 0.0f, 40.0f), CandidateStart, ECC_WorldStatic, QueryParams))
		{
			continue;
		}

		// Snap vertically onto walkable ground beneath candidate.
		FHitResult GroundHit;
		FVector FinalLoc = CandidateStart;
		if (World->LineTraceSingleByChannel(GroundHit, CandidateStart + FVector(0.0f, 0.0f, 60.0f), CandidateStart - FVector(0.0f, 0.0f, 350.0f), ECC_WorldStatic, QueryParams))
		{
			FinalLoc = GroundHit.ImpactPoint + FVector(0.0f, 0.0f, CapsuleHalfHeight + 4.0f);
		}

		// Final anti-penetration overlap test with full rider capsule.
		if (!World->OverlapBlockingTestByChannel(FinalLoc, FQuat::Identity, ECC_Pawn, RiderShape, QueryParams))
		{
			OutSafeLocation = FinalLoc;
			return true;
		}
	}

	return false;
}

void UMountRiderComponent::FinishMounting()
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	AStarWarsMountPawn* Mount = ActiveMount.Get();
	if (!OwnerChar || !Mount)
	{
		RiderState = EMountRiderState::Unmounted;
		return;
	}

	if (Mount->GetMountMesh() && Mount->GetMountMesh()->DoesSocketExist(Mount->RiderSeatSocketName))
	{
		OwnerChar->AttachToComponent(Mount->GetMountMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, Mount->RiderSeatSocketName);
	}
	else
	{
		OwnerChar->AttachToActor(Mount, FAttachmentTransformRules::KeepWorldTransform);
	}

	RiderState = EMountRiderState::Mounted;
	Mount->OnRiderMounted(OwnerChar);

	if (APlayerController* PC = Cast<APlayerController>(OwnerChar->GetController()))
	{
		PC->Possess(Mount);
		ApplyMountInputContext(PC, Mount, true);
	}

	OnMountedStateChanged.Broadcast(true, Mount);
}

void UMountRiderComponent::FinishDismounting()
{
	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	AStarWarsMountPawn* Mount = ActiveMount.Get();

	if (OwnerChar)
	{
		if (UCapsuleComponent* Capsule = OwnerChar->GetCapsuleComponent())
		{
			Capsule->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
			if (Mount)
			{
				Capsule->IgnoreActorWhenMoving(Mount, false);
			}
		}
		if (UCharacterMovementComponent* MoveComp = OwnerChar->GetCharacterMovement())
		{
			MoveComp->SetMovementMode(MOVE_Walking);
		}
	}

	RiderState = EMountRiderState::Unmounted;
	ActiveMount.Reset();
	OnMountedStateChanged.Broadcast(false, Mount);
}

void UMountRiderComponent::ApplyMountInputContext(APlayerController* PC, AStarWarsMountPawn* Mount, bool bEnable)
{
	if (!PC || !Mount || !Mount->MountInputMappingContext)
	{
		return;
	}

	if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (bEnable)
			{
				InputSubsystem->AddMappingContext(Mount->MountInputMappingContext, MountInputMappingPriority);
			}
			else
			{
				InputSubsystem->RemoveMappingContext(Mount->MountInputMappingContext);
			}
		}
	}
}

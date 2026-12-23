#include "Animation/AnimNotifyState_SaberTrace.h"

#include "Components/MeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

UAnimNotifyState_SaberTrace::UAnimNotifyState_SaberTrace()
{
#if WITH_EDITORONLY_DATA
	NotifyColor = FColor(0, 195, 255, 255);
#endif
}

FString UAnimNotifyState_SaberTrace::GetNotifyName_Implementation() const
{
	return FString::Printf(TEXT("SaberTrace [%s]"), *AttackTag.ToString());
}

void UAnimNotifyState_SaberTrace::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!MeshComp)
	{
		return;
	}

	CleanupStaleStates();

	FSaberTraceRuntimeState& State = ActiveTraces.FindOrAdd(MeshComp);
	State.AlreadyHitActors.Reset();
	State.ResolvedBladeMesh = ResolveBladeMesh(MeshComp);
	State.bHasValidPreviousSample = SampleBladeEndpoints(State.ResolvedBladeMesh.Get(), State.PreviousBaseLocation, State.PreviousTipLocation);

	// Notify receiver interfaces on Owner and its Components that a swing trace window started
	if (AActor* OwnerActor = MeshComp->GetOwner())
	{
		if (OwnerActor->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
		{
			ISaberTraceReceiverInterface::Execute_OnSaberTraceWindowBegin(OwnerActor, AttackTag, DamageMultiplier);
		}

		TInlineComponentArray<UActorComponent*> Components;
		OwnerActor->GetComponents(Components);
		for (UActorComponent* Comp : Components)
		{
			if (Comp && Comp->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
			{
				ISaberTraceReceiverInterface::Execute_OnSaberTraceWindowBegin(Comp, AttackTag, DamageMultiplier);
			}
		}
	}
}

void UAnimNotifyState_SaberTrace::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!MeshComp || FrameDeltaTime <= KINDA_SMALL_NUMBER)
	{
		return;
	}

	UWorld* World = MeshComp->GetWorld();
	AActor* OwnerActor = MeshComp->GetOwner();
	if (!World || !OwnerActor)
	{
		return;
	}

	FSaberTraceRuntimeState* StatePtr = ActiveTraces.Find(MeshComp);
	if (!StatePtr)
	{
		return;
	}

	UMeshComponent* BladeMesh = StatePtr->ResolvedBladeMesh.Get();
	if (!BladeMesh)
	{
		BladeMesh = ResolveBladeMesh(MeshComp);
		StatePtr->ResolvedBladeMesh = BladeMesh;
	}

	FVector CurrentBase = FVector::ZeroVector;
	FVector CurrentTip = FVector::ZeroVector;
	if (!SampleBladeEndpoints(BladeMesh, CurrentBase, CurrentTip))
	{
		return;
	}

	if (!StatePtr->bHasValidPreviousSample)
	{
		StatePtr->PreviousBaseLocation = CurrentBase;
		StatePtr->PreviousTipLocation = CurrentTip;
		StatePtr->bHasValidPreviousSample = true;
		return;
	}

	const FVector PrevBase = StatePtr->PreviousBaseLocation;
	const FVector PrevTip = StatePtr->PreviousTipLocation;

	const float TipTravelDist = FVector::Dist(PrevTip, CurrentTip);
	const float BaseTravelDist = FVector::Dist(PrevBase, CurrentBase);
	const float MaxTravelDist = FMath::Max(TipTravelDist, BaseTravelDist);

	// Adaptive sub-stepping guarantees anti-tunneling precision at 30, 60, and 120 FPS
	const int32 DesiredSubSteps = FMath::CeilToInt(MaxTravelDist / FMath::Max(MaxTipStepDistanceCm, 1.0f));
	const int32 NumSubSteps = FMath::Clamp(DesiredSubSteps, MinSubSteps, MaxSubSteps);

	const FVector BladeVelocity = (CurrentTip - PrevTip) / FrameDeltaTime;

	for (int32 StepIndex = 1; StepIndex <= NumSubSteps; ++StepIndex)
	{
		const float Alpha = static_cast<float>(StepIndex) / static_cast<float>(NumSubSteps);
		const FVector SubBase = FMath::Lerp(PrevBase, CurrentBase, Alpha);
		const FVector SubTip = FMath::Lerp(PrevTip, CurrentTip, Alpha);

		// 1. Combat collision sweep (enemies, shields, destructibles)
		ExecuteSubStepSweep(World, MeshComp, OwnerActor, *StatePtr, SubBase, SubTip, BladeVelocity, CombatTraceChannel, false);

		// 2. Environment scorch & sparks sweep (walls, floors, metallic props)
		if (bEnableEnvironmentScorchTrace)
		{
			ExecuteSubStepSweep(World, MeshComp, OwnerActor, *StatePtr, SubBase, SubTip, BladeVelocity, EnvironmentTraceChannel, true);
		}
	}

	StatePtr->PreviousBaseLocation = CurrentBase;
	StatePtr->PreviousTipLocation = CurrentTip;
}

void UAnimNotifyState_SaberTrace::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);

	if (MeshComp)
	{
		if (AActor* OwnerActor = MeshComp->GetOwner())
		{
			if (OwnerActor->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
			{
				ISaberTraceReceiverInterface::Execute_OnSaberTraceWindowEnd(OwnerActor, AttackTag);
			}

			TInlineComponentArray<UActorComponent*> Components;
			OwnerActor->GetComponents(Components);
			for (UActorComponent* Comp : Components)
			{
				if (Comp && Comp->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
				{
					ISaberTraceReceiverInterface::Execute_OnSaberTraceWindowEnd(Comp, AttackTag);
				}
			}
		}

		ActiveTraces.Remove(MeshComp);
	}

	CleanupStaleStates();
}

UMeshComponent* UAnimNotifyState_SaberTrace::ResolveBladeMesh(USkeletalMeshComponent* CharacterMesh) const
{
	if (!CharacterMesh)
	{
		return nullptr;
	}

	if (AActor* OwnerActor = CharacterMesh->GetOwner())
	{
		TInlineComponentArray<UMeshComponent*> MeshComponents;
		OwnerActor->GetComponents(MeshComponents);

		// First pass: explicit tag match (e.g. "ActiveLightsaber")
		if (!WeaponMeshComponentTag.IsNone())
		{
			for (UMeshComponent* Mesh : MeshComponents)
			{
				if (Mesh && Mesh->ComponentHasTag(WeaponMeshComponentTag)
					&& Mesh->DoesSocketExist(BaseSocketName)
					&& Mesh->DoesSocketExist(TipSocketName))
				{
					return Mesh;
				}
			}
		}

		// Second pass: any attached mesh component exposing both blade sockets
		for (UMeshComponent* Mesh : MeshComponents)
		{
			if (Mesh && Mesh != CharacterMesh
				&& Mesh->DoesSocketExist(BaseSocketName)
				&& Mesh->DoesSocketExist(TipSocketName))
			{
				return Mesh;
			}
		}
	}

	// Fallback: sockets authored directly on the character's skeletal mesh
	if (CharacterMesh->DoesSocketExist(BaseSocketName) && CharacterMesh->DoesSocketExist(TipSocketName))
	{
		return CharacterMesh;
	}

	return nullptr;
}

bool UAnimNotifyState_SaberTrace::SampleBladeEndpoints(const UMeshComponent* BladeMesh, FVector& OutBase, FVector& OutTip) const
{
	if (!BladeMesh)
	{
		return false;
	}

	OutBase = BladeMesh->GetSocketLocation(BaseSocketName);
	OutTip = BladeMesh->GetSocketLocation(TipSocketName);
	return !OutBase.Equals(OutTip, KINDA_SMALL_NUMBER);
}

void UAnimNotifyState_SaberTrace::ExecuteSubStepSweep(
	UWorld* World,
	USkeletalMeshComponent* CharacterMesh,
	AActor* OwnerActor,
	FSaberTraceRuntimeState& State,
	const FVector& SubBase,
	const FVector& SubTip,
	const FVector& BladeVelocity,
	ECollisionChannel Channel,
	bool bIsEnvironmentPass) const
{
	const FVector BladeDelta = SubTip - SubBase;
	const FVector BladeDir = BladeDelta.GetSafeNormal();
	const FQuat BladeQuat = FRotationMatrix::MakeFromZ(BladeDir).ToQuat();

	const FCollisionShape Shape = (TraceShape == ESaberTraceShape::Box)
		? FCollisionShape::MakeBox(BoxHalfExtent)
		: FCollisionShape::MakeSphere(TraceRadius);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(JediSaberSubStepTrace), false, OwnerActor);
	QueryParams.bReturnPhysicalMaterial = true;

	// Ignore owner and all attached weapon/mount child actors
	TArray<AActor*> AttachedActors;
	OwnerActor->GetAttachedActors(AttachedActors, true, true);
	QueryParams.AddIgnoredActors(AttachedActors);

	TArray<FHitResult> HitResults;
	const bool bHit = World->SweepMultiByChannel(HitResults, SubBase, SubTip, BladeQuat, Channel, Shape, QueryParams);

#if ENABLE_DRAW_DEBUG
	if (bDrawDebugTraces)
	{
		const FColor DebugColor = bHit ? (bIsEnvironmentPass ? FColor::Orange : FColor::Red) : FColor::Cyan;
		DrawDebugLine(World, SubBase, SubTip, DebugColor, false, 0.12f, 0, 1.5f);
	}
#endif

	if (!bHit)
	{
		return;
	}

	for (const FHitResult& Hit : HitResults)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActor || HitActor == OwnerActor)
		{
			continue;
		}

		// Combat hits are deduplicated per swing unless multi-hit is explicitly enabled
		if (!bIsEnvironmentPass && !bAllowMultiHitPerSwing)
		{
			if (State.AlreadyHitActors.Contains(HitActor))
			{
				continue;
			}
			State.AlreadyHitActors.Add(HitActor);
		}

		FSaberTraceHitPayload Payload;
		Payload.HitResult = Hit;
		Payload.BladeVelocity = BladeVelocity;
		Payload.BladeDirection = BladeDir;
		Payload.AttackTag = AttackTag;
		Payload.DamageMultiplier = DamageMultiplier;
		Payload.bIsEnvironmentHit = bIsEnvironmentPass;

		DispatchHitPayload(CharacterMesh, OwnerActor, Payload);

		// For environment scorch pass, one contact per sub-step is sufficient to avoid decal spam
		if (bIsEnvironmentPass)
		{
			break;
		}
	}
}

void UAnimNotifyState_SaberTrace::DispatchHitPayload(USkeletalMeshComponent* CharacterMesh, AActor* OwnerActor, const FSaberTraceHitPayload& Payload) const
{
	// 1. Dispatch via ISaberTraceReceiverInterface on Owner and its Components (Combat / VFX / Audio)
	if (OwnerActor)
	{
		if (OwnerActor->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
		{
			ISaberTraceReceiverInterface::Execute_OnSaberTraceHitDetected(OwnerActor, Payload);
		}

		TInlineComponentArray<UActorComponent*> Components;
		OwnerActor->GetComponents(Components);
		for (UActorComponent* Comp : Components)
		{
			if (Comp && Comp->GetClass()->ImplementsInterface(USaberTraceReceiverInterface::StaticClass()))
			{
				ISaberTraceReceiverInterface::Execute_OnSaberTraceHitDetected(Comp, Payload);
			}
		}
	}

	// 2. Dispatch via UJediAnimInstance delegates for Blueprint / loose-coupled listeners
	if (UJediAnimInstance* JediAnimInst = Cast<UJediAnimInstance>(CharacterMesh->GetAnimInstance()))
	{
		JediAnimInst->NotifySaberTraceHit(Payload);
	}
}

void UAnimNotifyState_SaberTrace::CleanupStaleStates()
{
	for (auto It = ActiveTraces.CreateIterator(); It; ++It)
	{
		if (!It.Key().IsValid())
		{
			It.RemoveCurrent();
		}
	}
}

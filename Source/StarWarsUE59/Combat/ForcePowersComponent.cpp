// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "Combat/ForcePowersComponent.h"

#include "AI/StarWarsEnemyBase.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "StarWarsUE59.h"

UForcePowersComponent::UForcePowersComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	// Force Push & Slow available early; Pull & Slam unlockable via progression or chapter loadout.
	UnlockedPowers.Add(EForcePowerType::ForcePush);
	UnlockedPowers.Add(EForcePowerType::ForcePull);
	UnlockedPowers.Add(EForcePowerType::ForceSlow);
	UnlockedPowers.Add(EForcePowerType::ForceSlam);
}

void UForcePowersComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentForce = MaxForce;
	OnForceChanged.Broadcast(CurrentForce, MaxForce);
}

void UForcePowersComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RestoreAllSlowTargets();
	Super::EndPlay(EndPlayReason);
}

void UForcePowersComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TimeSinceLastForceUse += DeltaTime;
	if (TimeSinceLastForceUse >= RegenDelayAfterUseSeconds && CurrentForce < MaxForce)
	{
		CurrentForce = FMath::Min(MaxForce, CurrentForce + PassiveRegenPerSecond * DeltaTime);
		OnForceChanged.Broadcast(CurrentForce, MaxForce);
	}

	UpdateActiveSlowTargets(DeltaTime);
}

bool UForcePowersComponent::ExecuteForcePush()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World || !IsForcePowerUnlocked(EForcePowerType::ForcePush) || IsPowerOnCooldown(EForcePowerType::ForcePush))
	{
		return false;
	}

	if (!ConsumeForce(PushForceCost, EForcePowerType::ForcePush))
	{
		return false;
	}

	const FVector Origin = Owner->GetActorLocation();
	const FVector Forward = Owner->GetActorForwardVector().GetSafeNormal();
	const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(PushConeHalfAngleDeg));

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ForcePushOverlap), false, Owner);
	World->OverlapMultiByChannel(
		Overlaps,
		Origin + Forward * (PushRangeCm * 0.5f),
		FQuat::Identity,
		ECC_WorldDynamic,
		FCollisionShape::MakeSphere(PushRangeCm * 0.65f),
		QueryParams);

	TSet<AActor*> AffectedActors;
	const float ScaledImpulse = PushImpulseStrength * SkillStrengthMultiplier;

	for (const FOverlapResult& Result : Overlaps)
	{
		AActor* Target = Result.GetActor();
		if (!Target || Target == Owner || AffectedActors.Contains(Target))
		{
			continue;
		}

		const FVector ToTarget = Target->GetActorLocation() - Origin;
		const float Dist = ToTarget.Size();
		if (Dist > PushRangeCm || Dist < KINDA_SMALL_NUMBER)
		{
			continue;
		}

		const FVector DirToTarget = ToTarget / Dist;
		if (FVector::DotProduct(Forward, DirToTarget) < CosHalfAngle)
		{
			continue;
		}

		AffectedActors.Add(Target);
		const float Falloff = FMath::Clamp(1.0f - (Dist / PushRangeCm) * 0.45f, 0.35f, 1.0f);
		const FVector LaunchVec = (DirToTarget * 0.88f + FVector::UpVector * 0.32f).GetSafeNormal() * ScaledImpulse * Falloff;

		if (ACharacter* TargetChar = Cast<ACharacter>(Target))
		{
			TargetChar->LaunchCharacter(LaunchVec, true, true);
			if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(TargetChar))
			{
				Enemy->ApplyPostureDamage(PushPostureDamage * SkillStrengthMultiplier, Owner, false);
			}
		}
		else if (UPrimitiveComponent* Prim = Result.GetComponent())
		{
			if (Prim->IsSimulatingPhysics())
			{
				Prim->AddImpulse(LaunchVec * Prim->GetMass(), NAME_None, false);
				Prim->AddRadialImpulse(Origin, PushRangeCm, ScaledImpulse * 0.5f, RIF_Linear, true);
			}
		}
	}

	StartCooldown(EForcePowerType::ForcePush, PushCooldownSeconds);
	SpawnForceDistortionFX(Origin + Forward * 80.0f, Forward.Rotation(), 1.2f);
	OnForcePowerExecuted.Broadcast(EForcePowerType::ForcePush, Origin, Forward, PushRangeCm, SkillStrengthMultiplier);

	UE_LOG(LogStarWarsForce, Verbose, TEXT("Force Push affected %d actors."), AffectedActors.Num());
	return true;
}

bool UForcePowersComponent::ExecuteForcePull(AActor* PreferredTarget)
{
	AActor* Owner = GetOwner();
	if (!Owner || !IsForcePowerUnlocked(EForcePowerType::ForcePull) || IsPowerOnCooldown(EForcePowerType::ForcePull))
	{
		return false;
	}

	const FVector Origin = Owner->GetActorLocation();
	const FVector Forward = Owner->GetActorForwardVector().GetSafeNormal();
	AActor* Target = PreferredTarget ? PreferredTarget : FindBestPullTarget(Origin, Forward);
	if (!Target)
	{
		return false;
	}

	if (!ConsumeForce(PullForceCost, EForcePowerType::ForcePull))
	{
		return false;
	}

	const FVector HoldDestination = Origin + Forward * 185.0f + FVector(0.0f, 0.0f, 35.0f);
	const FVector PullDir = (HoldDestination - Target->GetActorLocation()).GetSafeNormal();
	const float ScaledImpulse = PullImpulseStrength * SkillStrengthMultiplier;

	if (ACharacter* TargetChar = Cast<ACharacter>(Target))
	{
		TargetChar->LaunchCharacter((PullDir + FVector(0.0f, 0.0f, 0.22f)).GetSafeNormal() * ScaledImpulse, true, true);
		if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(TargetChar))
		{
			Enemy->ApplyPostureDamage(40.0f * SkillStrengthMultiplier, Owner, false);
		}
	}
	else if (UPrimitiveComponent* RootPrim = Cast<UPrimitiveComponent>(Target->GetRootComponent()))
	{
		if (RootPrim->IsSimulatingPhysics())
		{
			RootPrim->AddImpulse((PullDir + FVector(0.0f, 0.0f, 0.25f)).GetSafeNormal() * ScaledImpulse * RootPrim->GetMass(), NAME_None, false);
		}
	}

	StartCooldown(EForcePowerType::ForcePull, PullCooldownSeconds);
	SpawnForceDistortionFX(Target->GetActorLocation(), (-PullDir).Rotation(), 1.0f);
	OnForcePowerExecuted.Broadcast(EForcePowerType::ForcePull, Target->GetActorLocation(), PullDir, PullRangeCm, SkillStrengthMultiplier);
	return true;
}

bool UForcePowersComponent::ExecuteForceSlow()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World || !IsForcePowerUnlocked(EForcePowerType::ForceSlow) || IsPowerOnCooldown(EForcePowerType::ForceSlow))
	{
		return false;
	}

	if (!ConsumeForce(SlowForceCost, EForcePowerType::ForceSlow))
	{
		return false;
	}

	const FVector Origin = Owner->GetActorLocation();
	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ForceSlowOverlap), false, Owner);
	World->OverlapMultiByChannel(
		Overlaps,
		Origin,
		FQuat::Identity,
		ECC_Pawn,
		FCollisionShape::MakeSphere(SlowRadiusCm),
		QueryParams);

	TSet<AActor*> Affected;
	const float EffectiveDuration = SlowDurationSeconds * SkillStrengthMultiplier;

	for (const FOverlapResult& Result : Overlaps)
	{
		AActor* Target = Result.GetActor();
		if (!Target || Target == Owner || Affected.Contains(Target))
		{
			continue;
		}
		Affected.Add(Target);

		FActiveForceSlowTarget* Existing = ActiveSlowTargets.FindByPredicate([Target](const FActiveForceSlowTarget& Item)
		{
			return Item.TargetActor.Get() == Target;
		});

		if (Existing)
		{
			Existing->RemainingSeconds = EffectiveDuration;
		}
		else
		{
			FActiveForceSlowTarget NewEntry;
			NewEntry.TargetActor = Target;
			NewEntry.OriginalTimeDilation = Target->CustomTimeDilation;
			NewEntry.RemainingSeconds = EffectiveDuration;
			ActiveSlowTargets.Add(NewEntry);
		}

		Target->CustomTimeDilation = SlowTimeDilation;
		if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(Target))
		{
			Enemy->SetForceStasisActive(true);
		}
	}

	StartCooldown(EForcePowerType::ForceSlow, SlowCooldownSeconds);
	SpawnForceDistortionFX(Origin, Owner->GetActorRotation(), 2.0f);
	OnForcePowerExecuted.Broadcast(EForcePowerType::ForceSlow, Origin, Owner->GetActorForwardVector(), SlowRadiusCm, EffectiveDuration);
	return true;
}

bool UForcePowersComponent::ExecuteForceSlam()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World || !IsForcePowerUnlocked(EForcePowerType::ForceSlam) || IsPowerOnCooldown(EForcePowerType::ForceSlam))
	{
		return false;
	}

	if (!ConsumeForce(SlamForceCost, EForcePowerType::ForceSlam))
	{
		return false;
	}

	const FVector Origin = Owner->GetActorLocation();
	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ForceSlamOverlap), false, Owner);
	World->OverlapMultiByChannel(
		Overlaps,
		Origin,
		FQuat::Identity,
		ECC_WorldDynamic,
		FCollisionShape::MakeSphere(SlamRadiusCm),
		QueryParams);

	TSet<AActor*> Affected;
	const float ScaledDamage = SlamHealthDamage * SkillStrengthMultiplier;
	const float ScaledPosture = SlamPostureDamage * SkillStrengthMultiplier;

	for (const FOverlapResult& Result : Overlaps)
	{
		AActor* Target = Result.GetActor();
		if (!Target || Target == Owner || Affected.Contains(Target))
		{
			continue;
		}
		Affected.Add(Target);

		if (ACharacter* TargetChar = Cast<ACharacter>(Target))
		{
			TargetChar->LaunchCharacter(FVector(0.0f, 0.0f, -SlamDownwardImpulse * SkillStrengthMultiplier), false, true);

			if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(TargetChar))
			{
				Enemy->ReceiveLightsaberHit(ScaledDamage, ScaledPosture, TargetChar->GetActorLocation(), FVector::DownVector, Owner);
			}
			else
			{
				UGameplayStatics::ApplyDamage(TargetChar, ScaledDamage, Owner->GetInstigatorController(), Owner, nullptr);
			}
		}
		else if (UPrimitiveComponent* Prim = Result.GetComponent())
		{
			if (Prim->IsSimulatingPhysics())
			{
				Prim->AddImpulse(FVector(0.0f, 0.0f, -SlamDownwardImpulse) * Prim->GetMass(), NAME_None, false);
				Prim->AddRadialImpulse(Origin, SlamRadiusCm, SlamDownwardImpulse * 0.45f, RIF_Linear, true);
			}
		}
	}

	StartCooldown(EForcePowerType::ForceSlam, SlamCooldownSeconds);
	SpawnForceDistortionFX(Origin, FRotator::ZeroRotator, 2.35f);
	OnForcePowerExecuted.Broadcast(EForcePowerType::ForceSlam, Origin, FVector::DownVector, SlamRadiusCm, SkillStrengthMultiplier);
	return true;
}

bool UForcePowersComponent::ConsumeForce(float Amount, EForcePowerType PowerType)
{
	if (CurrentForce < Amount)
	{
		OnForceDepleted.Broadcast(PowerType);
		return false;
	}

	CurrentForce = FMath::Max(0.0f, CurrentForce - Amount);
	TimeSinceLastForceUse = 0.0f;
	OnForceChanged.Broadcast(CurrentForce, MaxForce);
	return true;
}

void UForcePowersComponent::RestoreForceFromMeleeHit(float Amount)
{
	if (Amount <= 0.0f)
	{
		return;
	}

	CurrentForce = FMath::Min(MaxForce, CurrentForce + Amount);
	OnForceChanged.Broadcast(CurrentForce, MaxForce);
}

void UForcePowersComponent::UnlockForcePower(EForcePowerType PowerType)
{
	UnlockedPowers.Add(PowerType);
}

bool UForcePowersComponent::IsForcePowerUnlocked(EForcePowerType PowerType) const
{
	return UnlockedPowers.Contains(PowerType);
}

void UForcePowersComponent::ApplySkillModifiers(float BonusMaxForce, float BonusPowerStrengthMultiplier, float CooldownReductionMultiplier)
{
	MaxForce = FMath::Max(50.0f, 100.0f + BonusMaxForce);
	CurrentForce = FMath::Min(CurrentForce, MaxForce);
	SkillStrengthMultiplier = FMath::Max(1.0f, BonusPowerStrengthMultiplier);
	SkillCooldownMultiplier = FMath::Clamp(CooldownReductionMultiplier, 0.4f, 1.0f);
	OnForceChanged.Broadcast(CurrentForce, MaxForce);
}

bool UForcePowersComponent::IsPowerOnCooldown(EForcePowerType PowerType) const
{
	const UWorld* World = GetWorld();
	const double* EndTime = CooldownEndTimes.Find(PowerType);
	return World && EndTime && World->GetTimeSeconds() < *EndTime;
}

void UForcePowersComponent::UpdateActiveSlowTargets(float DeltaTime)
{
	for (int32 Index = ActiveSlowTargets.Num() - 1; Index >= 0; --Index)
	{
		FActiveForceSlowTarget& Entry = ActiveSlowTargets[Index];
		Entry.RemainingSeconds -= DeltaTime;

		if (!Entry.TargetActor.IsValid())
		{
			ActiveSlowTargets.RemoveAtSwap(Index);
			continue;
		}

		if (Entry.RemainingSeconds <= 0.0f)
		{
			AActor* Target = Entry.TargetActor.Get();
			Target->CustomTimeDilation = Entry.OriginalTimeDilation;
			if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(Target))
			{
				Enemy->SetForceStasisActive(false);
			}
			ActiveSlowTargets.RemoveAtSwap(Index);
		}
	}
}

void UForcePowersComponent::RestoreAllSlowTargets()
{
	for (const FActiveForceSlowTarget& Entry : ActiveSlowTargets)
	{
		if (AActor* Target = Entry.TargetActor.Get())
		{
			Target->CustomTimeDilation = Entry.OriginalTimeDilation;
			if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(Target))
			{
				Enemy->SetForceStasisActive(false);
			}
		}
	}
	ActiveSlowTargets.Reset();
}

void UForcePowersComponent::SpawnForceDistortionFX(const FVector& Origin, const FRotator& Rotation, float Scale) const
{
	if (ForceDistortionNiagaraSystem && GetWorld())
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ForceDistortionNiagaraSystem, Origin, Rotation, FVector(Scale));
	}
}

void UForcePowersComponent::StartCooldown(EForcePowerType PowerType, float BaseDuration)
{
	if (const UWorld* World = GetWorld())
	{
		CooldownEndTimes.Add(PowerType, World->GetTimeSeconds() + static_cast<double>(BaseDuration * SkillCooldownMultiplier));
	}
}

AActor* UForcePowersComponent::FindBestPullTarget(const FVector& Origin, const FVector& Forward) const
{
	UWorld* World = GetWorld();
	AActor* Owner = GetOwner();
	if (!World || !Owner)
	{
		return nullptr;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ForcePullFindTarget), false, Owner);
	World->OverlapMultiByChannel(
		Overlaps,
		Origin + Forward * (PullRangeCm * 0.5f),
		FQuat::Identity,
		ECC_WorldDynamic,
		FCollisionShape::MakeSphere(PullRangeCm * 0.6f),
		QueryParams);

	const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(PullConeHalfAngleDeg));
	AActor* BestTarget = nullptr;
	float BestScore = -FLT_MAX;

	for (const FOverlapResult& Result : Overlaps)
	{
		AActor* Candidate = Result.GetActor();
		if (!Candidate || Candidate == Owner)
		{
			continue;
		}

		const bool bIsEnemy = Candidate->IsA<AStarWarsEnemyBase>();
		const UPrimitiveComponent* Prim = Result.GetComponent();
		const bool bIsMovablePhysics = Prim && Prim->IsSimulatingPhysics();
		if (!bIsEnemy && !bIsMovablePhysics)
		{
			continue;
		}

		const FVector ToCandidate = Candidate->GetActorLocation() - Origin;
		const float Dist = ToCandidate.Size();
		if (Dist > PullRangeCm || Dist < 120.0f)
		{
			continue;
		}

		const float Alignment = FVector::DotProduct(Forward, ToCandidate / Dist);
		if (Alignment < CosHalfAngle)
		{
			continue;
		}

		const float Score = (Alignment * 1000.0f) - (Dist * 0.25f) + (bIsEnemy ? 250.0f : 0.0f);
		if (Score > BestScore)
		{
			BestScore = Score;
			BestTarget = Candidate;
		}
	}

	return BestTarget;
}

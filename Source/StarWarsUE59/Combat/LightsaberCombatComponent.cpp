// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "Combat/LightsaberCombatComponent.h"

#include "AI/StarWarsEnemyBase.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimMontage.h"
#include "Combat/ForcePowersComponent.h"
#include "Components/DecalComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "NiagaraFunctionLibrary.h"
#include "StarWarsUE59.h"
#include "TimerManager.h"

ULightsaberCombatComponent::ULightsaberCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;

	InitializeDefaultWindowsAndStances();
}

void ULightsaberCombatComponent::InitializeDefaultWindowsAndStances()
{
	UnlockedStances.Add(ELightsaberStance::Single);

	// 4-hit light combo calibrated in milliseconds (60 FPS reference: 1 frame = 16.67ms).
	LightComboWindows.Reset();

	FCombatFrameWindow Hit1;
	Hit1.StartupMs = 117.0f;		// 7 frames
	Hit1.ActiveMs = 150.0f;			// 9 frames
	Hit1.RecoveryMs = 200.0f;		// 12 frames
	Hit1.ComboCancelStartMs = 217.0f;
	Hit1.BaseHealthDamage = 26.0f;
	Hit1.BasePostureDamage = 20.0f;
	LightComboWindows.Add(Hit1);

	FCombatFrameWindow Hit2;
	Hit2.StartupMs = 100.0f;		// 6 frames
	Hit2.ActiveMs = 150.0f;			// 9 frames
	Hit2.RecoveryMs = 200.0f;		// 12 frames
	Hit2.ComboCancelStartMs = 200.0f;
	Hit2.BaseHealthDamage = 28.0f;
	Hit2.BasePostureDamage = 22.0f;
	LightComboWindows.Add(Hit2);

	FCombatFrameWindow Hit3;
	Hit3.StartupMs = 133.0f;		// 8 frames
	Hit3.ActiveMs = 167.0f;			// 10 frames
	Hit3.RecoveryMs = 233.0f;		// 14 frames
	Hit3.ComboCancelStartMs = 250.0f;
	Hit3.BaseHealthDamage = 34.0f;
	Hit3.BasePostureDamage = 28.0f;
	LightComboWindows.Add(Hit3);

	FCombatFrameWindow Hit4Finisher;
	Hit4Finisher.StartupMs = 167.0f;	// 10 frames
	Hit4Finisher.ActiveMs = 200.0f;		// 12 frames
	Hit4Finisher.RecoveryMs = 300.0f;	// 18 frames
	Hit4Finisher.ComboCancelStartMs = 367.0f;
	Hit4Finisher.BaseHealthDamage = 48.0f;
	Hit4Finisher.BasePostureDamage = 42.0f;
	LightComboWindows.Add(Hit4Finisher);

	// Heavy attack window.
	HeavyAttackWindow.StartupMs = 267.0f;	// 16 frames
	HeavyAttackWindow.ActiveMs = 200.0f;	// 12 frames
	HeavyAttackWindow.RecoveryMs = 367.0f;	// 22 frames
	HeavyAttackWindow.ComboCancelStartMs = 500.0f;
	HeavyAttackWindow.BaseHealthDamage = 65.0f;
	HeavyAttackWindow.BasePostureDamage = 68.0f;

	// Parry counter window.
	ParryCounterWindow.StartupMs = 83.0f;	// 5 frames
	ParryCounterWindow.ActiveMs = 183.0f;	// 11 frames
	ParryCounterWindow.RecoveryMs = 250.0f;	// 15 frames
	ParryCounterWindow.ComboCancelStartMs = 300.0f;
	ParryCounterWindow.BaseHealthDamage = 85.0f;
	ParryCounterWindow.BasePostureDamage = 100.0f;

	// Default stance profiles.
	auto AddProfile = [this](ELightsaberStance Stance, float Speed, float HealthMult, float PostureMult, float BlockDrain, float Radius)
	{
		FSaberStanceProfile Profile;
		Profile.Stance = Stance;
		Profile.AttackSpeedMultiplier = Speed;
		Profile.HealthDamageMultiplier = HealthMult;
		Profile.PostureDamageMultiplier = PostureMult;
		Profile.BlockPostureDrainMultiplier = BlockDrain;
		Profile.BladeSweepRadius = Radius;
		StanceProfiles.Add(Stance, Profile);
	};

	AddProfile(ELightsaberStance::Single, 1.0f, 1.0f, 1.0f, 1.0f, 11.0f);
	AddProfile(ELightsaberStance::DoubleBladed, 1.15f, 0.85f, 0.95f, 0.78f, 15.0f);
	AddProfile(ELightsaberStance::DualWield, 1.28f, 0.92f, 0.85f, 1.15f, 12.5f);
	AddProfile(ELightsaberStance::Crossguard, 0.78f, 1.48f, 1.65f, 0.65f, 14.0f);
}

void ULightsaberCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentPosture = MaxPosture;
	OnPlayerPostureChanged.Broadcast(CurrentPosture, MaxPosture);
}

void ULightsaberCombatComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(HitstopTimerHandle);
	}
	RestoreHitstopDilation();
	Super::EndPlay(EndPlayReason);
}

void ULightsaberCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateActionTimers(DeltaTime);
	UpdatePostureRegeneration(DeltaTime);
	UpdateCoolingDecals(DeltaTime);

	// Self-driven fallback trace during active combat window if AnimNotifyState_SaberTrace is not driving it.
	if (bSaberTraceActive)
	{
		FVector BaseLoc, TipLoc;
		if (ResolveSaberSocketLocations(BaseLoc, TipLoc))
		{
			TickSaberTraceSubsteps(DeltaTime, BaseLoc, TipLoc);
		}
	}
}

bool ULightsaberCombatComponent::RequestLightAttack()
{
	if (CurrentState == ECombatActionState::GuardBroken)
	{
		return false;
	}

	SetSaberIgnited(true);

	// If inside parry counter window, immediately unleash the counter-strike.
	const UWorld* World = GetWorld();
	if (World && World->GetTimeSeconds() <= ParryCounterExpireWorldTime && LastParriedAttacker.IsValid())
	{
		return ExecuteParryCounter(LastParriedAttacker.Get());
	}

	if (CurrentState == ECombatActionState::Idle || CurrentState == ECombatActionState::Blocking)
	{
		CurrentComboIndex = 0;
		ExecuteComboStep(CurrentComboIndex);
		return true;
	}

	// Queue next hit in the 4-hit chain if currently attacking.
	if (CurrentState == ECombatActionState::LightAttack && CurrentComboIndex < LightComboWindows.Num() - 1)
	{
		bQueuedLightAttack = true;
		return true;
	}

	return false;
}

bool ULightsaberCombatComponent::RequestHeavyAttack()
{
	if (CurrentState == ECombatActionState::GuardBroken)
	{
		return false;
	}

	SetSaberIgnited(true);

	const UWorld* World = GetWorld();
	if (World && World->GetTimeSeconds() <= ParryCounterExpireWorldTime && LastParriedAttacker.IsValid())
	{
		return ExecuteParryCounter(LastParriedAttacker.Get());
	}

	if (CurrentState == ECombatActionState::Idle || CurrentState == ECombatActionState::Blocking)
	{
		const FSaberStanceProfile& Profile = GetActiveStanceProfile();
		ActiveWindow = HeavyAttackWindow;
		ActionElapsedSeconds = 0.0f;
		bQueuedLightAttack = false;
		bQueuedHeavyAttack = false;
		SetCombatState(ECombatActionState::HeavyAttack);
		PlayRootMotionMontage(Profile.HeavyAttackMontage, Profile.AttackSpeedMultiplier);
		return true;
	}

	if (CurrentState == ECombatActionState::LightAttack)
	{
		bQueuedHeavyAttack = true;
		return true;
	}

	return false;
}

void ULightsaberCombatComponent::StartBlock()
{
	if (CurrentState == ECombatActionState::GuardBroken)
	{
		return;
	}

	SetSaberIgnited(true);

	// Allow animation-canceling into block/parry from idle or recovery frames (responsive Jedi: Survivor feel).
	const bool bCanCancelIntoBlock =
		CurrentState == ECombatActionState::Idle ||
		(CurrentState == ECombatActionState::LightAttack && ActionElapsedSeconds >= ActiveWindow.GetComboCancelSeconds());

	if (bCanCancelIntoBlock)
	{
		EndSaberTraceWindow();
		bQueuedLightAttack = false;
		bQueuedHeavyAttack = false;
		ActionElapsedSeconds = 0.0f;
		if (const UWorld* World = GetWorld())
		{
			BlockStartWorldTime = World->GetTimeSeconds();
		}
		SetCombatState(ECombatActionState::Blocking);
	}
}

void ULightsaberCombatComponent::StopBlock()
{
	if (CurrentState == ECombatActionState::Blocking)
	{
		SetCombatState(ECombatActionState::Idle);
	}
}

bool ULightsaberCombatComponent::ExecuteStepDodge(FVector DodgeDirection)
{
	if (CurrentState == ECombatActionState::GuardBroken || CurrentState == ECombatActionState::StepDodge || CurrentState == ECombatActionState::Roll)
	{
		return false;
	}

	EndSaberTraceWindow();
	bQueuedLightAttack = false;
	bQueuedHeavyAttack = false;

	if (AActor* Owner = GetOwner())
	{
		if (!DodgeDirection.IsNearlyZero())
		{
			DodgeDirection.Z = 0.0f;
			Owner->SetActorRotation(DodgeDirection.Rotation());
		}
	}

	ActionElapsedSeconds = 0.0f;
	ActiveEvasionIFrameStartSec = StepDodgeIFrameStartMs * 0.001f;
	ActiveEvasionIFrameEndSec = (StepDodgeIFrameStartMs + StepDodgeIFrameDurationMs) * 0.001f;
	ActiveEvasionTotalSec = StepDodgeTotalDurationMs * 0.001f;

	SetCombatState(ECombatActionState::StepDodge);
	PlayRootMotionMontage(GetActiveStanceProfile().StepDodgeMontage, 1.0f);
	return true;
}

bool ULightsaberCombatComponent::ExecuteRoll(FVector RollDirection)
{
	if (CurrentState == ECombatActionState::GuardBroken || CurrentState == ECombatActionState::Roll)
	{
		return false;
	}

	EndSaberTraceWindow();
	bQueuedLightAttack = false;
	bQueuedHeavyAttack = false;

	if (AActor* Owner = GetOwner())
	{
		if (!RollDirection.IsNearlyZero())
		{
			RollDirection.Z = 0.0f;
			Owner->SetActorRotation(RollDirection.Rotation());
		}
	}

	ActionElapsedSeconds = 0.0f;
	ActiveEvasionIFrameStartSec = RollIFrameStartMs * 0.001f;
	ActiveEvasionIFrameEndSec = (RollIFrameStartMs + RollIFrameDurationMs) * 0.001f;
	ActiveEvasionTotalSec = RollTotalDurationMs * 0.001f;

	SetCombatState(ECombatActionState::Roll);
	PlayRootMotionMontage(GetActiveStanceProfile().RollMontage, 1.0f);
	return true;
}

bool ULightsaberCombatComponent::ExecuteParryCounter(AActor* TargetActor)
{
	if (!TargetActor)
	{
		return false;
	}

	if (AActor* Owner = GetOwner())
	{
		FVector ToTarget = TargetActor->GetActorLocation() - Owner->GetActorLocation();
		ToTarget.Z = 0.0f;
		if (!ToTarget.IsNearlyZero())
		{
			Owner->SetActorRotation(ToTarget.Rotation());
		}
	}

	ParryCounterExpireWorldTime = -10.0;
	LastParriedAttacker.Reset();

	const FSaberStanceProfile& Profile = GetActiveStanceProfile();
	ActiveWindow = ParryCounterWindow;
	ActionElapsedSeconds = 0.0f;
	bQueuedLightAttack = false;
	bQueuedHeavyAttack = false;

	SetCombatState(ECombatActionState::ParryCounter);
	PlayRootMotionMontage(Profile.ParryCounterMontage, Profile.AttackSpeedMultiplier);
	return true;
}

EIncomingAttackDefenseResult ULightsaberCombatComponent::EvaluateIncomingAttack(
	AActor* Attacker,
	float IncomingHealthDamage,
	float IncomingPostureDamage,
	const FVector& ImpactLocation,
	bool bIsUnblockable)
{
	// 1. Invulnerability frames from Step-Dodge or Roll completely evade even unblockables.
	if (IsInInvulnerabilityFrames())
	{
		return EIncomingAttackDefenseResult::EvadedIFrames;
	}

	// 2. Unblockable (Red Flash) attacks cannot be blocked or parried.
	if (bIsUnblockable || CurrentState != ECombatActionState::Blocking)
	{
		return EIncomingAttackDefenseResult::Hit;
	}

	// 3. Perfect Parry window (~180ms + skill tree bonus).
	if (IsInPerfectParryWindow())
	{
		if (UWorld* World = GetWorld())
		{
			ParryCounterExpireWorldTime = World->GetTimeSeconds() + ParryCounterOpportunitySeconds;
		}
		LastParriedAttacker = Attacker;

		if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(Attacker))
		{
			Enemy->ApplyPostureDamage(PerfectParryAttackerPostureDamage, GetOwner(), true);
		}

		// Restore Force energy on Perfect Parry.
		if (AActor* Owner = GetOwner())
		{
			if (UForcePowersComponent* ForceComp = Owner->FindComponentByClass<UForcePowersComponent>())
			{
				ForceComp->RestoreForceFromMeleeHit(20.0f);
			}
		}

		if (SaberSparkNiagaraSystem)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SaberSparkNiagaraSystem, ImpactLocation, FRotator::ZeroRotator, FVector(1.35f));
		}

		TriggerHitstop(Attacker, DefaultHitstopTimeDilation, DefaultHitstopDurationSeconds);
		OnPerfectParryExecuted.Broadcast(Attacker, ImpactLocation, PerfectParryAttackerPostureDamage);

		UE_LOG(LogStarWarsCombat, Verbose, TEXT("Perfect Parry executed against %s!"), *GetNameSafe(Attacker));
		return EIncomingAttackDefenseResult::PerfectParry;
	}

	// 4. Standard continuous block: absorb health damage, drain posture.
	const FSaberStanceProfile& Profile = GetActiveStanceProfile();
	const float PostureDrain = IncomingPostureDamage * Profile.BlockPostureDrainMultiplier;
	CurrentPosture = FMath::Max(0.0f, CurrentPosture - PostureDrain);
	TimeSinceLastPostureLoss = 0.0f;
	OnPlayerPostureChanged.Broadcast(CurrentPosture, MaxPosture);

	if (SaberSparkNiagaraSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SaberSparkNiagaraSystem, ImpactLocation, FRotator::ZeroRotator, FVector(0.85f));
	}

	if (CurrentPosture <= KINDA_SMALL_NUMBER)
	{
		ActionElapsedSeconds = 0.0f;
		SetCombatState(ECombatActionState::GuardBroken);
		PlayRootMotionMontage(Profile.GuardBreakMontage, 1.0f);
		TriggerHitstop(Attacker, DefaultHitstopTimeDilation, DefaultHitstopDurationSeconds * 1.25f);
		return EIncomingAttackDefenseResult::GuardBroken;
	}

	PlayRootMotionMontage(Profile.BlockImpactMontage, 1.0f);
	return EIncomingAttackDefenseResult::Blocked;
}

bool ULightsaberCombatComponent::IsInPerfectParryWindow() const
{
	if (CurrentState != ECombatActionState::Blocking)
	{
		return false;
	}

	const UWorld* World = GetWorld();
	if (!World)
	{
		return false;
	}

	const double ElapsedMs = (World->GetTimeSeconds() - BlockStartWorldTime) * 1000.0;
	const double EffectiveWindowMs = static_cast<double>(PerfectParryWindowMs + SkillBonusParryWindowMs);
	return ElapsedMs >= 0.0 && ElapsedMs <= EffectiveWindowMs;
}

bool ULightsaberCombatComponent::IsInInvulnerabilityFrames() const
{
	if (CurrentState != ECombatActionState::StepDodge && CurrentState != ECombatActionState::Roll)
	{
		return false;
	}

	return ActionElapsedSeconds >= ActiveEvasionIFrameStartSec && ActionElapsedSeconds <= ActiveEvasionIFrameEndSec;
}

void ULightsaberCombatComponent::BeginSaberTraceWindow()
{
	bSaberTraceActive = true;
	bHasPreviousTraceSample = false;
	HitActorsThisSwing.Reset();
	LastDecalSpawnLocation = FVector(FLT_MAX);
}

void ULightsaberCombatComponent::TickSaberTraceSubsteps(float DeltaTime, const FVector& CurrentBaseLocation, const FVector& CurrentTipLocation)
{
	UWorld* World = GetWorld();
	AActor* Owner = GetOwner();
	if (!World || !Owner || !bIsSaberIgnited)
	{
		return;
	}

	if (!bHasPreviousTraceSample)
	{
		PrevSaberBase = CurrentBaseLocation;
		PrevSaberTip = CurrentTipLocation;
		bHasPreviousTraceSample = true;
		return;
	}

	const float TipTravelDist = FVector::Dist(PrevSaberTip, CurrentTipLocation);
	const int32 DynamicSubsteps = FMath::Clamp(
		FMath::Max(MinTraceSubsteps, FMath::CeilToInt(TipTravelDist / FMath::Max(1.0f, MaxStepDistanceCm))),
		1,
		16);

	const FVector BladeVelocity = (DeltaTime > KINDA_SMALL_NUMBER)
		? ((CurrentTipLocation - PrevSaberTip) / DeltaTime)
		: FVector::ZeroVector;

	const float SweepRadius = GetActiveStanceProfile().BladeSweepRadius;
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(LightsaberSubstepTrace), true, Owner);
	QueryParams.bReturnPhysicalMaterial = true;

	for (int32 Step = 1; Step <= DynamicSubsteps; ++Step)
	{
		const float Alpha = static_cast<float>(Step) / static_cast<float>(DynamicSubsteps);
		const FVector StepBase = FMath::Lerp(PrevSaberBase, CurrentBaseLocation, Alpha);
		const FVector StepTip = FMath::Lerp(PrevSaberTip, CurrentTipLocation, Alpha);

		TArray<FHitResult> StepHits;
		const bool bHit = World->SweepMultiByChannel(
			StepHits,
			StepBase,
			StepTip,
			FQuat::Identity,
			StarWarsConstants::SaberTraceChannel,
			FCollisionShape::MakeSphere(SweepRadius),
			QueryParams);

		if (bHit)
		{
			for (const FHitResult& Hit : StepHits)
			{
				ProcessBladeHit(Hit, BladeVelocity);
			}
		}
	}

	PrevSaberBase = CurrentBaseLocation;
	PrevSaberTip = CurrentTipLocation;
}

void ULightsaberCombatComponent::EndSaberTraceWindow()
{
	bSaberTraceActive = false;
	bHasPreviousTraceSample = false;
	HitActorsThisSwing.Reset();
}

void ULightsaberCombatComponent::OnSaberTraceWindowBegin_Implementation(FName AttackTag, float DamageMultiplier)
{
	BeginSaberTraceWindow();
}

void ULightsaberCombatComponent::OnSaberTraceHitDetected_Implementation(const FSaberTraceHitPayload& HitPayload)
{
	ProcessBladeHit(HitPayload.HitResult, HitPayload.BladeVelocity);
}

void ULightsaberCombatComponent::OnSaberTraceWindowEnd_Implementation(FName AttackTag)
{
	EndSaberTraceWindow();
}

void ULightsaberCombatComponent::TriggerHitstop(AActor* SecondaryActor, float Dilation, float DurationSeconds)
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (!Owner || !World)
	{
		return;
	}

	const float ClampedDilation = FMath::Clamp(Dilation, 0.01f, 1.0f);
	const float ClampedDuration = FMath::Clamp(DurationSeconds, 0.01f, 0.5f);

	Owner->CustomTimeDilation = ClampedDilation;
	if (SecondaryActor && SecondaryActor != Owner)
	{
		HitstopSecondaryActor = SecondaryActor;
		SecondaryActor->CustomTimeDilation = ClampedDilation;
	}

	World->GetTimerManager().ClearTimer(HitstopTimerHandle);
	World->GetTimerManager().SetTimer(
		HitstopTimerHandle,
		this,
		&ULightsaberCombatComponent::RestoreHitstopDilation,
		ClampedDuration,
		false);
}

void ULightsaberCombatComponent::RestoreHitstopDilation()
{
	if (AActor* Owner = GetOwner())
	{
		Owner->CustomTimeDilation = 1.0f;
	}

	if (AActor* Secondary = HitstopSecondaryActor.Get())
	{
		// Only restore if enemy is not currently held in Force Slow/Stasis.
		if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(Secondary))
		{
			if (!Enemy->IsInForceStasis())
			{
				Enemy->CustomTimeDilation = 1.0f;
			}
		}
		else
		{
			Secondary->CustomTimeDilation = 1.0f;
		}
	}

	HitstopSecondaryActor.Reset();
}

bool ULightsaberCombatComponent::SwitchStance(ELightsaberStance NewStance)
{
	if (CurrentStance == NewStance || !IsStanceUnlocked(NewStance))
	{
		return false;
	}

	if (CurrentState != ECombatActionState::Idle && CurrentState != ECombatActionState::Blocking)
	{
		return false;
	}

	const ELightsaberStance Previous = CurrentStance;
	CurrentStance = NewStance;
	OnStanceChanged.Broadcast(Previous, CurrentStance);

	PlayRootMotionMontage(GetActiveStanceProfile().StanceSwitchMontage, 1.0f);
	UE_LOG(LogStarWarsCombat, Log, TEXT("Switched lightsaber stance to %d."), static_cast<int32>(CurrentStance));
	return true;
}

bool ULightsaberCombatComponent::CycleUnlockedStance()
{
	const TArray<ELightsaberStance> Order = {
		ELightsaberStance::Single,
		ELightsaberStance::DoubleBladed,
		ELightsaberStance::DualWield,
		ELightsaberStance::Crossguard
	};

	const int32 CurrentIdx = Order.IndexOfByKey(CurrentStance);
	for (int32 Offset = 1; Offset < Order.Num(); ++Offset)
	{
		const ELightsaberStance Candidate = Order[(CurrentIdx + Offset) % Order.Num()];
		if (IsStanceUnlocked(Candidate))
		{
			return SwitchStance(Candidate);
		}
	}
	return false;
}

void ULightsaberCombatComponent::UnlockStance(ELightsaberStance StanceToUnlock)
{
	UnlockedStances.Add(StanceToUnlock);
}

bool ULightsaberCombatComponent::IsStanceUnlocked(ELightsaberStance Stance) const
{
	return UnlockedStances.Contains(Stance);
}

void ULightsaberCombatComponent::ApplySkillModifiers(float BonusDamageMultiplier, float BonusParryWindowMs, float BonusMaxPosture)
{
	SkillBonusDamageMultiplier = FMath::Max(1.0f, BonusDamageMultiplier);
	SkillBonusParryWindowMs = FMath::Max(0.0f, BonusParryWindowMs);
	MaxPosture = FMath::Max(50.0f, 100.0f + BonusMaxPosture);
	CurrentPosture = FMath::Min(CurrentPosture, MaxPosture);
	OnPlayerPostureChanged.Broadcast(CurrentPosture, MaxPosture);
}

void ULightsaberCombatComponent::SetSaberIgnited(bool bIgnited)
{
	bIsSaberIgnited = bIgnited;
	if (!bIsSaberIgnited)
	{
		EndSaberTraceWindow();
	}
}

void ULightsaberCombatComponent::SetCombatState(ECombatActionState NewState)
{
	if (CurrentState == NewState)
	{
		return;
	}

	const ECombatActionState Previous = CurrentState;
	CurrentState = NewState;
	OnCombatStateChanged.Broadcast(Previous, NewState);
}

void ULightsaberCombatComponent::ExecuteComboStep(int32 StepIndex)
{
	if (!LightComboWindows.IsValidIndex(StepIndex))
	{
		return;
	}

	const FSaberStanceProfile& Profile = GetActiveStanceProfile();
	ActiveWindow = LightComboWindows[StepIndex];
	ActionElapsedSeconds = 0.0f;
	bQueuedLightAttack = false;
	bQueuedHeavyAttack = false;

	SetCombatState(ECombatActionState::LightAttack);

	UAnimMontage* MontageToPlay = Profile.LightComboMontages.IsValidIndex(StepIndex)
		? Profile.LightComboMontages[StepIndex].Get()
		: nullptr;
	PlayRootMotionMontage(MontageToPlay, Profile.AttackSpeedMultiplier);
}

void ULightsaberCombatComponent::PlayRootMotionMontage(UAnimMontage* Montage, float PlayRate)
{
	if (!Montage)
	{
		return;
	}

	ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar || !OwnerChar->GetMesh())
	{
		return;
	}

	if (UAnimInstance* AnimInst = OwnerChar->GetMesh()->GetAnimInstance())
	{
		AnimInst->SetRootMotionMode(ERootMotionMode::RootMotionFromMontagesOnly);
		AnimInst->Montage_Play(Montage, FMath::Max(0.25f, PlayRate));
	}
}

const FSaberStanceProfile& ULightsaberCombatComponent::GetActiveStanceProfile() const
{
	if (const FSaberStanceProfile* Found = StanceProfiles.Find(CurrentStance))
	{
		return *Found;
	}

	static FSaberStanceProfile FallbackProfile;
	return FallbackProfile;
}

void ULightsaberCombatComponent::ProcessBladeHit(const FHitResult& Hit, const FVector& BladeVelocity)
{
	AActor* HitActor = Hit.GetActor();
	if (!HitActor || HitActor == GetOwner())
	{
		return;
	}

	// Enemy / Character hit handling (once per swing per actor).
	if (APawn* HitPawn = Cast<APawn>(HitActor))
	{
		if (HitActorsThisSwing.Contains(HitPawn))
		{
			return;
		}
		HitActorsThisSwing.Add(HitPawn);

		const FSaberStanceProfile& Profile = GetActiveStanceProfile();
		const float FinalHealthDmg = ActiveWindow.BaseHealthDamage * Profile.HealthDamageMultiplier * SkillBonusDamageMultiplier;
		const float FinalPostureDmg = ActiveWindow.BasePostureDamage * Profile.PostureDamageMultiplier;

		if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(HitPawn))
		{
			Enemy->ReceiveLightsaberHit(FinalHealthDmg, FinalPostureDmg, Hit.ImpactPoint, BladeVelocity.GetSafeNormal(), GetOwner());
		}
		else
		{
			UGameplayStatics::ApplyPointDamage(HitPawn, FinalHealthDmg, BladeVelocity.GetSafeNormal(), Hit, GetOwner()->GetInstigatorController(), GetOwner(), nullptr);
		}

		// Restore Force on successful lightsaber strike.
		if (UForcePowersComponent* ForceComp = GetOwner()->FindComponentByClass<UForcePowersComponent>())
		{
			ForceComp->RestoreForceFromMeleeHit(12.0f);
		}

		if (SaberSparkNiagaraSystem)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SaberSparkNiagaraSystem, Hit.ImpactPoint, Hit.ImpactNormal.Rotation());
		}

		TriggerHitstop(HitPawn, DefaultHitstopTimeDilation, DefaultHitstopDurationSeconds);
		OnSaberEnemyHit.Broadcast(HitPawn, Hit.ImpactPoint, FinalHealthDmg, FinalPostureDmg);
		return;
	}

	// World geometry (walls, floors, metal) interaction: sparks + cooling incandescent burn decals.
	SpawnEnvironmentBurnAndSparks(Hit, BladeVelocity);
}

void ULightsaberCombatComponent::SpawnEnvironmentBurnAndSparks(const FHitResult& Hit, const FVector& BladeVelocity)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (SaberSparkNiagaraSystem)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(World, SaberSparkNiagaraSystem, Hit.ImpactPoint, Hit.ImpactNormal.Rotation(), FVector(0.9f));
	}

	bool bSpawnedDecal = false;
	const float DistFromLastDecal = FVector::Dist(Hit.ImpactPoint, LastDecalSpawnLocation);
	if (SaberBurnDecalMaterial && DistFromLastDecal >= MinDecalSpacingCm)
	{
		const FRotator DecalRot = (-Hit.ImpactNormal).Rotation();
		UDecalComponent* Decal = UGameplayStatics::SpawnDecalAttached(
			SaberBurnDecalMaterial,
			SaberBurnDecalSize,
			Hit.GetComponent(),
			Hit.BoneName,
			Hit.ImpactPoint,
			DecalRot,
			EAttachLocation::KeepWorldPosition,
			DecalCoolingDurationSeconds + 1.5f);

		if (Decal)
		{
			UMaterialInstanceDynamic* MID = Decal->CreateDynamicMaterialInstance();
			if (MID)
			{
				MID->SetScalarParameterValue(DecalHeatParameterName, 1.0f);

				FCoolingSaberDecal Tracked;
				Tracked.DecalComponent = Decal;
				Tracked.DynamicMaterial = MID;
				Tracked.ElapsedSeconds = 0.0f;
				Tracked.CoolingDurationSeconds = DecalCoolingDurationSeconds;
				CoolingDecals.Add(Tracked);
			}

			LastDecalSpawnLocation = Hit.ImpactPoint;
			bSpawnedDecal = true;
		}
	}

	OnSaberEnvironmentHit.Broadcast(Hit, BladeVelocity, bSpawnedDecal);
}

void ULightsaberCombatComponent::UpdateCoolingDecals(float DeltaTime)
{
	for (int32 Index = CoolingDecals.Num() - 1; Index >= 0; --Index)
	{
		FCoolingSaberDecal& Entry = CoolingDecals[Index];
		if (!Entry.DecalComponent.IsValid() || !Entry.DynamicMaterial)
		{
			CoolingDecals.RemoveAtSwap(Index);
			continue;
		}

		Entry.ElapsedSeconds += DeltaTime;
		const float Alpha = FMath::Clamp(Entry.ElapsedSeconds / FMath::Max(0.1f, Entry.CoolingDurationSeconds), 0.0f, 1.0f);
		// Exponential cooling curve feels more physically accurate for glowing metal/stone.
		const float HeatValue = FMath::Pow(1.0f - Alpha, 1.8f);
		Entry.DynamicMaterial->SetScalarParameterValue(DecalHeatParameterName, HeatValue);

		if (Alpha >= 1.0f)
		{
			CoolingDecals.RemoveAtSwap(Index);
		}
	}
}

void ULightsaberCombatComponent::UpdatePostureRegeneration(float DeltaTime)
{
	if (CurrentState == ECombatActionState::Blocking || CurrentState == ECombatActionState::GuardBroken)
	{
		return;
	}

	TimeSinceLastPostureLoss += DeltaTime;
	if (TimeSinceLastPostureLoss >= PostureRegenDelaySeconds && CurrentPosture < MaxPosture)
	{
		CurrentPosture = FMath::Min(MaxPosture, CurrentPosture + PostureRegenPerSecond * DeltaTime);
		OnPlayerPostureChanged.Broadcast(CurrentPosture, MaxPosture);
	}
}

void ULightsaberCombatComponent::UpdateActionTimers(float DeltaTime)
{
	if (CurrentState == ECombatActionState::Idle || CurrentState == ECombatActionState::Blocking)
	{
		return;
	}

	ActionElapsedSeconds += DeltaTime;

	// Attack states (Light / Heavy / ParryCounter).
	if (CurrentState == ECombatActionState::LightAttack ||
		CurrentState == ECombatActionState::HeavyAttack ||
		CurrentState == ECombatActionState::ParryCounter)
	{
		const float SpeedMult = GetActiveStanceProfile().AttackSpeedMultiplier;
		const float StartupSec = ActiveWindow.GetStartupSeconds() / SpeedMult;
		const float ActiveEndSec = (ActiveWindow.GetStartupSeconds() + ActiveWindow.GetActiveSeconds()) / SpeedMult;
		const float CancelSec = ActiveWindow.GetComboCancelSeconds() / SpeedMult;
		const float TotalSec = ActiveWindow.GetTotalSeconds() / SpeedMult;

		if (ActionElapsedSeconds >= StartupSec && ActionElapsedSeconds <= ActiveEndSec)
		{
			if (!bSaberTraceActive)
			{
				BeginSaberTraceWindow();
			}
		}
		else if (bSaberTraceActive && ActionElapsedSeconds > ActiveEndSec)
		{
			EndSaberTraceWindow();
		}

		if (ActionElapsedSeconds >= CancelSec)
		{
			if (bQueuedHeavyAttack)
			{
				bQueuedHeavyAttack = false;
				bQueuedLightAttack = false;
				EndSaberTraceWindow();
				ActiveWindow = HeavyAttackWindow;
				ActionElapsedSeconds = 0.0f;
				SetCombatState(ECombatActionState::HeavyAttack);
				PlayRootMotionMontage(GetActiveStanceProfile().HeavyAttackMontage, SpeedMult);
				return;
			}
			if (bQueuedLightAttack && CurrentState == ECombatActionState::LightAttack)
			{
				bQueuedLightAttack = false;
				EndSaberTraceWindow();
				++CurrentComboIndex;
				ExecuteComboStep(CurrentComboIndex);
				return;
			}
		}

		if (ActionElapsedSeconds >= TotalSec)
		{
			EndSaberTraceWindow();
			CurrentComboIndex = 0;
			SetCombatState(ECombatActionState::Idle);
		}
		return;
	}

	// Evasion states (StepDodge / Roll).
	if (CurrentState == ECombatActionState::StepDodge || CurrentState == ECombatActionState::Roll)
	{
		if (ActionElapsedSeconds >= ActiveEvasionTotalSec)
		{
			SetCombatState(ECombatActionState::Idle);
		}
		return;
	}

	// Guard broken recovery.
	if (CurrentState == ECombatActionState::GuardBroken)
	{
		if (ActionElapsedSeconds >= GuardBreakRecoverySeconds)
		{
			CurrentPosture = MaxPosture * 0.5f;
			OnPlayerPostureChanged.Broadcast(CurrentPosture, MaxPosture);
			SetCombatState(ECombatActionState::Idle);
		}
	}
}

bool ULightsaberCombatComponent::ResolveSaberSocketLocations(FVector& OutBase, FVector& OutTip) const
{
	const ACharacter* OwnerChar = Cast<ACharacter>(GetOwner());
	if (!OwnerChar || !OwnerChar->GetMesh())
	{
		return false;
	}

	const USkeletalMeshComponent* Mesh = OwnerChar->GetMesh();
	if (Mesh->DoesSocketExist(SaberBaseSocketName) && Mesh->DoesSocketExist(SaberTipSocketName))
	{
		OutBase = Mesh->GetSocketLocation(SaberBaseSocketName);
		OutTip = Mesh->GetSocketLocation(SaberTipSocketName);
		return true;
	}

	// Fallback approximation from character right hand / forward vector if sockets are not yet bound.
	OutBase = OwnerChar->GetActorLocation() + OwnerChar->GetActorForwardVector() * 45.0f + FVector(0.0f, 0.0f, 35.0f);
	OutTip = OutBase + OwnerChar->GetActorForwardVector() * 115.0f;
	return true;
}

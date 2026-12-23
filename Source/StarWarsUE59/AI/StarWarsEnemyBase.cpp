// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "AI/StarWarsEnemyBase.h"

#include "AI/StarWarsAIController.h"
#include "Animation/AnimInstance.h"
#include "Combat/LightsaberCombatComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/AISense_Damage.h"
#include "Progression/SkillTreeComponent.h"
#include "StarWarsUE59.h"

AStarWarsEnemyBase::AStarWarsEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;

	AIControllerClass = AStarWarsAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	ModularHelmetComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ModularHelmet"));
	ModularHelmetComponent->SetupAttachment(GetMesh(), TEXT("head"));
	ModularHelmetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ModularWeaponComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ModularWeapon"));
	ModularWeaponComponent->SetupAttachment(GetMesh(), TEXT("hand_r"));
	ModularWeaponComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AStarWarsEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	ApplyArchetypeConfig(ArchetypeConfig);
}

void AStarWarsEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsDead)
	{
		return;
	}

	if (bIsGuardBroken)
	{
		GuardBreakRemainingSeconds -= DeltaTime;
		if (GuardBreakRemainingSeconds <= 0.0f)
		{
			bIsGuardBroken = false;
			CurrentPosture = ArchetypeConfig.MaxPosture * 0.65f;
			OnEnemyPostureChanged.Broadcast(this, CurrentPosture, ArchetypeConfig.MaxPosture);
			NotifyControllerStateChanged();
		}
		return;
	}

	TimeSinceLastPostureHit += DeltaTime;
	if (TimeSinceLastPostureHit >= PostureRegenDelaySeconds && CurrentPosture < ArchetypeConfig.MaxPosture)
	{
		CurrentPosture = FMath::Min(ArchetypeConfig.MaxPosture, CurrentPosture + ArchetypeConfig.PostureRegenPerSecond * DeltaTime);
		OnEnemyPostureChanged.Broadcast(this, CurrentPosture, ArchetypeConfig.MaxPosture);
	}
}

void AStarWarsEnemyBase::ApplyArchetypeConfig(const FEnemyArchetypeConfig& InConfig)
{
	ArchetypeConfig = InConfig;
	CurrentHealth = ArchetypeConfig.MaxHealth;
	CurrentPosture = ArchetypeConfig.MaxPosture;
	CurrentBossPhase = EBossPhase::Phase1;
	bIsGuardBroken = false;
	bIsDead = false;

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->MaxWalkSpeed = ArchetypeConfig.WalkSpeed;
		if (ArchetypeConfig.bCanHoverJetpack || ArchetypeConfig.Archetype == EEnemyArchetype::ProbeDroid)
		{
			MoveComp->SetMovementMode(MOVE_Flying);
			MoveComp->MaxFlySpeed = ArchetypeConfig.SprintSpeed;
		}
	}

	// Apply modular kitbashing visual overrides (Golden Rule: reuse MetaHuman/Manny body).
	if (ModularHelmetComponent && ArchetypeConfig.ModularHelmetMesh)
	{
		ModularHelmetComponent->SetStaticMesh(ArchetypeConfig.ModularHelmetMesh);
	}
	if (ModularWeaponComponent && ArchetypeConfig.ModularWeaponMesh)
	{
		ModularWeaponComponent->SetStaticMesh(ArchetypeConfig.ModularWeaponMesh);
	}
	if (GetMesh() && ArchetypeConfig.ArmorMaterialOverride)
	{
		GetMesh()->SetMaterial(0, ArchetypeConfig.ArmorMaterialOverride);
	}

	OnEnemyHealthChanged.Broadcast(this, CurrentHealth, ArchetypeConfig.MaxHealth);
	OnEnemyPostureChanged.Broadcast(this, CurrentPosture, ArchetypeConfig.MaxPosture);
	NotifyControllerStateChanged();
}

void AStarWarsEnemyBase::InitializeDefaultConfigForArchetype(EEnemyArchetype InArchetype)
{
	FEnemyArchetypeConfig Config;
	Config.Archetype = InArchetype;

	switch (InArchetype)
	{
	case EEnemyArchetype::RangedCover:
		Config.DisplayName = FText::FromString(TEXT("Imperial Stormtrooper"));
		Config.MaxHealth = 100.0f; Config.MaxPosture = 50.0f; Config.PreferredCombatRangeCm = 1100.0f; Config.bCanUseCover = true;
		break;
	case EEnemyArchetype::MeleeFlanker:
		Config.DisplayName = FText::FromString(TEXT("Scout Trooper Flanker"));
		Config.MaxHealth = 115.0f; Config.MaxPosture = 75.0f; Config.PreferredCombatRangeCm = 200.0f; Config.bCanFlank = true; Config.SprintSpeed = 620.0f;
		break;
	case EEnemyArchetype::Sniper:
		Config.DisplayName = FText::FromString(TEXT("Imperial Recon Sniper"));
		Config.MaxHealth = 85.0f; Config.MaxPosture = 35.0f; Config.PreferredCombatRangeCm = 2400.0f; Config.AttackHealthDamage = 45.0f; Config.bCanUseCover = true;
		break;
	case EEnemyArchetype::RiotShield:
		Config.DisplayName = FText::FromString(TEXT("Riot Shield Trooper"));
		Config.MaxHealth = 165.0f; Config.MaxPosture = 150.0f; Config.PreferredCombatRangeCm = 220.0f; Config.bHasFrontalShield = true; Config.bCanUseCover = false;
		break;
	case EEnemyArchetype::ElectroStaff:
		Config.DisplayName = FText::FromString(TEXT("Purge Trooper (Electro-Staff)"));
		Config.MaxHealth = 240.0f; Config.MaxPosture = 160.0f; Config.PreferredCombatRangeCm = 240.0f; Config.bCanFlank = true; Config.AttackHealthDamage = 34.0f;
		break;
	case EEnemyArchetype::Jetpack:
		Config.DisplayName = FText::FromString(TEXT("Imperial Jetpack Trooper"));
		Config.MaxHealth = 140.0f; Config.MaxPosture = 70.0f; Config.PreferredCombatRangeCm = 1200.0f; Config.bCanHoverJetpack = true;
		break;
	case EEnemyArchetype::ProbeDroid:
		Config.DisplayName = FText::FromString(TEXT("Viper Probe Droid"));
		Config.MaxHealth = 95.0f; Config.MaxPosture = 40.0f; Config.PreferredCombatRangeCm = 1000.0f; Config.bCanHoverJetpack = true;
		break;
	case EEnemyArchetype::AssassinDroid:
		Config.DisplayName = FText::FromString(TEXT("BX Dual-Blade Assassin Droid"));
		Config.MaxHealth = 210.0f; Config.MaxPosture = 135.0f; Config.PreferredCombatRangeCm = 210.0f; Config.bCanFlank = true; Config.SprintSpeed = 690.0f;
		break;
	case EEnemyArchetype::HeavyDroid:
		Config.DisplayName = FText::FromString(TEXT("DT-Series Heavy Rotary Droid"));
		Config.MaxHealth = 380.0f; Config.MaxPosture = 220.0f; Config.PreferredCombatRangeCm = 950.0f; Config.WalkSpeed = 240.0f; Config.AttackHealthDamage = 30.0f;
		break;
	case EEnemyArchetype::BountyHunter:
		Config.DisplayName = FText::FromString(TEXT("Guild Bounty Hunter"));
		Config.MaxHealth = 320.0f; Config.MaxPosture = 180.0f; Config.PreferredCombatRangeCm = 750.0f; Config.bCanHoverJetpack = true; Config.bCanFlank = true;
		break;
	case EEnemyArchetype::WildBeast:
		Config.DisplayName = FText::FromString(TEXT("Apex Planetary Predator"));
		Config.MaxHealth = 190.0f; Config.MaxPosture = 90.0f; Config.PreferredCombatRangeCm = 220.0f; Config.bCanFlank = true; Config.bCanUseCover = false; Config.SprintSpeed = 720.0f;
		break;
	case EEnemyArchetype::ArmoredBeast:
		Config.DisplayName = FText::FromString(TEXT("Armored Behemoth"));
		Config.MaxHealth = 520.0f; Config.MaxPosture = 260.0f; Config.PreferredCombatRangeCm = 280.0f; Config.bHasFrontalShield = true; Config.bCanUseCover = false; Config.AttackHealthDamage = 48.0f;
		break;
	case EEnemyArchetype::DarkAcolyte:
		Config.DisplayName = FText::FromString(TEXT("Dark Side Acolyte"));
		Config.MaxHealth = 310.0f; Config.MaxPosture = 190.0f; Config.PreferredCombatRangeCm = 250.0f; Config.bCanFlank = true; Config.AttackHealthDamage = 36.0f;
		break;
	case EEnemyArchetype::Inquisitor:
		Config.DisplayName = FText::FromString(TEXT("Imperial Inquisitor"));
		Config.MaxHealth = 720.0f; Config.MaxPosture = 280.0f; Config.PreferredCombatRangeCm = 260.0f; Config.bCanFlank = true; Config.bIsMultiPhaseBoss = true; Config.AttackHealthDamage = 44.0f; Config.SkillXPReward = 800.0f;
		break;
	case EEnemyArchetype::MultiPhaseBoss:
		Config.DisplayName = FText::FromString(TEXT("High Inquisitor Boss"));
		Config.MaxHealth = 1200.0f; Config.MaxPosture = 360.0f; Config.PreferredCombatRangeCm = 280.0f; Config.bCanFlank = true; Config.bIsMultiPhaseBoss = true; Config.AttackHealthDamage = 52.0f; Config.SkillXPReward = 1500.0f;
		break;
	default:
		break;
	}

	ApplyArchetypeConfig(Config);
}

void AStarWarsEnemyBase::ReceiveLightsaberHit(
	float HealthDamage,
	float PostureDamage,
	const FVector& HitLocation,
	const FVector& HitDirection,
	AActor* DamageCauser)
{
	if (bIsDead)
	{
		return;
	}

	// Report damage stimulus to AI Perception so enemy immediately aggros if struck from stealth.
	UAISense_Damage::ReportDamageEvent(GetWorld(), this, DamageCauser, HealthDamage, HitLocation, HitLocation);

	// Shatter Force Stasis on hit with 25% bonus health damage!
	float DamageMultiplier = 1.0f;
	if (bIsInForceStasis)
	{
		SetForceStasisActive(false);
		CustomTimeDilation = 1.0f;
		DamageMultiplier = 1.25f;
	}

	// Check frontal shield/guard mitigation if not guard-broken.
	bool bBlockedByGuard = false;
	if (!bIsGuardBroken && CurrentPosture > 0.0f && DamageCauser)
	{
		const FVector ToAttacker = (DamageCauser->GetActorLocation() - GetActorLocation()).GetSafeNormal2D();
		const float FacingDot = FVector::DotProduct(GetActorForwardVector().GetSafeNormal2D(), ToAttacker);
		if (FacingDot > 0.35f && (ArchetypeConfig.bHasFrontalShield || ArchetypeConfig.Archetype == EEnemyArchetype::Inquisitor || ArchetypeConfig.Archetype == EEnemyArchetype::MultiPhaseBoss || ArchetypeConfig.Archetype == EEnemyArchetype::ElectroStaff))
		{
			bBlockedByGuard = true;
		}
	}

	ApplyPostureDamage(PostureDamage, DamageCauser, false);

	const float FinalHealthDamage = bBlockedByGuard
		? (HealthDamage * 0.18f * DamageMultiplier)
		: (HealthDamage * (bIsGuardBroken ? 1.35f : 1.0f) * DamageMultiplier);

	CurrentHealth = FMath::Max(0.0f, CurrentHealth - FinalHealthDamage);
	OnEnemyHealthChanged.Broadcast(this, CurrentHealth, ArchetypeConfig.MaxHealth);

	if (CurrentHealth <= KINDA_SMALL_NUMBER)
	{
		HandleDeath(DamageCauser);
		return;
	}

	if (ArchetypeConfig.bIsMultiPhaseBoss)
	{
		EvaluateBossPhaseTransition();
	}
}

void AStarWarsEnemyBase::ApplyPostureDamage(float PostureDamage, AActor* InstigatorActor, bool bFromPerfectParry)
{
	if (bIsDead || ArchetypeConfig.MaxPosture <= 0.0f)
	{
		return;
	}

	TimeSinceLastPostureHit = 0.0f;
	const float EffectivePostureDmg = bFromPerfectParry ? (PostureDamage * 1.4f) : PostureDamage;
	CurrentPosture = FMath::Max(0.0f, CurrentPosture - EffectivePostureDmg);
	OnEnemyPostureChanged.Broadcast(this, CurrentPosture, ArchetypeConfig.MaxPosture);

	if (CurrentPosture <= KINDA_SMALL_NUMBER && !bIsGuardBroken)
	{
		bIsGuardBroken = true;
		GuardBreakRemainingSeconds = GuardBreakStaggerSeconds;

		if (GuardBreakMontage && GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->Montage_Play(GuardBreakMontage, 1.0f);
		}

		OnEnemyGuardBroken.Broadcast(this);
		NotifyControllerStateChanged();
		UE_LOG(LogStarWarsAI, Verbose, TEXT("%s guard broken!"), *GetName());
	}
}

bool AStarWarsEnemyBase::PerformMeleeAttack(AActor* TargetActor, bool bIsUnblockable)
{
	if (bIsDead || bIsGuardBroken || !TargetActor)
	{
		return false;
	}

	const float Dist = FVector::Dist(GetActorLocation(), TargetActor->GetActorLocation());
	if (Dist > ArchetypeConfig.MeleeAttackRangeCm * 1.25f)
	{
		return false;
	}

	const float PhaseDamageMult = (CurrentBossPhase == EBossPhase::Phase3) ? 1.35f : ((CurrentBossPhase == EBossPhase::Phase2) ? 1.15f : 1.0f);
	const float FinalHealthDmg = ArchetypeConfig.AttackHealthDamage * PhaseDamageMult;
	const float FinalPostureDmg = ArchetypeConfig.AttackPostureDamage * PhaseDamageMult;
	const FVector ImpactPoint = FMath::Lerp(GetActorLocation(), TargetActor->GetActorLocation(), 0.7f);

	if (ULightsaberCombatComponent* TargetCombat = TargetActor->FindComponentByClass<ULightsaberCombatComponent>())
	{
		const EIncomingAttackDefenseResult Defense = TargetCombat->EvaluateIncomingAttack(
			this,
			FinalHealthDmg,
			FinalPostureDmg,
			ImpactPoint,
			bIsUnblockable);

		if (Defense == EIncomingAttackDefenseResult::Hit || Defense == EIncomingAttackDefenseResult::GuardBroken)
		{
			UGameplayStatics::ApplyDamage(TargetActor, FinalHealthDmg, GetController(), this, nullptr);
		}
		return true;
	}

	UGameplayStatics::ApplyDamage(TargetActor, FinalHealthDmg, GetController(), this, nullptr);
	return true;
}

bool AStarWarsEnemyBase::PerformRangedAttack(AActor* TargetActor)
{
	if (bIsDead || bIsGuardBroken || !TargetActor || !GetWorld())
	{
		return false;
	}

	const FVector MuzzleLoc = GetActorLocation() + GetActorForwardVector() * 65.0f + FVector(0.0f, 0.0f, 55.0f);
	const FVector TargetLoc = TargetActor->GetActorLocation() + FVector(0.0f, 0.0f, 40.0f);

	FHitResult Hit;
	FCollisionQueryParams Params(SCENE_QUERY_STAT(EnemyBlasterShot), false, this);
	if (GetWorld()->LineTraceSingleByChannel(Hit, MuzzleLoc, TargetLoc, ECC_Visibility, Params))
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			if (ULightsaberCombatComponent* TargetCombat = HitActor->FindComponentByClass<ULightsaberCombatComponent>())
			{
				const EIncomingAttackDefenseResult Defense = TargetCombat->EvaluateIncomingAttack(
					this,
					ArchetypeConfig.AttackHealthDamage,
					ArchetypeConfig.AttackPostureDamage * 0.65f,
					Hit.ImpactPoint,
					false);

				// Deflected blaster bolt on Perfect Parry bounces back and damages the shooter!
				if (Defense == EIncomingAttackDefenseResult::PerfectParry)
				{
					ReceiveLightsaberHit(ArchetypeConfig.AttackHealthDamage * 1.5f, 45.0f, GetActorLocation(), (MuzzleLoc - TargetLoc).GetSafeNormal(), HitActor);
					return true;
				}
				if (Defense != EIncomingAttackDefenseResult::Hit && Defense != EIncomingAttackDefenseResult::GuardBroken)
				{
					return true;
				}
			}

			UGameplayStatics::ApplyDamage(HitActor, ArchetypeConfig.AttackHealthDamage, GetController(), this, nullptr);
		}
	}

	return true;
}

void AStarWarsEnemyBase::SetForceStasisActive(bool bActive)
{
	bIsInForceStasis = bActive;
	NotifyControllerStateChanged();
}

void AStarWarsEnemyBase::EvaluateBossPhaseTransition()
{
	const float HealthPct = GetHealthPercent();
	EBossPhase DesiredPhase = CurrentBossPhase;

	if (CurrentBossPhase == EBossPhase::Phase1 && HealthPct <= 0.66f)
	{
		DesiredPhase = EBossPhase::Phase2;
	}
	if ((CurrentBossPhase == EBossPhase::Phase1 || CurrentBossPhase == EBossPhase::Phase2) && HealthPct <= 0.33f)
	{
		DesiredPhase = EBossPhase::Phase3;
	}

	if (DesiredPhase != CurrentBossPhase)
	{
		const EBossPhase PreviousPhase = CurrentBossPhase;
		CurrentBossPhase = DesiredPhase;

		// Refill posture bar and accelerate movement on phase transition.
		bIsGuardBroken = false;
		CurrentPosture = ArchetypeConfig.MaxPosture;
		if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
		{
			const float SpeedBoost = (CurrentBossPhase == EBossPhase::Phase3) ? 1.25f : 1.12f;
			MoveComp->MaxWalkSpeed = ArchetypeConfig.SprintSpeed * SpeedBoost;
		}

		if (BossPhaseTransitionMontage && GetMesh() && GetMesh()->GetAnimInstance())
		{
			GetMesh()->GetAnimInstance()->Montage_Play(BossPhaseTransitionMontage, 1.0f);
		}

		OnEnemyPostureChanged.Broadcast(this, CurrentPosture, ArchetypeConfig.MaxPosture);
		OnBossPhaseChanged.Broadcast(this, PreviousPhase, CurrentBossPhase);
		NotifyControllerStateChanged();

		UE_LOG(LogStarWarsAI, Log, TEXT("Boss %s transitioned to Phase %d (HP %.1f%%)."), *GetName(), static_cast<int32>(CurrentBossPhase) + 1, HealthPct * 100.0f);
	}
}

void AStarWarsEnemyBase::HandleDeath(AActor* Killer)
{
	bIsDead = true;
	bIsGuardBroken = false;
	bIsInForceStasis = false;
	CustomTimeDilation = 1.0f;

	// Award XP toward Skill Points to the killer's SkillTreeComponent.
	if (Killer)
	{
		if (USkillTreeComponent* SkillComp = Killer->FindComponentByClass<USkillTreeComponent>())
		{
			SkillComp->AddExperience(ArchetypeConfig.SkillXPReward);
		}
	}

	if (UCapsuleComponent* Capsule = GetCapsuleComponent())
	{
		Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
		MoveComp->DisableMovement();
	}
	if (DeathMontage && GetMesh() && GetMesh()->GetAnimInstance())
	{
		GetMesh()->GetAnimInstance()->Montage_Play(DeathMontage, 1.0f);
	}

	OnEnemyDied.Broadcast(this, Killer);
	NotifyControllerStateChanged();
	SetLifeSpan(8.0f);
}

void AStarWarsEnemyBase::NotifyControllerStateChanged()
{
	if (AStarWarsAIController* SWController = Cast<AStarWarsAIController>(GetController()))
	{
		SWController->SyncBlackboardFromEnemy(this);
	}
}

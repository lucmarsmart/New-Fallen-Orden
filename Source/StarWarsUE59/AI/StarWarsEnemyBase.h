// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "GameFramework/Character.h"
#include "StarWarsEnemyBase.generated.h"

class UAnimMontage;
class UBehaviorTree;
class UMaterialInterface;
class UStaticMesh;

UENUM(BlueprintType)
enum class EEnemyArchetype : uint8
{
	RangedCover		UMETA(DisplayName = "Ranged Cover Trooper"),
	MeleeFlanker	UMETA(DisplayName = "Melee Flanker"),
	Sniper			UMETA(DisplayName = "Imperial Sniper"),
	RiotShield		UMETA(DisplayName = "Riot Shield Trooper"),
	ElectroStaff	UMETA(DisplayName = "Electro-Staff Purge Trooper"),
	Jetpack			UMETA(DisplayName = "Jetpack Aerial Trooper"),
	ProbeDroid		UMETA(DisplayName = "Probe Droid"),
	AssassinDroid	UMETA(DisplayName = "Dual-Blade Assassin Droid"),
	HeavyDroid		UMETA(DisplayName = "Heavy Rotary Droid"),
	BountyHunter	UMETA(DisplayName = "Bounty Hunter"),
	WildBeast		UMETA(DisplayName = "Wild Planetary Beast"),
	ArmoredBeast	UMETA(DisplayName = "Armored Heavy Beast"),
	DarkAcolyte		UMETA(DisplayName = "Dark Side Acolyte"),
	Inquisitor		UMETA(DisplayName = "Imperial Inquisitor"),
	MultiPhaseBoss	UMETA(DisplayName = "Multi-Phase Chapter Boss")
};

UENUM(BlueprintType)
enum class EBossPhase : uint8
{
	Phase1	UMETA(DisplayName = "Phase 1 (100% - 66% HP)"),
	Phase2	UMETA(DisplayName = "Phase 2 (66% - 33% HP)"),
	Phase3	UMETA(DisplayName = "Phase 3 (< 33% HP)")
};

/**
 * Modular Enemy Archetype Configuration (DataTable-compatible).
 * Drives all existing enemies plus 20+ modular variants without recreating human base bodies.
 */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FEnemyArchetypeConfig : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Archetype")
	EEnemyArchetype Archetype = EEnemyArchetype::RangedCover;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Archetype")
	FText DisplayName = FText::FromString(TEXT("Imperial Trooper"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (ClampMin = "10.0"))
	float MaxHealth = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (ClampMin = "0.0"))
	float MaxPosture = 80.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (ClampMin = "0.0"))
	float PostureRegenPerSecond = 14.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (ClampMin = "100.0"))
	float WalkSpeed = 320.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats", meta = (ClampMin = "100.0"))
	float SprintSpeed = 540.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "50.0"))
	float PreferredCombatRangeCm = 900.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "50.0"))
	float MeleeAttackRangeCm = 210.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "1.0"))
	float AttackHealthDamage = 22.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat", meta = (ClampMin = "1.0"))
	float AttackPostureDamage = 26.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactics")
	bool bHasFrontalShield = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactics")
	bool bCanUseCover = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactics")
	bool bCanFlank = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactics")
	bool bCanHoverJetpack = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tactics")
	bool bIsMultiPhaseBoss = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression")
	float SkillXPReward = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTreeAsset = nullptr;

	/** Modular visual kitbashing overrides (reuses MetaHuman/Manny body). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ModularVisuals")
	TObjectPtr<UStaticMesh> ModularHelmetMesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ModularVisuals")
	TObjectPtr<UStaticMesh> ModularWeaponMesh = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ModularVisuals")
	TObjectPtr<UMaterialInterface> ArmorMaterialOverride = nullptr;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEnemyHealthChanged, AStarWarsEnemyBase*, Enemy, float, CurrentHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEnemyPostureChanged, AStarWarsEnemyBase*, Enemy, float, CurrentPosture, float, MaxPosture);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyGuardBroken, AStarWarsEnemyBase*, Enemy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnBossPhaseChanged, AStarWarsEnemyBase*, Boss, EBossPhase, PreviousPhase, EBossPhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEnemyDied, AStarWarsEnemyBase*, Enemy, AActor*, Killer);

/**
 * Modular AAA Enemy Character Base for Unreal Engine 5.9.
 * Supports 15+ core archetypes and 20+ modular variants via FEnemyArchetypeConfig,
 * posture/guard bar, frontal shield deflection, Force Stasis state, multi-phase boss transitions (66% / 33% HP),
 * and full interaction with LightsaberCombatComponent (Parry/Block/I-Frames).
 */
UCLASS()
class STARWARSUE59_API AStarWarsEnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	AStarWarsEnemyBase();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ---- Archetype Initialization ----

	UFUNCTION(BlueprintCallable, Category = "Enemy|Archetype")
	void ApplyArchetypeConfig(const FEnemyArchetypeConfig& InConfig);

	UFUNCTION(BlueprintCallable, Category = "Enemy|Archetype")
	void InitializeDefaultConfigForArchetype(EEnemyArchetype InArchetype);

	// ---- Combat Damage & Posture ----

	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	void ReceiveLightsaberHit(
		float HealthDamage,
		float PostureDamage,
		const FVector& HitLocation,
		const FVector& HitDirection,
		AActor* DamageCauser);

	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	void ApplyPostureDamage(float PostureDamage, AActor* InstigatorActor, bool bFromPerfectParry = false);

	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	bool PerformMeleeAttack(AActor* TargetActor, bool bIsUnblockable = false);

	UFUNCTION(BlueprintCallable, Category = "Enemy|Combat")
	bool PerformRangedAttack(AActor* TargetActor);

	// ---- Force Stasis ----

	UFUNCTION(BlueprintCallable, Category = "Enemy|Force")
	void SetForceStasisActive(bool bActive);

	UFUNCTION(BlueprintPure, Category = "Enemy|Force")
	bool IsInForceStasis() const { return bIsInForceStasis; }

	// ---- Queries ----

	UFUNCTION(BlueprintPure, Category = "Enemy|State")
	bool IsAlive() const { return !bIsDead; }

	UFUNCTION(BlueprintPure, Category = "Enemy|State")
	bool IsGuardBroken() const { return bIsGuardBroken; }

	UFUNCTION(BlueprintPure, Category = "Enemy|State")
	float GetHealthPercent() const { return (ArchetypeConfig.MaxHealth > 0.0f) ? (CurrentHealth / ArchetypeConfig.MaxHealth) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Enemy|State")
	float GetPosturePercent() const { return (ArchetypeConfig.MaxPosture > 0.0f) ? (CurrentPosture / ArchetypeConfig.MaxPosture) : 0.0f; }

	UFUNCTION(BlueprintPure, Category = "Enemy|State")
	EBossPhase GetCurrentBossPhase() const { return CurrentBossPhase; }

	UFUNCTION(BlueprintPure, Category = "Enemy|Archetype")
	const FEnemyArchetypeConfig& GetArchetypeConfig() const { return ArchetypeConfig; }

	UFUNCTION(BlueprintPure, Category = "Enemy|Archetype")
	UBehaviorTree* GetBehaviorTree() const { return ArchetypeConfig.BehaviorTreeAsset ? ArchetypeConfig.BehaviorTreeAsset.Get() : DefaultBehaviorTree.Get(); }

public:
	// ---- Configuration & Modular Components ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Archetype")
	FEnemyArchetypeConfig ArchetypeConfig;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|AI")
	TObjectPtr<UBehaviorTree> DefaultBehaviorTree = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy|ModularVisuals")
	TObjectPtr<UStaticMeshComponent> ModularHelmetComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy|ModularVisuals")
	TObjectPtr<UStaticMeshComponent> ModularWeaponComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
	float GuardBreakStaggerSeconds = 2.4f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Combat")
	float PostureRegenDelaySeconds = 2.2f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Montages")
	TObjectPtr<UAnimMontage> GuardBreakMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Montages")
	TObjectPtr<UAnimMontage> BossPhaseTransitionMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy|Montages")
	TObjectPtr<UAnimMontage> DeathMontage = nullptr;

	// ---- Delegates ----

	UPROPERTY(BlueprintAssignable, Category = "Enemy|Events")
	FOnEnemyHealthChanged OnEnemyHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Enemy|Events")
	FOnEnemyPostureChanged OnEnemyPostureChanged;

	UPROPERTY(BlueprintAssignable, Category = "Enemy|Events")
	FOnEnemyGuardBroken OnEnemyGuardBroken;

	UPROPERTY(BlueprintAssignable, Category = "Enemy|Events")
	FOnBossPhaseChanged OnBossPhaseChanged;

	UPROPERTY(BlueprintAssignable, Category = "Enemy|Events")
	FOnEnemyDied OnEnemyDied;

protected:
	void EvaluateBossPhaseTransition();
	void HandleDeath(AActor* Killer);
	void NotifyControllerStateChanged();

private:
	float CurrentHealth = 120.0f;
	float CurrentPosture = 80.0f;
	float TimeSinceLastPostureHit = 0.0f;
	float GuardBreakRemainingSeconds = 0.0f;

	bool bIsGuardBroken = false;
	bool bIsInForceStasis = false;
	bool bIsDead = false;

	EBossPhase CurrentBossPhase = EBossPhase::Phase1;
};

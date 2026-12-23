// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifyState_SaberTrace.h"
#include "Components/ActorComponent.h"
#include "Engine/EngineTypes.h"
#include "LightsaberCombatComponent.generated.h"

class UAnimMontage;
class UDecalComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UNiagaraSystem;
class USkeletalMeshComponent;
class AStarWarsEnemyBase;

UENUM(BlueprintType)
enum class ELightsaberStance : uint8
{
	Single			UMETA(DisplayName = "Single Blade"),
	DoubleBladed	UMETA(DisplayName = "Double-Bladed"),
	DualWield		UMETA(DisplayName = "Dual Wield"),
	Crossguard		UMETA(DisplayName = "Crossguard")
};

UENUM(BlueprintType)
enum class ECombatActionState : uint8
{
	Idle			UMETA(DisplayName = "Idle"),
	LightAttack		UMETA(DisplayName = "Light Attack"),
	HeavyAttack		UMETA(DisplayName = "Heavy Attack"),
	Blocking		UMETA(DisplayName = "Blocking"),
	ParryCounter	UMETA(DisplayName = "Parry Counter"),
	StepDodge		UMETA(DisplayName = "Step Dodge"),
	Roll			UMETA(DisplayName = "Roll"),
	GuardBroken		UMETA(DisplayName = "Guard Broken"),
	StanceSwitch	UMETA(DisplayName = "Stance Switch")
};

UENUM(BlueprintType)
enum class EIncomingAttackDefenseResult : uint8
{
	Hit				UMETA(DisplayName = "Direct Hit"),
	EvadedIFrames	UMETA(DisplayName = "Evaded (I-Frames)"),
	Blocked			UMETA(DisplayName = "Blocked"),
	PerfectParry	UMETA(DisplayName = "Perfect Parry"),
	GuardBroken		UMETA(DisplayName = "Guard Broken")
};

/** Exact frame/millisecond combat timing window (calibrated against 60 FPS reference). */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FCombatFrameWindow
{
	GENERATED_BODY()

	/** Startup wind-up before active hit frames begin (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing", meta = (ClampMin = "0.0"))
	float StartupMs = 117.0f;

	/** Active hit/effect duration (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing", meta = (ClampMin = "16.0"))
	float ActiveMs = 150.0f;

	/** Recovery frames after active window ends (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing", meta = (ClampMin = "0.0"))
	float RecoveryMs = 200.0f;

	/** Offset from start when the next combo input or dodge cancel is accepted (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing", meta = (ClampMin = "0.0"))
	float ComboCancelStartMs = 210.0f;

	/** Base health damage dealt during this window. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Damage", meta = (ClampMin = "0.0"))
	float BaseHealthDamage = 28.0f;

	/** Base posture/guard damage dealt during this window. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Damage", meta = (ClampMin = "0.0"))
	float BasePostureDamage = 22.0f;

	FORCEINLINE float GetStartupSeconds() const { return StartupMs * 0.001f; }
	FORCEINLINE float GetActiveSeconds() const { return ActiveMs * 0.001f; }
	FORCEINLINE float GetRecoverySeconds() const { return RecoveryMs * 0.001f; }
	FORCEINLINE float GetComboCancelSeconds() const { return ComboCancelStartMs * 0.001f; }
	FORCEINLINE float GetTotalSeconds() const { return (StartupMs + ActiveMs + RecoveryMs) * 0.001f; }
	FORCEINLINE int32 GetTotalFramesAt60FPS() const { return FMath::RoundToInt((StartupMs + ActiveMs + RecoveryMs) * 0.06f); }
};

/** Animation montages (with Root Motion enabled) and combat multipliers per lightsaber stance. */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FSaberStanceProfile
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance")
	ELightsaberStance Stance = ELightsaberStance::Single;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Stats", meta = (ClampMin = "0.25"))
	float AttackSpeedMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Stats", meta = (ClampMin = "0.25"))
	float HealthDamageMultiplier = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Stats", meta = (ClampMin = "0.25"))
	float PostureDamageMultiplier = 1.0f;

	/** Multiplier applied to incoming posture drain while blocking (lower is stronger defense). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Stats", meta = (ClampMin = "0.1"))
	float BlockPostureDrainMultiplier = 1.0f;

	/** Blade collision sweep radius in centimeters. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Stats", meta = (ClampMin = "2.0"))
	float BladeSweepRadius = 11.0f;

	/** 4-hit light attack combo montages (Root Motion). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TArray<TObjectPtr<UAnimMontage>> LightComboMontages;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> HeavyAttackMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> ParryCounterMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> BlockImpactMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> GuardBreakMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> StepDodgeMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> RollMontage = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stance|Montages")
	TObjectPtr<UAnimMontage> StanceSwitchMontage = nullptr;
};

/** Tracks a dynamically cooling incandescent saber burn decal on world geometry. */
USTRUCT()
struct FCoolingSaberDecal
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<UDecalComponent> DecalComponent;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial = nullptr;

	float ElapsedSeconds = 0.0f;
	float CoolingDurationSeconds = 4.5f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCombatStateChanged, ECombatActionState, PreviousState, ECombatActionState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStanceChanged, ELightsaberStance, PreviousStance, ELightsaberStance, NewStance);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPlayerPostureChanged, float, CurrentPosture, float, MaxPosture);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnPerfectParryExecuted, AActor*, ParriedAttacker, FVector, ImpactPoint, float, PostureDamageDealt);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FOnSaberEnemyHit, AActor*, HitActor, FVector, ImpactPoint, float, HealthDamage, float, PostureDamage);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnSaberEnvironmentHit, const FHitResult&, HitResult, FVector, BladeVelocity, bool, bSpawnedBurnDecal);

/**
 * AAA Precision Lightsaber Combat Component for Unreal Engine 5.9.
 * Handles 4-hit light combos, heavy attacks, continuous block, configurable Perfect Parry (~180ms),
 * step-dodge & roll i-frames, Root Motion montages, real Hitstop (CustomTimeDilation = 0.05 for 0.06s),
 * sub-stepped blade tracing with Niagara sparks + cooling incandescent decals, and unlockable stances.
 */
UCLASS(ClassGroup = (StarWars), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API ULightsaberCombatComponent : public UActorComponent, public ISaberTraceReceiverInterface
{
	GENERATED_BODY()

public:
	ULightsaberCombatComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ---- Player Combat Inputs ----

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	bool RequestLightAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	bool RequestHeavyAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	void StartBlock();

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	void StopBlock();

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	bool ExecuteStepDodge(FVector DodgeDirection);

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	bool ExecuteRoll(FVector RollDirection);

	UFUNCTION(BlueprintCallable, Category = "Combat|Actions")
	bool ExecuteParryCounter(AActor* TargetActor);

	// ---- Incoming Attack Resolution (Parry / Block / I-Frames) ----

	UFUNCTION(BlueprintCallable, Category = "Combat|Defense")
	EIncomingAttackDefenseResult EvaluateIncomingAttack(
		AActor* Attacker,
		float IncomingHealthDamage,
		float IncomingPostureDamage,
		const FVector& ImpactLocation,
		bool bIsUnblockable = false);

	UFUNCTION(BlueprintPure, Category = "Combat|Defense")
	bool IsInPerfectParryWindow() const;

	UFUNCTION(BlueprintPure, Category = "Combat|Defense")
	bool IsInInvulnerabilityFrames() const;

	UFUNCTION(BlueprintPure, Category = "Combat|Defense")
	bool IsBlocking() const { return CurrentState == ECombatActionState::Blocking; }

	// ---- Saber Trace API (callable from AnimNotifyState_SaberTrace or self-driven) ----

	UFUNCTION(BlueprintCallable, Category = "Combat|Trace")
	void BeginSaberTraceWindow();

	UFUNCTION(BlueprintCallable, Category = "Combat|Trace")
	void TickSaberTraceSubsteps(float DeltaTime, const FVector& CurrentBaseLocation, const FVector& CurrentTipLocation);

	UFUNCTION(BlueprintCallable, Category = "Combat|Trace")
	void EndSaberTraceWindow();

	// ---- ISaberTraceReceiverInterface (Direct bridge from UAnimNotifyState_SaberTrace) ----

	virtual void OnSaberTraceWindowBegin_Implementation(FName AttackTag, float DamageMultiplier) override;
	virtual void OnSaberTraceHitDetected_Implementation(const FSaberTraceHitPayload& HitPayload) override;
	virtual void OnSaberTraceWindowEnd_Implementation(FName AttackTag) override;

	// ---- Hitstop ----

	UFUNCTION(BlueprintCallable, Category = "Combat|Feel")
	void TriggerHitstop(AActor* SecondaryActor = nullptr, float Dilation = 0.05f, float DurationSeconds = 0.06f);

	// ---- Stances & Skill Tree Integration ----

	UFUNCTION(BlueprintCallable, Category = "Combat|Stances")
	bool SwitchStance(ELightsaberStance NewStance);

	UFUNCTION(BlueprintCallable, Category = "Combat|Stances")
	bool CycleUnlockedStance();

	UFUNCTION(BlueprintCallable, Category = "Combat|Stances")
	void UnlockStance(ELightsaberStance StanceToUnlock);

	UFUNCTION(BlueprintPure, Category = "Combat|Stances")
	bool IsStanceUnlocked(ELightsaberStance Stance) const;

	UFUNCTION(BlueprintPure, Category = "Combat|Stances")
	ELightsaberStance GetCurrentStance() const { return CurrentStance; }

	UFUNCTION(BlueprintCallable, Category = "Combat|Progression")
	void ApplySkillModifiers(float BonusDamageMultiplier, float BonusParryWindowMs, float BonusMaxPosture);

	// ---- Queries ----

	UFUNCTION(BlueprintPure, Category = "Combat|State")
	ECombatActionState GetCombatState() const { return CurrentState; }

	UFUNCTION(BlueprintPure, Category = "Combat|State")
	int32 GetCurrentComboIndex() const { return CurrentComboIndex; }

	UFUNCTION(BlueprintPure, Category = "Combat|State")
	float GetCurrentPosture() const { return CurrentPosture; }

	UFUNCTION(BlueprintPure, Category = "Combat|State")
	float GetMaxPosture() const { return MaxPosture; }

	UFUNCTION(BlueprintPure, Category = "Combat|State")
	bool IsSaberIgnited() const { return bIsSaberIgnited; }

	UFUNCTION(BlueprintCallable, Category = "Combat|State")
	void SetSaberIgnited(bool bIgnited);

public:
	// ---- Delegates ----

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnCombatStateChanged OnCombatStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnStanceChanged OnStanceChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnPlayerPostureChanged OnPlayerPostureChanged;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnPerfectParryExecuted OnPerfectParryExecuted;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnSaberEnemyHit OnSaberEnemyHit;

	UPROPERTY(BlueprintAssignable, Category = "Combat|Events")
	FOnSaberEnvironmentHit OnSaberEnvironmentHit;

	// ---- Configurable Combat Parameters ----

	/** 4-hit light attack timing windows in milliseconds/frames. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing")
	TArray<FCombatFrameWindow> LightComboWindows;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing")
	FCombatFrameWindow HeavyAttackWindow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Timing")
	FCombatFrameWindow ParryCounterWindow;

	/** Perfect parry window before impact in milliseconds (~180ms default, ~11 frames at 60 FPS). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Parry", meta = (ClampMin = "50.0", ClampMax = "400.0"))
	float PerfectParryWindowMs = 180.0f;

	/** Posture damage inflicted on an attacker when perfectly parried (breaks posture on standard enemies). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Parry", meta = (ClampMin = "10.0"))
	float PerfectParryAttackerPostureDamage = 85.0f;

	/** Time window after a Perfect Parry during which pressing Light/Heavy triggers the Parry Counter. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Parry", meta = (ClampMin = "0.1"))
	float ParryCounterOpportunitySeconds = 1.15f;

	/** Step-dodge timing & i-frame parameters (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float StepDodgeIFrameStartMs = 33.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float StepDodgeIFrameDurationMs = 233.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float StepDodgeTotalDurationMs = 367.0f;

	/** Roll timing & i-frame parameters (milliseconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float RollIFrameStartMs = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float RollIFrameDurationMs = 333.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Evasion")
	float RollTotalDurationMs = 550.0f;

	/** Hitstop defaults (CustomTimeDilation = 0.05f for 0.06f seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Hitstop")
	float DefaultHitstopTimeDilation = 0.05f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Hitstop")
	float DefaultHitstopDurationSeconds = 0.06f;

	/** Posture / Guard bar configuration. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Posture")
	float MaxPosture = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Posture")
	float PostureRegenPerSecond = 26.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Posture")
	float PostureRegenDelaySeconds = 1.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Posture")
	float GuardBreakRecoverySeconds = 1.1f;

	/** Socket names on owner skeletal mesh (or saber mesh) for sub-stepped blade tracing. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Trace")
	FName SaberBaseSocketName = TEXT("Saber_Base");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Trace")
	FName SaberTipSocketName = TEXT("Saber_Tip");

	/** Minimum sub-steps per tick between previous and current saber positions. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Trace", meta = (ClampMin = "1", ClampMax = "16"))
	int32 MinTraceSubsteps = 4;

	/** Max distance (cm) allowed per sub-step before subdividing further to prevent tunneling. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Trace", meta = (ClampMin = "5.0"))
	float MaxStepDistanceCm = 18.0f;

	/** Minimum spacing (cm) between spawned burn decals along a single cut. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX", meta = (ClampMin = "2.0"))
	float MinDecalSpacingCm = 10.0f;

	/** Niagara system for metallic/rock sparks on saber impact. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX")
	TObjectPtr<UNiagaraSystem> SaberSparkNiagaraSystem = nullptr;

	/** Base decal material with scalar parameter 'HeatIntensity' (1.0 incandescent -> 0.0 cooled slag). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX")
	TObjectPtr<UMaterialInterface> SaberBurnDecalMaterial = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX")
	FVector SaberBurnDecalSize = FVector(12.0f, 18.0f, 18.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX")
	float DecalCoolingDurationSeconds = 4.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|EnvironmentVFX")
	FName DecalHeatParameterName = TEXT("HeatIntensity");

	/** Stance profiles keyed by ELightsaberStance. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat|Stances")
	TMap<ELightsaberStance, FSaberStanceProfile> StanceProfiles;

protected:
	void InitializeDefaultWindowsAndStances();
	void SetCombatState(ECombatActionState NewState);
	void ExecuteComboStep(int32 StepIndex);
	void PlayRootMotionMontage(UAnimMontage* Montage, float PlayRate = 1.0f);
	const FSaberStanceProfile& GetActiveStanceProfile() const;

	void ProcessBladeHit(const FHitResult& Hit, const FVector& BladeVelocity);
	void SpawnEnvironmentBurnAndSparks(const FHitResult& Hit, const FVector& BladeVelocity);
	void UpdateCoolingDecals(float DeltaTime);
	void UpdatePostureRegeneration(float DeltaTime);
	void UpdateActionTimers(float DeltaTime);
	void RestoreHitstopDilation();
	bool ResolveSaberSocketLocations(FVector& OutBase, FVector& OutTip) const;

private:
	ECombatActionState CurrentState = ECombatActionState::Idle;
	ELightsaberStance CurrentStance = ELightsaberStance::Single;
	TSet<ELightsaberStance> UnlockedStances;

	bool bIsSaberIgnited = true;
	int32 CurrentComboIndex = 0;
	bool bQueuedLightAttack = false;
	bool bQueuedHeavyAttack = false;

	float ActionElapsedSeconds = 0.0f;
	FCombatFrameWindow ActiveWindow;

	float CurrentPosture = 100.0f;
	float TimeSinceLastPostureLoss = 0.0f;

	/** Timestamp when block was pressed (used to evaluate PerfectParryWindowMs). */
	double BlockStartWorldTime = -10.0;

	/** Timestamp until which Parry Counter is available. */
	double ParryCounterExpireWorldTime = -10.0;
	TWeakObjectPtr<AActor> LastParriedAttacker;

	/** Evasion i-frame tracking. */
	float ActiveEvasionIFrameStartSec = 0.0f;
	float ActiveEvasionIFrameEndSec = 0.0f;
	float ActiveEvasionTotalSec = 0.0f;

	/** Saber trace state. */
	bool bSaberTraceActive = false;
	bool bHasPreviousTraceSample = false;
	FVector PrevSaberBase = FVector::ZeroVector;
	FVector PrevSaberTip = FVector::ZeroVector;
	FVector LastDecalSpawnLocation = FVector(FLT_MAX);
	TSet<TWeakObjectPtr<AActor>> HitActorsThisSwing;

	/** Active cooling burn decals. */
	UPROPERTY()
	TArray<FCoolingSaberDecal> CoolingDecals;

	/** Hitstop timer and tracked secondary actor. */
	FTimerHandle HitstopTimerHandle;
	TWeakObjectPtr<AActor> HitstopSecondaryActor;

	/** Skill tree cumulative modifiers. */
	float SkillBonusDamageMultiplier = 1.0f;
	float SkillBonusParryWindowMs = 0.0f;
};

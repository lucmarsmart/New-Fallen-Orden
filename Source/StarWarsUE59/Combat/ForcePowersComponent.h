// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ForcePowersComponent.generated.h"

class UNiagaraSystem;

UENUM(BlueprintType)
enum class EForcePowerType : uint8
{
	ForcePush	UMETA(DisplayName = "Force Push"),
	ForcePull	UMETA(DisplayName = "Force Pull"),
	ForceSlow	UMETA(DisplayName = "Force Slow / Stasis"),
	ForceSlam	UMETA(DisplayName = "Force Slam")
};

USTRUCT()
struct FActiveForceSlowTarget
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<AActor> TargetActor;

	float OriginalTimeDilation = 1.0f;
	float RemainingSeconds = 0.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnForceChanged, float, CurrentForce, float, MaxForce);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_FiveParams(FOnForcePowerExecuted, EForcePowerType, PowerType, FVector, Origin, FVector, Direction, float, Radius, float, Intensity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnForceDepleted, EForcePowerType, AttemptedPower);

/**
 * AAA Force Powers Component for Unreal Engine 5.9.
 * Implements Force Push, Force Pull, Force Slow/Stasis, and Force Slam with Force energy management,
 * real Chaos/PhysX radial & linear impulses, enemy posture/stasis integration, and Niagara distortion events.
 */
UCLASS(ClassGroup = (StarWars), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API UForcePowersComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UForcePowersComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ---- Core Force Powers ----

	UFUNCTION(BlueprintCallable, Category = "Force|Powers")
	bool ExecuteForcePush();

	UFUNCTION(BlueprintCallable, Category = "Force|Powers")
	bool ExecuteForcePull(AActor* PreferredTarget = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Force|Powers")
	bool ExecuteForceSlow();

	UFUNCTION(BlueprintCallable, Category = "Force|Powers")
	bool ExecuteForceSlam();

	// ---- Force Bar & Progression ----

	UFUNCTION(BlueprintCallable, Category = "Force|Energy")
	bool ConsumeForce(float Amount, EForcePowerType PowerType);

	UFUNCTION(BlueprintCallable, Category = "Force|Energy")
	void RestoreForceFromMeleeHit(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Force|Progression")
	void UnlockForcePower(EForcePowerType PowerType);

	UFUNCTION(BlueprintPure, Category = "Force|Progression")
	bool IsForcePowerUnlocked(EForcePowerType PowerType) const;

	UFUNCTION(BlueprintCallable, Category = "Force|Progression")
	void ApplySkillModifiers(float BonusMaxForce, float BonusPowerStrengthMultiplier, float CooldownReductionMultiplier);

	UFUNCTION(BlueprintPure, Category = "Force|Energy")
	float GetCurrentForce() const { return CurrentForce; }

	UFUNCTION(BlueprintPure, Category = "Force|Energy")
	float GetMaxForce() const { return MaxForce; }

	UFUNCTION(BlueprintPure, Category = "Force|Energy")
	bool IsPowerOnCooldown(EForcePowerType PowerType) const;

public:
	// ---- Delegates (for Niagara Distortion, MetaSounds & HUD) ----

	UPROPERTY(BlueprintAssignable, Category = "Force|Events")
	FOnForceChanged OnForceChanged;

	UPROPERTY(BlueprintAssignable, Category = "Force|Events")
	FOnForcePowerExecuted OnForcePowerExecuted;

	UPROPERTY(BlueprintAssignable, Category = "Force|Events")
	FOnForceDepleted OnForceDepleted;

	// ---- Force Bar Settings ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Energy")
	float MaxForce = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Energy")
	float PassiveRegenPerSecond = 8.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Energy")
	float RegenDelayAfterUseSeconds = 2.0f;

	// ---- Force Push Settings ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushForceCost = 22.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushRangeCm = 950.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushConeHalfAngleDeg = 42.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushImpulseStrength = 1450.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushPostureDamage = 55.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Push")
	float PushCooldownSeconds = 1.2f;

	// ---- Force Pull Settings ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Pull")
	float PullForceCost = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Pull")
	float PullRangeCm = 1400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Pull")
	float PullConeHalfAngleDeg = 32.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Pull")
	float PullImpulseStrength = 1250.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Pull")
	float PullCooldownSeconds = 1.4f;

	// ---- Force Slow / Stasis Settings ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slow")
	float SlowForceCost = 35.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slow")
	float SlowRadiusCm = 750.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slow")
	float SlowTimeDilation = 0.12f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slow")
	float SlowDurationSeconds = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slow")
	float SlowCooldownSeconds = 6.5f;

	// ---- Force Slam Settings ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamForceCost = 40.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamRadiusCm = 680.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamDownwardImpulse = 1950.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamHealthDamage = 58.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamPostureDamage = 85.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|Slam")
	float SlamCooldownSeconds = 4.5f;

	/** Optional Niagara Distortion system spawned directly when powers fire. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Force|VFX")
	TObjectPtr<UNiagaraSystem> ForceDistortionNiagaraSystem = nullptr;

protected:
	void UpdateActiveSlowTargets(float DeltaTime);
	void RestoreAllSlowTargets();
	void SpawnForceDistortionFX(const FVector& Origin, const FRotator& Rotation, float Scale) const;
	void StartCooldown(EForcePowerType PowerType, float BaseDuration);
	AActor* FindBestPullTarget(const FVector& Origin, const FVector& Forward) const;

private:
	float CurrentForce = 100.0f;
	float TimeSinceLastForceUse = 0.0f;

	float SkillStrengthMultiplier = 1.0f;
	float SkillCooldownMultiplier = 1.0f;

	TSet<EForcePowerType> UnlockedPowers;
	TMap<EForcePowerType, double> CooldownEndTimes;

	UPROPERTY()
	TArray<FActiveForceSlowTarget> ActiveSlowTargets;
};

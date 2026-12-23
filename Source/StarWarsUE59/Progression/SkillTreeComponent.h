// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Combat/ForcePowersComponent.h"
#include "Combat/LightsaberCombatComponent.h"
#include "Components/ActorComponent.h"
#include "GameFramework/SaveGame.h"
#include "SkillTreeComponent.generated.h"

UENUM(BlueprintType)
enum class ESkillBranch : uint8
{
	Lightsaber	UMETA(DisplayName = "Lightsaber Mastery"),
	ForcePowers	UMETA(DisplayName = "Force Powers"),
	Survival	UMETA(DisplayName = "Survival & Resilience")
};

/** Definition of a single unlockable skill node in the 3-branch Jedi Skill Tree. */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FSkillNodeDefinition
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FName SkillId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	ESkillBranch Branch = ESkillBranch::Lightsaber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FText Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill", meta = (ClampMin = "1"))
	int32 SkillPointCost = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TArray<FName> PrerequisiteSkillIds;

	// ---- Dynamic Unlocks & Stat Modifiers ----

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Unlocks")
	bool bUnlocksSaberStance = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Unlocks", meta = (EditCondition = "bUnlocksSaberStance"))
	ELightsaberStance StanceToUnlock = ELightsaberStance::Single;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Unlocks")
	bool bUnlocksForcePower = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Unlocks", meta = (EditCondition = "bUnlocksForcePower"))
	EForcePowerType ForcePowerToUnlock = EForcePowerType::ForcePush;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Unlocks")
	FName UnlockedComboOrAnimationTag = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusSaberDamagePercent = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusParryWindowMs = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusMaxPosture = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusMaxForce = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusForceStrengthPercent = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float ForceCooldownReductionPercent = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|Modifiers")
	float BonusMaxHealth = 0.0f;
};

/** Persistent SaveGame payload for the Jedi Skill Tree. */
UCLASS()
class STARWARSUE59_API USkillTreeSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveGame")
	int32 SaveVersion = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveGame")
	int32 AvailableSkillPoints = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveGame")
	float CurrentExperience = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "SaveGame")
	TArray<FName> UnlockedSkillIds;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkillUnlocked, FName, SkillId, const FSkillNodeDefinition&, SkillDef);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkillPointsChanged, int32, AvailableSkillPoints, float, CurrentExperienceProgress);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSurvivalStatsUpdated, float, TotalBonusMaxHealth, float, TotalBonusMaxPosture);

/**
 * AAA 3-Branch Jedi Skill Tree Component (Lightsaber, ForcePowers, Survival).
 * Manages XP, skill points, prerequisite validation, dynamic unlocking of stances/combos/Force powers/stats,
 * and SaveGame serialization.
 */
UCLASS(ClassGroup = (StarWars), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API USkillTreeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USkillTreeComponent();

	virtual void BeginPlay() override;

	// ---- Progression & Unlocking ----

	UFUNCTION(BlueprintCallable, Category = "Progression|XP")
	void AddExperience(float XPAmount);

	UFUNCTION(BlueprintCallable, Category = "Progression|SkillPoints")
	void GrantSkillPoints(int32 PointsToAdd);

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	bool CanUnlockSkill(FName SkillId) const;

	UFUNCTION(BlueprintCallable, Category = "Progression|Skills")
	bool TryUnlockSkill(FName SkillId);

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	bool IsSkillUnlocked(FName SkillId) const;

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	bool HasUnlockedComboTag(FName ComboTag) const;

	UFUNCTION(BlueprintCallable, Category = "Progression|Skills")
	void RecalculateAndApplyAllModifiers();

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	TArray<FSkillNodeDefinition> GetSkillsByBranch(ESkillBranch Branch) const;

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	int32 GetAvailableSkillPoints() const { return AvailableSkillPoints; }

	UFUNCTION(BlueprintPure, Category = "Progression|Skills")
	float GetExperienceProgressNormalized() const { return (XPPerSkillPoint > 0.0f) ? (CurrentExperience / XPPerSkillPoint) : 0.0f; }

	// ---- SaveGame Serialization ----

	UFUNCTION(BlueprintCallable, Category = "Progression|SaveGame")
	bool SaveSkillTreeToSlot(const FString& SlotName = TEXT("StarWarsUE59_SkillTree"), int32 UserIndex = 0) const;

	UFUNCTION(BlueprintCallable, Category = "Progression|SaveGame")
	bool LoadSkillTreeFromSlot(const FString& SlotName = TEXT("StarWarsUE59_SkillTree"), int32 UserIndex = 0);

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression|Config")
	float XPPerSkillPoint = 500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Progression|Config")
	TArray<FSkillNodeDefinition> SkillCatalog;

	UPROPERTY(BlueprintAssignable, Category = "Progression|Events")
	FOnSkillUnlocked OnSkillUnlocked;

	UPROPERTY(BlueprintAssignable, Category = "Progression|Events")
	FOnSkillPointsChanged OnSkillPointsChanged;

	UPROPERTY(BlueprintAssignable, Category = "Progression|Events")
	FOnSurvivalStatsUpdated OnSurvivalStatsUpdated;

protected:
	void PopulateDefaultSkillCatalog();
	const FSkillNodeDefinition* FindSkillDefinition(FName SkillId) const;

private:
	int32 AvailableSkillPoints = 1;
	float CurrentExperience = 0.0f;

	TSet<FName> UnlockedSkillIds;
	TSet<FName> UnlockedComboTags;
};

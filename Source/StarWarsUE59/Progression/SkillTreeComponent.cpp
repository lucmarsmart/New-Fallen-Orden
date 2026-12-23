// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "Progression/SkillTreeComponent.h"

#include "Kismet/GameplayStatics.h"
#include "StarWarsUE59.h"

USkillTreeComponent::USkillTreeComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	PopulateDefaultSkillCatalog();
}

void USkillTreeComponent::BeginPlay()
{
	Super::BeginPlay();
	RecalculateAndApplyAllModifiers();
}

void USkillTreeComponent::PopulateDefaultSkillCatalog()
{
	SkillCatalog.Reset();

	// ---- BRANCH 1: LIGHTSABER MASTERY ----
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("LS_PrecisionParry");
		Node.Branch = ESkillBranch::Lightsaber;
		Node.DisplayName = FText::FromString(TEXT("Precision Parry"));
		Node.Description = FText::FromString(TEXT("Extends the Perfect Parry window by +35ms and increases saber damage by 10%."));
		Node.SkillPointCost = 1;
		Node.BonusParryWindowMs = 35.0f;
		Node.BonusSaberDamagePercent = 0.10f;
		Node.UnlockedComboOrAnimationTag = TEXT("Anim.Counter.EnhancedParry");
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("LS_DoubleBladedStance");
		Node.Branch = ESkillBranch::Lightsaber;
		Node.DisplayName = FText::FromString(TEXT("Double-Bladed Stance"));
		Node.Description = FText::FromString(TEXT("Unlocks the Double-Bladed lightsaber stance for crowd control and multi-blaster deflection."));
		Node.SkillPointCost = 1;
		Node.PrerequisiteSkillIds.Add(TEXT("LS_PrecisionParry"));
		Node.bUnlocksSaberStance = true;
		Node.StanceToUnlock = ELightsaberStance::DoubleBladed;
		Node.UnlockedComboOrAnimationTag = TEXT("Combo.DoubleBladed.Vortex");
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("LS_DualWieldStance");
		Node.Branch = ESkillBranch::Lightsaber;
		Node.DisplayName = FText::FromString(TEXT("Dual-Wield Stance"));
		Node.Description = FText::FromString(TEXT("Unlocks the high-speed Dual-Wield stance with cancelable flurry chains."));
		Node.SkillPointCost = 2;
		Node.PrerequisiteSkillIds.Add(TEXT("LS_PrecisionParry"));
		Node.bUnlocksSaberStance = true;
		Node.StanceToUnlock = ELightsaberStance::DualWield;
		Node.UnlockedComboOrAnimationTag = TEXT("Combo.DualWield.SplitFlurry");
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("LS_CrossguardStance");
		Node.Branch = ESkillBranch::Lightsaber;
		Node.DisplayName = FText::FromString(TEXT("Crossguard Stance"));
		Node.Description = FText::FromString(TEXT("Unlocks the heavy Crossguard stance dealing devastating posture damage and +18% saber damage."));
		Node.SkillPointCost = 2;
		Node.PrerequisiteSkillIds.Add(TEXT("LS_DoubleBladedStance"));
		Node.bUnlocksSaberStance = true;
		Node.StanceToUnlock = ELightsaberStance::Crossguard;
		Node.BonusSaberDamagePercent = 0.18f;
		Node.UnlockedComboOrAnimationTag = TEXT("Combo.Crossguard.SunderingStrike");
		SkillCatalog.Add(Node);
	}

	// ---- BRANCH 2: FORCE POWERS ----
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("FP_AttunedReservoir");
		Node.Branch = ESkillBranch::ForcePowers;
		Node.DisplayName = FText::FromString(TEXT("Attuned Reservoir"));
		Node.Description = FText::FromString(TEXT("Expands maximum Force energy by +35."));
		Node.SkillPointCost = 1;
		Node.BonusMaxForce = 35.0f;
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("FP_HowlingPush");
		Node.Branch = ESkillBranch::ForcePowers;
		Node.DisplayName = FText::FromString(TEXT("Howling Push & Pull"));
		Node.Description = FText::FromString(TEXT("Boosts Force Push & Pull impulse and posture break power by +30%."));
		Node.SkillPointCost = 1;
		Node.PrerequisiteSkillIds.Add(TEXT("FP_AttunedReservoir"));
		Node.bUnlocksForcePower = true;
		Node.ForcePowerToUnlock = EForcePowerType::ForcePull;
		Node.BonusForceStrengthPercent = 0.30f;
		Node.UnlockedComboOrAnimationTag = TEXT("Force.Push.MassWave");
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("FP_StasisMastery");
		Node.Branch = ESkillBranch::ForcePowers;
		Node.DisplayName = FText::FromString(TEXT("Stasis Mastery"));
		Node.Description = FText::FromString(TEXT("Extends Force Slow duration and reduces all Force cooldowns by 15%."));
		Node.SkillPointCost = 2;
		Node.PrerequisiteSkillIds.Add(TEXT("FP_AttunedReservoir"));
		Node.bUnlocksForcePower = true;
		Node.ForcePowerToUnlock = EForcePowerType::ForceSlow;
		Node.BonusForceStrengthPercent = 0.20f;
		Node.ForceCooldownReductionPercent = 0.15f;
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("FP_CrushingSlam");
		Node.Branch = ESkillBranch::ForcePowers;
		Node.DisplayName = FText::FromString(TEXT("Crushing Force Slam"));
		Node.Description = FText::FromString(TEXT("Unlocks empowered Force Slam shockwave (+25% Force power, -10% cooldown)."));
		Node.SkillPointCost = 2;
		Node.PrerequisiteSkillIds.Add(TEXT("FP_HowlingPush"));
		Node.bUnlocksForcePower = true;
		Node.ForcePowerToUnlock = EForcePowerType::ForceSlam;
		Node.BonusForceStrengthPercent = 0.25f;
		Node.ForceCooldownReductionPercent = 0.10f;
		Node.UnlockedComboOrAnimationTag = TEXT("Force.Slam.Seismic");
		SkillCatalog.Add(Node);
	}

	// ---- BRANCH 3: SURVIVAL & RESILIENCE ----
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("SV_JediResilience");
		Node.Branch = ESkillBranch::Survival;
		Node.DisplayName = FText::FromString(TEXT("Jedi Resilience"));
		Node.Description = FText::FromString(TEXT("Increases maximum Health by +30 and maximum Posture by +25."));
		Node.SkillPointCost = 1;
		Node.BonusMaxHealth = 30.0f;
		Node.BonusMaxPosture = 25.0f;
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("SV_EvasiveInstinct");
		Node.Branch = ESkillBranch::Survival;
		Node.DisplayName = FText::FromString(TEXT("Evasive Instinct"));
		Node.Description = FText::FromString(TEXT("Grants +25 Max Posture and unlocks kinetic step-dodge follow-up strikes."));
		Node.SkillPointCost = 1;
		Node.PrerequisiteSkillIds.Add(TEXT("SV_JediResilience"));
		Node.BonusMaxPosture = 25.0f;
		Node.UnlockedComboOrAnimationTag = TEXT("Combo.Dodge.KineticStrike");
		SkillCatalog.Add(Node);
	}
	{
		FSkillNodeDefinition Node;
		Node.SkillId = TEXT("SV_BattleMeditation");
		Node.Branch = ESkillBranch::Survival;
		Node.DisplayName = FText::FromString(TEXT("Battle Meditation"));
		Node.Description = FText::FromString(TEXT("Increases Max Health by +50, Max Force by +25, and Max Posture by +30."));
		Node.SkillPointCost = 2;
		Node.PrerequisiteSkillIds.Add(TEXT("SV_EvasiveInstinct"));
		Node.BonusMaxHealth = 50.0f;
		Node.BonusMaxForce = 25.0f;
		Node.BonusMaxPosture = 30.0f;
		SkillCatalog.Add(Node);
	}
}

void USkillTreeComponent::AddExperience(float XPAmount)
{
	if (XPAmount <= 0.0f || XPPerSkillPoint <= 0.0f)
	{
		return;
	}

	CurrentExperience += XPAmount;
	while (CurrentExperience >= XPPerSkillPoint)
	{
		CurrentExperience -= XPPerSkillPoint;
		++AvailableSkillPoints;
	}

	OnSkillPointsChanged.Broadcast(AvailableSkillPoints, GetExperienceProgressNormalized());
}

void USkillTreeComponent::GrantSkillPoints(int32 PointsToAdd)
{
	if (PointsToAdd <= 0)
	{
		return;
	}

	AvailableSkillPoints += PointsToAdd;
	OnSkillPointsChanged.Broadcast(AvailableSkillPoints, GetExperienceProgressNormalized());
}

bool USkillTreeComponent::CanUnlockSkill(FName SkillId) const
{
	if (IsSkillUnlocked(SkillId))
	{
		return false;
	}

	const FSkillNodeDefinition* Def = FindSkillDefinition(SkillId);
	if (!Def || AvailableSkillPoints < Def->SkillPointCost)
	{
		return false;
	}

	for (const FName& PrereqId : Def->PrerequisiteSkillIds)
	{
		if (!UnlockedSkillIds.Contains(PrereqId))
		{
			return false;
		}
	}

	return true;
}

bool USkillTreeComponent::TryUnlockSkill(FName SkillId)
{
	if (!CanUnlockSkill(SkillId))
	{
		return false;
	}

	const FSkillNodeDefinition* Def = FindSkillDefinition(SkillId);
	if (!Def)
	{
		return false;
	}

	AvailableSkillPoints -= Def->SkillPointCost;
	UnlockedSkillIds.Add(SkillId);

	RecalculateAndApplyAllModifiers();

	OnSkillUnlocked.Broadcast(SkillId, *Def);
	OnSkillPointsChanged.Broadcast(AvailableSkillPoints, GetExperienceProgressNormalized());

	UE_LOG(LogStarWarsProgression, Log, TEXT("Unlocked skill '%s' (%d points remaining)."), *SkillId.ToString(), AvailableSkillPoints);
	return true;
}

bool USkillTreeComponent::IsSkillUnlocked(FName SkillId) const
{
	return UnlockedSkillIds.Contains(SkillId);
}

bool USkillTreeComponent::HasUnlockedComboTag(FName ComboTag) const
{
	return UnlockedComboTags.Contains(ComboTag);
}

void USkillTreeComponent::RecalculateAndApplyAllModifiers()
{
	float TotalSaberDmgMult = 1.0f;
	float TotalParryBonusMs = 0.0f;
	float TotalBonusPosture = 0.0f;
	float TotalBonusForce = 0.0f;
	float TotalForceStrengthMult = 1.0f;
	float TotalCooldownReduction = 0.0f;
	float TotalBonusHealth = 0.0f;

	UnlockedComboTags.Reset();

	ULightsaberCombatComponent* CombatComp = GetOwner() ? GetOwner()->FindComponentByClass<ULightsaberCombatComponent>() : nullptr;
	UForcePowersComponent* ForceComp = GetOwner() ? GetOwner()->FindComponentByClass<UForcePowersComponent>() : nullptr;

	for (const FName& SkillId : UnlockedSkillIds)
	{
		const FSkillNodeDefinition* Def = FindSkillDefinition(SkillId);
		if (!Def)
		{
			continue;
		}

		TotalSaberDmgMult += Def->BonusSaberDamagePercent;
		TotalParryBonusMs += Def->BonusParryWindowMs;
		TotalBonusPosture += Def->BonusMaxPosture;
		TotalBonusForce += Def->BonusMaxForce;
		TotalForceStrengthMult += Def->BonusForceStrengthPercent;
		TotalCooldownReduction += Def->ForceCooldownReductionPercent;
		TotalBonusHealth += Def->BonusMaxHealth;

		if (!Def->UnlockedComboOrAnimationTag.IsNone())
		{
			UnlockedComboTags.Add(Def->UnlockedComboOrAnimationTag);
		}

		if (Def->bUnlocksSaberStance && CombatComp)
		{
			CombatComp->UnlockStance(Def->StanceToUnlock);
		}
		if (Def->bUnlocksForcePower && ForceComp)
		{
			ForceComp->UnlockForcePower(Def->ForcePowerToUnlock);
		}
	}

	if (CombatComp)
	{
		CombatComp->ApplySkillModifiers(TotalSaberDmgMult, TotalParryBonusMs, TotalBonusPosture);
	}
	if (ForceComp)
	{
		const float CooldownMult = FMath::Clamp(1.0f - TotalCooldownReduction, 0.45f, 1.0f);
		ForceComp->ApplySkillModifiers(TotalBonusForce, TotalForceStrengthMult, CooldownMult);
	}

	OnSurvivalStatsUpdated.Broadcast(TotalBonusHealth, TotalBonusPosture);
}

TArray<FSkillNodeDefinition> USkillTreeComponent::GetSkillsByBranch(ESkillBranch Branch) const
{
	TArray<FSkillNodeDefinition> Filtered;
	for (const FSkillNodeDefinition& Def : SkillCatalog)
	{
		if (Def.Branch == Branch)
		{
			Filtered.Add(Def);
		}
	}
	return Filtered;
}

bool USkillTreeComponent::SaveSkillTreeToSlot(const FString& SlotName, int32 UserIndex) const
{
	USkillTreeSaveGame* SaveObj = Cast<USkillTreeSaveGame>(UGameplayStatics::CreateSaveGameObject(USkillTreeSaveGame::StaticClass()));
	if (!SaveObj)
	{
		return false;
	}

	SaveObj->AvailableSkillPoints = AvailableSkillPoints;
	SaveObj->CurrentExperience = CurrentExperience;
	SaveObj->UnlockedSkillIds = UnlockedSkillIds.Array();

	const bool bSaved = UGameplayStatics::SaveGameToSlot(SaveObj, SlotName, UserIndex);
	UE_LOG(LogStarWarsProgression, Log, TEXT("Saved SkillTree to slot '%s' (Success=%d, Unlocked=%d)."), *SlotName, bSaved ? 1 : 0, SaveObj->UnlockedSkillIds.Num());
	return bSaved;
}

bool USkillTreeComponent::LoadSkillTreeFromSlot(const FString& SlotName, int32 UserIndex)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
	{
		return false;
	}

	const USkillTreeSaveGame* Loaded = Cast<USkillTreeSaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex));
	if (!Loaded)
	{
		return false;
	}

	AvailableSkillPoints = Loaded->AvailableSkillPoints;
	CurrentExperience = Loaded->CurrentExperience;
	UnlockedSkillIds = TSet<FName>(Loaded->UnlockedSkillIds);

	RecalculateAndApplyAllModifiers();
	OnSkillPointsChanged.Broadcast(AvailableSkillPoints, GetExperienceProgressNormalized());

	UE_LOG(LogStarWarsProgression, Log, TEXT("Loaded SkillTree from slot '%s' (Unlocked=%d, Points=%d)."), *SlotName, UnlockedSkillIds.Num(), AvailableSkillPoints);
	return true;
}

const FSkillNodeDefinition* USkillTreeComponent::FindSkillDefinition(FName SkillId) const
{
	return SkillCatalog.FindByPredicate([SkillId](const FSkillNodeDefinition& Def)
	{
		return Def.SkillId == SkillId;
	});
}

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/StarWarsGameInstance.h"
#include "MinimalHUDWidget.generated.h"

class UProgressBar;
class UTextBlock;
class UImage;
class UWidget;
class UPanelWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHUDStatUpdated, float, CurrentValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHUDStanceUpdated, ESaberStanceUI, ActiveStance);

/**
 * Minimalist AAA HUD Widget (inspired by Star Wars Jedi: Survivor):
 * - Reactive delegate-driven updates (no polling of gameplay components)
 * - Displays ONLY essential combat telemetry:
 *     1. Player Health (+ smooth delayed damage-trail ghost bar)
 *     2. Player Force bar
 *     3. Player Guard / Posture bar (with guard-break flash state)
 *     4. Active Lightsaber Stance indicator + Stim charges
 *     5. Current Boss Health, Posture & Phase bar (auto-hidden outside boss fights)
 * - Auto-fades out-of-combat to preserve 100% cinematic screen clarity
 */
UCLASS(Abstract, Blueprintable)
class STARWARSUE59_API UMinimalHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Reactive update for Player Health (0..Max) */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Player")
	void UpdatePlayerHealth(float CurrentHealth, float MaxHealth);

	/** Reactive update for Player Force energy (0..Max) */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Player")
	void UpdatePlayerForce(float CurrentForce, float MaxForce);

	/** Reactive update for Player Guard/Posture meter */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Player")
	void UpdatePlayerPosture(float CurrentPosture, float MaxPosture, bool bIsGuardBroken = false);

	/** Reactive update for Active & Secondary Lightsaber Stance */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Player")
	void UpdateSaberStance(ESaberStanceUI ActiveStance, ESaberStanceUI SecondaryStance = ESaberStanceUI::DoubleBladed);

	/** Reactive update for healing Stim canisters */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Player")
	void UpdateStimCharges(int32 CurrentCharges, int32 MaxCharges);

	/** Activates the Boss HUD header bar when entering a multi-phase boss arena */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Boss")
	void ShowBossBar(const FText& BossName, const FText& BossSubtitle, float MaxHealth, float MaxPosture);

	/** Updates Boss Health & delayed ghost damage trail */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Boss")
	void UpdateBossHealth(float CurrentHealth, float MaxHealth);

	/** Updates Boss Posture/Guard bar */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Boss")
	void UpdateBossPosture(float CurrentPosture, float MaxPosture);

	/** Updates Boss Phase indicator (Phase 1 / 2 / 3) */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Boss")
	void UpdateBossPhase(int32 NewPhaseIndex);

	/** Smoothly hides the Boss HUD bar after victory or disengage */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Boss")
	void HideBossBar();

	/** Controls minimalist out-of-combat HUD auto-fade */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Visibility")
	void SetCombatState(bool bInCombat);

	/** Forces full HUD visibility temporarily (e.g., when healing, switching stance, or using Force) */
	UFUNCTION(BlueprintCallable, Category = "StarWars|HUD|Visibility")
	void PulseHUDVisibility(float HoldDuration = 4.0f);

	static FText GetStanceDisplayName(ESaberStanceUI Stance);

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|HUD|Events")
	FOnHUDStatUpdated OnPlayerHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|HUD|Events")
	FOnHUDStatUpdated OnPlayerForceChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|HUD|Events")
	FOnHUDStatUpdated OnPlayerPostureChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|HUD|Events")
	FOnHUDStanceUpdated OnSaberStanceChanged;

protected:
	// Player Bars (Bottom-Left minimalist cluster)
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UPanelWidget> Panel_PlayerCluster;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_PlayerHealth;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_PlayerHealthTrail;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_PlayerForce;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_PlayerPosture;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_ActiveStance;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_SecondaryStance;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_StimCount;

	// Boss Cluster (Top-Center, hidden outside boss encounters)
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UPanelWidget> Panel_BossCluster;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_BossName;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_BossSubtitle;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_BossPhaseBadge;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_BossHealth;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_BossHealthTrail;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_BossPosture;

	// Visual tuning parameters
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|HUD|Tuning")
	float OutOfCombatOpacity = 0.22f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|HUD|Tuning")
	float HealthTrailInterpSpeed = 3.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|HUD|Tuning")
	float HUDFadeInterpSpeed = 4.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|HUD|Colors")
	FLinearColor NormalPostureColor = FLinearColor(0.92f, 0.94f, 0.98f, 1.0f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|HUD|Colors")
	FLinearColor GuardBrokenColor = FLinearColor(0.95f, 0.18f, 0.14f, 1.0f);

private:
	float TargetPlayerHealthPct = 1.0f;
	float DisplayedPlayerHealthTrailPct = 1.0f;

	float TargetBossHealthPct = 1.0f;
	float DisplayedBossHealthTrailPct = 1.0f;

	bool bIsInCombat = false;
	bool bIsBossActive = false;
	float VisibilityHoldTimer = 0.0f;
	float CurrentClusterOpacity = 1.0f;
};

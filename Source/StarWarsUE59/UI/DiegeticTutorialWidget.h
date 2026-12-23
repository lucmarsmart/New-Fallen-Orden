#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InputCoreTypes.h"
#include "UI/StarWarsGameInstance.h"
#include "DiegeticTutorialWidget.generated.h"

class UTextBlock;
class UImage;
class UBorder;
class UProgressBar;

/** Contextual gameplay events that trigger diegetic Jedi: Survivor-style prompts */
UENUM(BlueprintType)
enum class ETutorialEvent : uint8
{
	None				UMETA(DisplayName = "Ninguno"),
	LightAttack			UMETA(DisplayName = "Ataque Ligero"),
	HeavyAttack			UMETA(DisplayName = "Ataque Pesado"),
	BlockAndParry		UMETA(DisplayName = "Bloqueo y Parry Perfecto"),
	StepDodgeAndRoll	UMETA(DisplayName = "Esquiva Corta y Voltereta"),
	ForcePush			UMETA(DisplayName = "Empujón de la Fuerza"),
	ForcePull			UMETA(DisplayName = "Atracción de la Fuerza"),
	ForceSlow			UMETA(DisplayName = "Ralentización / Estasis"),
	ForceSlam			UMETA(DisplayName = "Impacto de la Fuerza"),
	MountSummonAndRide	UMETA(DisplayName = "Subir a Montura"),
	MountBoost			UMETA(DisplayName = "Turbo de Montura / Speeder"),
	WallRun				UMETA(DisplayName = "Correr por la Pared"),
	GrappleAndClimb		UMETA(DisplayName = "Gancho y Escalada"),
	StanceSwitch		UMETA(DisplayName = "Cambio de Postura de Sable"),
	SkillTreeUnlock		UMETA(DisplayName = "Árbol de Habilidades"),
	HolomapOpen			UMETA(DisplayName = "Mapa Holográfico 3D"),
	MeditationPoint		UMETA(DisplayName = "Punto de Meditación")
};

/** Full data definition for a single diegetic tutorial prompt */
USTRUCT(BlueprintType)
struct STARWARSUE59_API FTutorialPromptData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	ETutorialEvent EventType = ETutorialEvent::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText HeaderTitle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText KBMInstruction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText GamepadXboxInstruction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText GamepadDualSenseInstruction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText KBMKeyBadge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText GamepadXboxBadge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FText GamepadDualSenseBadge;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	float DisplayDuration = 6.5f;

	/** Enables Jedi: Survivor tactical slow-motion on first Parry or Force power introduction */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	bool bUseTacticalSlowMo = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	float TacticalTimeDilation = 0.12f;

	/** Freezes gameplay (hard tactical pause) when an enemy initiates an attack until the player responds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	bool bUseHardPauseOnAttack = false;

	/** Optional exact keyboard/mouse key metadata for programmatic input verification */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FKey RequiredKBMKey;

	/** Optional exact gamepad key metadata for programmatic input verification */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	FKey RequiredGamepadKey;

	/** If true, prompt stays visible until NotifyActionCompleted() or max fallback timeout */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	bool bRequireActionCompletion = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tutorial")
	bool bShowOncePerSave = true;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialPromptEvent, ETutorialEvent, TutorialEvent);

/**
 * Diegetic Tutorial Widget (Star Wars Jedi: Survivor onboarding style):
 * - Queued contextual prompts (ShowTutorialPrompt(ETutorialEvent))
 * - Automatic live icon & copy switching between Keyboard+Mouse, Xbox, and DualSense
 * - Optional tactical slow-motion or hard tactical pause on incoming enemy attacks
 * - Action completion detection with smooth real-time fade in/out (unaffected by pause/time dilation)
 */
UCLASS(Abstract, Blueprintable)
class STARWARSUE59_API UDiegeticTutorialWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UDiegeticTutorialWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Enqueues a contextual tutorial prompt; displays immediately if no prompt is active */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Tutorial")
	void ShowTutorialPrompt(ETutorialEvent EventType, bool bForceRepeat = false);

	/** Immediately interrupts any active prompt with a hard tactical pause when an enemy attacks */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Tutorial")
	void TriggerAttackPauseTutorial(ETutorialEvent AttackCounterEvent, bool bForceRepeat = false);

	/** Call from Combat/Force/Mount/Parkour components when player performs the taught action */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Tutorial")
	void NotifyActionCompleted(ETutorialEvent CompletedEvent);

	/** Smoothly dismisses the currently visible tutorial prompt and advances the queue */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Tutorial")
	void DismissCurrentPrompt();

	UFUNCTION(BlueprintPure, Category = "StarWars|Tutorial")
	ETutorialEvent GetActiveTutorialEvent() const { return ActivePromptData.EventType; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Tutorial")
	bool IsShowingPrompt() const { return bIsPromptActive; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Tutorial")
	bool IsHardPauseActive() const { return bHardPauseActive; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Tutorial")
	void GetRequiredKeys(FKey& OutKBMKey, FKey& OutGamepadKey) const;

public:
	UPROPERTY(BlueprintAssignable, Category = "StarWars|Tutorial")
	FOnTutorialPromptEvent OnTutorialDisplayed;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|Tutorial")
	FOnTutorialPromptEvent OnTutorialCompleted;

protected:
	void PopulateDefaultTutorialCatalog();
	void AdvanceQueue();
	void DisplayPromptInternal(const FTutorialPromptData& PromptData, bool bForceHardPause = false);
	void ApplyInputDeviceVisuals(EInputDeviceType DeviceType);
	void ApplyTacticalSlowMo(bool bEnable, float DilationValue = 0.12f);
	void ApplyHardAttackPause(bool bEnable);
	void RestoreNormalGameSpeed();

	static FName GetTutorialSaveId(ETutorialEvent EventType);

	UFUNCTION()
	void HandleInputDeviceChanged(EInputDeviceType NewDevice);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Tutorial")
	TMap<ETutorialEvent, FTutorialPromptData> TutorialCatalog;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Tutorial")
	float FadeInSpeed = 8.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Tutorial")
	float FadeOutSpeed = 6.0f;

	// Bindable UMG elements
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UBorder> Border_PromptRoot;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_TutorialHeader;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_TutorialBody;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_InputKeyBadge;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_CompletionFeedback;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_DurationTimer;

private:
	TArray<ETutorialEvent> PromptQueue;
	FTutorialPromptData ActivePromptData;

	bool bIsPromptActive = false;
	bool bIsFadingOut = false;
	bool bTacticalSlowMoActive = false;
	bool bHardPauseActive = false;

	float CurrentOpacity = 0.0f;
	float TargetOpacity = 0.0f;
	float ElapsedRealTime = 0.0f;

	TWeakObjectPtr<UStarWarsGameInstance> CachedGameInstance;
};

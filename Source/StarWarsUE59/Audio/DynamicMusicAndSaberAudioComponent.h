#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Sound/QuartzQuantizationUtilities.h"
#include "DynamicMusicAndSaberAudioComponent.generated.h"

class UAudioComponent;
class USoundBase;
class USceneComponent;
class UQuartzClockHandle;
class ULightsaberVFXComponent;

UENUM(BlueprintType)
enum class EMusicGameplayState : uint8
{
	Exploration UMETA(DisplayName = "Exploration"),
	Stealth     UMETA(DisplayName = "Stealth / Suspense"),
	Combat      UMETA(DisplayName = "Combat"),
	BossFight   UMETA(DisplayName = "Boss Fight"),
	Cinematic   UMETA(DisplayName = "Cinematic")
};

USTRUCT(BlueprintType)
struct FMusicStateStemWeights
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float ExplorationWeight = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float StealthWeight = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float CombatWeight = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float BossWeight = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float CinematicWeight = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float TargetBPM = 96.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Music")
	float CrossfadeSpeed = 2.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMusicGameplayStateChanged, EMusicGameplayState, OldState, EMusicGameplayState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMusicQuartzBeat, int32, BarNumber, int32, BeatNumber);

/**
 * UDynamicMusicAndSaberAudioComponent
 *
 * Drives real-time UE 5.9 MetaSounds synthesis for the lightsaber (BladeVelocity,
 * SwingPitch, HumIntensity, IsIgnited, ImpactForce) computed directly from the blade tip's
 * linear and angular motion each tick, plus a Quartz-quantized dynamic music state machine.
 */
UCLASS(ClassGroup = (StarWarsAudio), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API UDynamicMusicAndSaberAudioComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDynamicMusicAndSaberAudioComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Bind the saber mesh & sockets for real-time tip velocity / angular swing calculation. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Saber")
	void BindSaberSource(USceneComponent* InSaberMesh, FName InBaseSocket = TEXT("Saber_Base"), FName InTipSocket = TEXT("Saber_Tip"));

	/** Syncs ignition state to the MetaSound lightsaber patch and fires ignition/retraction triggers. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Saber")
	void SetSaberIgnited(bool bInIgnited);

	/** Fires a saber impact/clash MetaSound transient and updates ImpactForce parameter. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Saber")
	void TriggerSaberImpact(float NormalizedForce = 1.0f, bool bIsSaberClash = false);

	/** Enables/modulates continuous wall/metal scrape plasma sizzle in the MetaSound. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Saber")
	void SetWallScrapeState(bool bScraping, float ScrapeIntensity = 0.75f);

	/** Transitions the Quartz-driven dynamic music state machine smoothly on musical bar/beat boundaries. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Music")
	void SetMusicState(EMusicGameplayState NewState, bool bImmediate = false);

	/** Plays a beat/bar-quantized musical stinger (e.g., Parry hit, Boss Phase 2, Secret Discovered). */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Music")
	void PlayQuantizedStinger(USoundBase* StingerSound, EQuartzCommandQuantization Quantization = EQuartzCommandQuantization::Beat);

	/** Updates boss intensity (0..1) to drive dynamic choir/brass escalation during multi-phase boss fights. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|Audio|Music")
	void SetBossPhaseIntensity(int32 PhaseIndex);

	UFUNCTION(BlueprintPure, Category = "StarWars|Audio|Music")
	EMusicGameplayState GetCurrentMusicState() const { return CurrentMusicState; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Audio|Saber")
	float GetCurrentBladeVelocity() const { return SmoothedBladeVelocity; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Audio|Saber")
	float GetCurrentSwingPitch() const { return CurrentSwingPitch; }

	UFUNCTION(BlueprintPure, Category = "StarWars|Audio|Saber")
	float GetCurrentHumIntensity() const { return CurrentHumIntensity; }

	UPROPERTY(BlueprintAssignable, Category = "StarWars|Audio|Events")
	FOnMusicGameplayStateChanged OnMusicStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|Audio|Events")
	FOnMusicQuartzBeat OnMusicQuartzBeat;

protected:
	// --- MetaSound Assets ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Audio|Assets")
	TObjectPtr<USoundBase> SaberMetaSoundAsset = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|Audio|Assets")
	TObjectPtr<USoundBase> DynamicMusicMetaSoundAsset = nullptr;

	// --- Saber Tip Velocity & Pitch Mapping ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	FName BladeBaseSocketName = TEXT("Saber_Base");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	FName BladeTipSocketName = TEXT("Saber_Tip");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber", meta = (ClampMin = "100.0"))
	float MaxSwingVelocityCmPerSec = 1350.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber", meta = (ClampMin = "45.0"))
	float MaxAngularVelocityDegPerSec = 720.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	float VelocityInterpSpeed = 16.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	float ImpactForceDecayRate = 4.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	float MinSwingPitchMultiplier = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Saber")
	float MaxSwingPitchMultiplier = 1.48f;

	// --- Quartz Clock Configuration ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Quartz")
	FName QuartzClockName = TEXT("StarWarsMusicClock");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Quartz", meta = (ClampMin = "40.0", ClampMax = "220.0"))
	float DefaultBPM = 96.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Quartz")
	int32 BeatsPerBar = 4;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Quartz")
	EQuartzCommandQuantization StateTransitionQuantization = EQuartzCommandQuantization::Bar;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|Audio|Quartz")
	TMap<EMusicGameplayState, FMusicStateStemWeights> MusicStateConfigs;

private:
	void InitializeAudioComponents();
	void InitializeQuartzClock();
	void UpdateSaberMetaSoundParameters(float DeltaTime);
	void UpdateMusicStemMix(float DeltaTime);
	void ApplyPendingMusicTransition();
	FVector ResolveBladeBaseLocation() const;
	FVector ResolveBladeTipLocation() const;

	UFUNCTION()
	void HandleQuartzMetronomeTick(FName ClockName, EQuartzCommandQuantization QuantizationType, int32 NumBars, int32 Beat, float BeatFraction);

	UFUNCTION()
	void HandleLinkedVFXBladeStateChanged(bool bNewIgnited);

	UPROPERTY(Transient)
	TWeakObjectPtr<USceneComponent> SaberMeshComponent;

	UPROPERTY(Transient)
	TWeakObjectPtr<ULightsaberVFXComponent> LinkedVFXComponent;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> SaberAudioComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> MusicAudioComponent = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UQuartzClockHandle> QuartzClockHandle = nullptr;

	// Saber runtime state
	bool bIsIgnited = false;
	bool bHasPreviousFramePose = false;
	FVector PreviousTipLocation = FVector::ZeroVector;
	FVector PreviousBladeDirection = FVector::UpVector;

	float SmoothedBladeVelocity = 0.0f;
	float CurrentSwingPitch = 1.0f;
	float CurrentHumIntensity = 0.0f;
	float CurrentImpactForce = 0.0f;
	bool bIsWallScraping = false;
	float WallScrapeIntensity = 0.0f;

	// Music state machine
	EMusicGameplayState CurrentMusicState = EMusicGameplayState::Exploration;
	EMusicGameplayState PendingMusicState = EMusicGameplayState::Exploration;
	bool bHasPendingMusicTransition = false;
	float BossPhaseIntensity = 0.0f;

	FMusicStateStemWeights CurrentStemMix;
	FMusicStateStemWeights TargetStemMix;
};

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LightsaberVFXComponent.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class UPointLightComponent;
class UDecalComponent;
class UMaterialInterface;
class UMaterialInstanceDynamic;
class USceneComponent;

UENUM(BlueprintType)
enum class EKyberBladeStyle : uint8
{
	Standard     UMETA(DisplayName = "Standard Plasma"),
	Unstable     UMETA(DisplayName = "Unstable Cracked Kyber"),
	DoubleBladed UMETA(DisplayName = "Double-Bladed Staff"),
	Crossguard   UMETA(DisplayName = "Crossguard Heavy")
};

USTRUCT(BlueprintType)
struct FActiveScorchDecal
{
	GENERATED_BODY()

	UPROPERTY()
	TWeakObjectPtr<UDecalComponent> DecalComponent;

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> DynamicMaterial = nullptr;

	UPROPERTY()
	FVector WorldLocation = FVector::ZeroVector;

	UPROPERTY()
	float ElapsedTime = 0.0f;

	UPROPERTY()
	float CooldownDuration = 5.5f;

	UPROPERTY()
	float InitialHeat = 1.0f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSaberBladeStateChanged, bool, bIsIgnited);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSaberScorchSpawned, FVector, WorldLocation, FVector, WorldNormal);

/**
 * ULightsaberVFXComponent
 *
 * Manages AAA Unreal Engine 5.9 Niagara VFX, Lumen dynamic light emission,
 * ribbon motion trails, surface collision sparks, rain steam sizzle,
 * Force distortion bursts, and dynamically cooling incandescent scorch decals.
 */
UCLASS(ClassGroup = (StarWarsVFX), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API ULightsaberVFXComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	ULightsaberVFXComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Bind the saber mesh and sockets used to compute blade length, transforms, and real-time tip velocity. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void InitializeSaberMesh(USceneComponent* InSaberMesh, FName InBaseSocket = TEXT("Saber_Base"), FName InTipSocket = TEXT("Saber_Tip"));

	/** Smoothly extends (or instantly enables) the lightsaber plasma blade and its dynamic Lumen light. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void IgniteBlade(bool bInstant = false);

	/** Smoothly retracts (or instantly disables) the lightsaber plasma blade. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void RetractBlade(bool bInstant = false);

	/** Toggles ignition state. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void ToggleBlade();

	/** Updates the Kyber crystal color across Niagara blade, ribbon, and Lumen point light. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void SetKyberColor(const FLinearColor& NewColor);

	/** Switches visual blade style (Standard, Unstable, DoubleBladed, Crossguard). */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Saber")
	void SetBladeStyle(EKyberBladeStyle NewStyle);

	/** Updates environmental wetness (0..1) to drive saber rain-sizzle steam particles. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Environment")
	void SetWeatherWetness(float WetnessAlpha);

	/**
	 * Called by LightsaberCombatComponent / AnimNotifyState_SaberTrace on world or armor collision.
	 * Spawns surface-appropriate sparks and a dynamically cooling incandescent scorch decal.
	 */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Combat")
	void HandleSurfaceCollision(const FHitResult& HitResult, float ImpactVelocity = 600.0f);

	/** Spawns a high-energy saber-vs-saber clash flare and sparks at the lock point. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Combat")
	void SpawnSaberClashVFX(const FVector& ClashLocation, const FVector& ClashNormal, float ClashIntensity = 1.0f);

	/** Spawns a screen-refraction Niagara distortion wave for Force Push / Pull / Slam. */
	UFUNCTION(BlueprintCallable, Category = "StarWars|VFX|Force")
	void SpawnForceDistortionWave(const FVector& Origin, float Radius = 450.0f, float Strength = 1.0f);

	UFUNCTION(BlueprintPure, Category = "StarWars|VFX|Saber")
	bool IsIgnited() const { return bTargetIgnited; }

	UFUNCTION(BlueprintPure, Category = "StarWars|VFX|Saber")
	float GetBladeExtensionAlpha() const { return BladeExtensionAlpha; }

	UFUNCTION(BlueprintPure, Category = "StarWars|VFX|Saber")
	float GetCurrentTipVelocity() const { return CurrentTipVelocity; }

	UFUNCTION(BlueprintPure, Category = "StarWars|VFX|Saber")
	FVector GetBladeBaseWorldLocation() const;

	UFUNCTION(BlueprintPure, Category = "StarWars|VFX|Saber")
	FVector GetBladeTipWorldLocation() const;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|VFX|Events")
	FOnSaberBladeStateChanged OnBladeStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "StarWars|VFX|Events")
	FOnSaberScorchSpawned OnSaberScorchSpawned;

protected:
	// --- Socket & Geometry Configuration ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Sockets")
	FName BladeBaseSocketName = TEXT("Saber_Base");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Sockets")
	FName BladeTipSocketName = TEXT("Saber_Tip");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade", meta = (ClampMin = "40.0", ClampMax = "220.0"))
	float DefaultBladeLength = 110.0f;

	// --- Kyber Appearance & Ignition Timings ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade")
	FLinearColor KyberColor = FLinearColor(0.08f, 0.55f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade")
	FLinearColor CoreColor = FLinearColor(1.0f, 1.0f, 1.0f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade")
	EKyberBladeStyle BladeStyle = EKyberBladeStyle::Standard;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade", meta = (ClampMin = "0.05", ClampMax = "1.0"))
	float IgnitionDuration = 0.22f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Blade", meta = (ClampMin = "0.05", ClampMax = "1.0"))
	float RetractionDuration = 0.18f;

	// --- Ribbon Trail Tuning ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Ribbon", meta = (ClampMin = "0.5"))
	float RibbonMinWidth = 2.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Ribbon", meta = (ClampMin = "1.0"))
	float RibbonMaxWidth = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Ribbon", meta = (ClampMin = "100.0"))
	float MaxVelocityForRibbon = 1200.0f;

	// --- Niagara Systems ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> BladeNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> RibbonNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> MetalSparksNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> StoneSparksNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> ClashFlareNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> RainSteamNiagaraSystem = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Niagara")
	TObjectPtr<UNiagaraSystem> ForceDistortionNiagaraSystem = nullptr;

	// --- Incandescent Scorch Decals ---
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "StarWars|VFX|Decals")
	TObjectPtr<UMaterialInterface> ScorchDecalMaterial = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Decals")
	FVector ScorchDecalSize = FVector(6.0f, 14.0f, 14.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Decals", meta = (ClampMin = "0.5", ClampMax = "20.0"))
	float ScorchCooldownDuration = 5.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Decals", meta = (ClampMin = "4", ClampMax = "64"))
	int32 MaxActiveScorchDecals = 32;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Decals", meta = (ClampMin = "1.0"))
	float MinScorchSpacing = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Decals")
	float ScorchDecalLifeSpan = 35.0f;

	// --- Dynamic Lumen Point Light ---
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Lighting")
	float BladeLightIntensity = 4500.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Lighting")
	float BladeLightAttenuationRadius = 320.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Lighting")
	float LightFlickerAmplitude = 0.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "StarWars|VFX|Lighting")
	float LightFlickerFrequency = 34.0f;

private:
	void EnsureRuntimeComponents();
	void UpdateBladeExtension(float DeltaTime);
	void UpdateNiagaraAndLightParameters(float DeltaTime);
	void UpdateScorchDecals(float DeltaTime);
	void SpawnScorchDecalInternal(const FHitResult& HitResult);
	UNiagaraSystem* SelectSparksSystemForSurface(const FHitResult& HitResult) const;

	UPROPERTY(Transient)
	TWeakObjectPtr<USceneComponent> SaberMeshComponent;

	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> BladeNiagaraComp = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> RibbonNiagaraComp = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UNiagaraComponent> RainSteamNiagaraComp = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UPointLightComponent> BladePointLight = nullptr;

	UPROPERTY(Transient)
	TArray<FActiveScorchDecal> ActiveScorchDecals;

	bool bTargetIgnited = false;
	float BladeExtensionAlpha = 0.0f;
	float WeatherWetnessAlpha = 0.0f;
	float FlickerTimeAccumulator = 0.0f;

	FVector PreviousTipWorldLocation = FVector::ZeroVector;
	bool bHasPreviousTipLocation = false;
	float CurrentTipVelocity = 0.0f;
	FVector LastScorchSpawnLocation = FVector(FLT_MAX);
};

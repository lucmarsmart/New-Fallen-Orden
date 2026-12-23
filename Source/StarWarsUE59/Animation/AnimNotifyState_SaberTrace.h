#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "UObject/Interface.h"
#include "JediAnimInstance.h"
#include "AnimNotifyState_SaberTrace.generated.h"

class USkeletalMeshComponent;
class UMeshComponent;
class UAnimSequenceBase;

UENUM(BlueprintType)
enum class ESaberTraceShape : uint8
{
	Sphere	UMETA(DisplayName = "Sphere Sweep"),
	Box		UMETA(DisplayName = "Oriented Box Sweep")
};

/**
 * Optional interface that any Character or ActorComponent (e.g. LightsaberCombatComponent,
 * LightsaberVFXComponent) can implement to receive zero-tunneling sub-stepped saber hits
 * directly from UAnimNotifyState_SaberTrace without tight circular header dependencies.
 */
UINTERFACE(MinimalAPI, Blueprintable)
class USaberTraceReceiverInterface : public UInterface
{
	GENERATED_BODY()
};

class STARWARSUE59_API ISaberTraceReceiverInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SaberTrace")
	void OnSaberTraceWindowBegin(FName AttackTag, float DamageMultiplier);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SaberTrace")
	void OnSaberTraceHitDetected(const FSaberTraceHitPayload& HitPayload);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SaberTrace")
	void OnSaberTraceWindowEnd(FName AttackTag);
};

/**
 * Per-mesh-instance runtime state so multiple characters/enemies can safely share
 * the same AnimMontage and UAnimNotifyState_SaberTrace asset concurrently.
 */
struct FSaberTraceRuntimeState
{
	TWeakObjectPtr<UMeshComponent> ResolvedBladeMesh;
	FVector PreviousBaseLocation = FVector::ZeroVector;
	FVector PreviousTipLocation = FVector::ZeroVector;
	bool bHasValidPreviousSample = false;
	TSet<TWeakObjectPtr<AActor>> AlreadyHitActors;
};

/**
 * Precision sub-stepped Lightsaber collision trace AnimNotifyState for UE 5.9.
 * Interpolates blade base-to-tip positions between previous and current frame using
 * adaptive sub-stepping (MinSubSteps..MaxSubSteps based on tip travel distance)
 * to eliminate hit tunneling at 30, 60, or 120 FPS.
 */
UCLASS(Blueprintable, meta = (DisplayName = "Saber Trace (Sub-Stepped Anti-Tunneling)"))
class STARWARSUE59_API UAnimNotifyState_SaberTrace : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	UAnimNotifyState_SaberTrace();

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;

	virtual FString GetNotifyName_Implementation() const override;

protected:
	/** Socket at the emitter / base of the lightsaber blade. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Sockets")
	FName BaseSocketName = FName(TEXT("Saber_Base"));

	/** Socket at the tip of the lightsaber blade. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Sockets")
	FName TipSocketName = FName(TEXT("Saber_Tip"));

	/** Optional component tag used to locate an attached lightsaber mesh component first. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Sockets")
	FName WeaponMeshComponentTag = FName(TEXT("ActiveLightsaber"));

	/** Collision shape swept along the blade from Base to Tip at each sub-step. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Geometry")
	ESaberTraceShape TraceShape = ESaberTraceShape::Sphere;

	/** Radius in cm when TraceShape == Sphere. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Geometry", meta = (ClampMin = "1.0", ClampMax = "50.0"))
	float TraceRadius = 6.0f;

	/** Half-extent in cm when TraceShape == Box. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Geometry")
	FVector BoxHalfExtent = FVector(5.0f, 5.0f, 5.0f);

	/** Minimum number of interpolated sub-steps per tick (ensures smooth sweeps at 120 FPS). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|SubStepping", meta = (ClampMin = "1", ClampMax = "16"))
	int32 MinSubSteps = 2;

	/** Maximum number of interpolated sub-steps per tick (prevents tunneling at 30 FPS). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|SubStepping", meta = (ClampMin = "1", ClampMax = "32"))
	int32 MaxSubSteps = 12;

	/** Maximum blade tip travel distance (cm) allowed per sub-step before subdividing further. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|SubStepping", meta = (ClampMin = "2.0", ClampMax = "50.0"))
	float MaxTipStepDistanceCm = 12.0f;

	/** Collision channel used for combat hit detection (enemies, destructibles, shields). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Collision")
	TEnumAsByte<ECollisionChannel> CombatTraceChannel = ECC_Pawn;

	/** Collision channel used for environment sparks and glowing scorch decals. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Collision")
	TEnumAsByte<ECollisionChannel> EnvironmentTraceChannel = ECC_WorldStatic;

	/** If true, also sweeps against static environment surfaces for sparks/decals. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Collision")
	bool bEnableEnvironmentScorchTrace = true;

	/** If false, each actor can only be hit once during this NotifyState window. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Combat")
	bool bAllowMultiHitPerSwing = false;

	/** Attack identifier forwarded to Combat/VFX/Audio systems (e.g. Light_01, Heavy_01, Counter). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Combat")
	FName AttackTag = FName(TEXT("LightAttack"));

	/** Damage multiplier forwarded with each hit payload. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Combat", meta = (ClampMin = "0.1", ClampMax = "10.0"))
	float DamageMultiplier = 1.0f;

	/** Draws debug sub-step blade sweeps in the viewport during development. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SaberTrace|Debug")
	bool bDrawDebugTraces = false;

private:
	UMeshComponent* ResolveBladeMesh(USkeletalMeshComponent* CharacterMesh) const;
	bool SampleBladeEndpoints(const UMeshComponent* BladeMesh, FVector& OutBase, FVector& OutTip) const;
	void ExecuteSubStepSweep(
		UWorld* World,
		USkeletalMeshComponent* CharacterMesh,
		AActor* OwnerActor,
		FSaberTraceRuntimeState& State,
		const FVector& SubBase,
		const FVector& SubTip,
		const FVector& BladeVelocity,
		ECollisionChannel Channel,
		bool bIsEnvironmentPass) const;
	void DispatchHitPayload(USkeletalMeshComponent* CharacterMesh, AActor* OwnerActor, const FSaberTraceHitPayload& Payload) const;
	void CleanupStaleStates();

	TMap<TWeakObjectPtr<USkeletalMeshComponent>, FSaberTraceRuntimeState> ActiveTraces;
};

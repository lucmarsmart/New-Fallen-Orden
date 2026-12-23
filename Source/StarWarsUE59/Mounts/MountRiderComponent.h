// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Mounts/StarWarsMountPawn.h"
#include "MountRiderComponent.generated.h"

class AStarWarsMountPawn;

UENUM(BlueprintType)
enum class EMountRiderState : uint8
{
	Unmounted	UMETA(DisplayName = "Unmounted"),
	Mounting	UMETA(DisplayName = "Mounting Transition"),
	Mounted		UMETA(DisplayName = "Mounted"),
	Dismounting	UMETA(DisplayName = "Dismounting Transition")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMountedStateChanged, bool, bIsMounted, AStarWarsMountPawn*, MountPawn);

/**
 * Component attached to the Jedi Character enabling smooth mounting/dismounting on both
 * Biological Creatures and Repulsor Speeders, dynamic SpringArm camera transitions,
 * dedicated Enhanced Input Mapping Context switching, and anti-geometry-penetration dismount checks.
 */
UCLASS(ClassGroup = (StarWars), meta = (BlueprintSpawnableComponent))
class STARWARSUE59_API UMountRiderComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMountRiderComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Mount|Rider")
	bool TryMountNearest();

	UFUNCTION(BlueprintCallable, Category = "Mount|Rider")
	bool MountTarget(AStarWarsMountPawn* TargetMount);

	UFUNCTION(BlueprintCallable, Category = "Mount|Rider")
	bool TryDismount();

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	bool IsMounted() const { return RiderState == EMountRiderState::Mounted; }

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	EMountRiderState GetRiderState() const { return RiderState; }

	UFUNCTION(BlueprintPure, Category = "Mount|Rider")
	AStarWarsMountPawn* GetActiveMount() const { return ActiveMount.Get(); }

public:
	UPROPERTY(BlueprintAssignable, Category = "Mount|Events")
	FOnMountedStateChanged OnMountedStateChanged;

	/** Maximum search radius when invoking TryMountNearest (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Config")
	float MountInteractionRadiusCm = 320.0f;

	/** Duration of smooth interpolation onto/off the saddle (seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Config")
	float MountTransitionDurationSeconds = 0.42f;

	/** Camera view target blend duration between Jedi and Mount SpringArm (seconds). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Config")
	float CameraBlendDurationSeconds = 0.45f;

	/** Priority used when activating the Mount Enhanced Input Mapping Context. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mount|Input")
	int32 MountInputMappingPriority = 2;

protected:
	AStarWarsMountPawn* FindNearestAvailableMount() const;
	bool FindSafeDismountLocation(AStarWarsMountPawn* Mount, FVector& OutSafeLocation) const;
	void FinishMounting();
	void FinishDismounting();
	void ApplyMountInputContext(APlayerController* PC, AStarWarsMountPawn* Mount, bool bEnable);

private:
	EMountRiderState RiderState = EMountRiderState::Unmounted;
	TWeakObjectPtr<AStarWarsMountPawn> ActiveMount;

	float TransitionElapsedSeconds = 0.0f;
	FTransform TransitionStartTransform;
	FVector SafeDismountTargetLocation = FVector::ZeroVector;
};

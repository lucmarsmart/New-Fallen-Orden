// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Perception/AIPerceptionTypes.h"
#include "StarWarsAIController.generated.h"

class AStarWarsEnemyBase;
class UAIPerceptionComponent;
class UAISenseConfig_Damage;
class UAISenseConfig_Hearing;
class UAISenseConfig_Sight;
class UEnvQuery;

UENUM(BlueprintType)
enum class EEnemyTacticalIntent : uint8
{
	FindCover		UMETA(DisplayName = "Find Cover"),
	FlankTarget		UMETA(DisplayName = "Flank Target"),
	OptimalRange	UMETA(DisplayName = "Maintain Optimal Range")
};

/** Canonical Blackboard key names shared across all StarWarsUE59 Behavior Trees. */
namespace StarWarsAIBlackboardKeys
{
	inline const FName TargetActor(TEXT("TargetActor"));
	inline const FName LastKnownLocation(TEXT("LastKnownLocation"));
	inline const FName TacticalLocation(TEXT("TacticalLocation"));
	inline const FName DistanceToTarget(TEXT("DistanceToTarget"));
	inline const FName HasLineOfSight(TEXT("HasLineOfSight"));
	inline const FName IsGuardBroken(TEXT("IsGuardBroken"));
	inline const FName IsInForceStasis(TEXT("IsInForceStasis"));
	inline const FName BossPhase(TEXT("BossPhase"));
	inline const FName ArchetypeId(TEXT("ArchetypeId"));
	inline const FName PreferredRange(TEXT("PreferredRange"));
}

/**
 * Modular AAA AI Controller for StarWarsUE59.
 * Integrates AIPerception (Sight, Hearing, Damage), Behavior Trees, Blackboards,
 * and Environment Query System (EQS) for cover, flanking, and optimal engagement range.
 */
UCLASS()
class STARWARSUE59_API AStarWarsAIController : public AAIController
{
	GENERATED_BODY()

public:
	AStarWarsAIController();

	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "AI|Blackboard")
	void SyncBlackboardFromEnemy(const AStarWarsEnemyBase* Enemy);

	UFUNCTION(BlueprintCallable, Category = "AI|EQS")
	void RequestTacticalPositionEQS(EEnemyTacticalIntent Intent);

	UFUNCTION(BlueprintPure, Category = "AI|Target")
	AActor* GetCurrentTargetActor() const;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI|Perception")
	TObjectPtr<UAIPerceptionComponent> StarWarsPerception;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Perception")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Perception")
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AI|Perception")
	TObjectPtr<UAISenseConfig_Damage> DamageConfig;

	/** EQS queries for cover, flanking, and optimal range positioning. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|EQS")
	TObjectPtr<UEnvQuery> CoverEQSQuery = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|EQS")
	TObjectPtr<UEnvQuery> FlankEQSQuery = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI|EQS")
	TObjectPtr<UEnvQuery> OptimalRangeEQSQuery = nullptr;

protected:
	UFUNCTION()
	void HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void OnEQSQueryCompleted(TSharedPtr<FEnvQueryResult> Result);
	FVector ComputeFallbackTacticalLocation(EEnemyTacticalIntent Intent, AActor* Target) const;
};

// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "AI/StarWarsAIController.h"

#include "AI/StarWarsEnemyBase.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnvironmentQuery/EnvQuery.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "NavigationSystem.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Damage.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "Perception/AISenseConfig_Sight.h"
#include "StarWarsUE59.h"

AStarWarsAIController::AStarWarsAIController()
{
	PrimaryActorTick.bCanEverTick = true;

	StarWarsPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("StarWarsPerception"));
	SetPerceptionComponent(*StarWarsPerception);

	// Sight sense configuration.
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 2600.0f;
	SightConfig->LoseSightRadius = 3200.0f;
	SightConfig->PeripheralVisionAngleDegrees = 72.0f;
	SightConfig->SetMaxAge(8.0f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = false;

	// Hearing sense configuration (footsteps, lightsaber ignition, Force impacts).
	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	HearingConfig->HearingRange = 1800.0f;
	HearingConfig->SetMaxAge(5.0f);
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = false;

	// Damage sense configuration (instant alert on stealth attack).
	DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("DamageConfig"));
	DamageConfig->SetMaxAge(10.0f);

	StarWarsPerception->ConfigureSense(*SightConfig);
	StarWarsPerception->ConfigureSense(*HearingConfig);
	StarWarsPerception->ConfigureSense(*DamageConfig);
	StarWarsPerception->SetDominantSense(SightConfig->GetSenseImplementation());
}

void AStarWarsAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (StarWarsPerception)
	{
		StarWarsPerception->OnTargetPerceptionUpdated.RemoveDynamic(this, &AStarWarsAIController::HandleTargetPerceptionUpdated);
		StarWarsPerception->OnTargetPerceptionUpdated.AddDynamic(this, &AStarWarsAIController::HandleTargetPerceptionUpdated);
	}

	if (AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(InPawn))
	{
		if (UBehaviorTree* BT = Enemy->GetBehaviorTree())
		{
			RunBehaviorTree(BT);
		}
		SyncBlackboardFromEnemy(Enemy);
	}
}

void AStarWarsAIController::OnUnPossess()
{
	if (StarWarsPerception)
	{
		StarWarsPerception->OnTargetPerceptionUpdated.RemoveDynamic(this, &AStarWarsAIController::HandleTargetPerceptionUpdated);
	}
	Super::OnUnPossess();
}

void AStarWarsAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UBlackboardComponent* BB = GetBlackboardComponent();
	APawn* ControlledPawn = GetPawn();
	if (!BB || !ControlledPawn)
	{
		return;
	}

	if (AActor* Target = GetCurrentTargetActor())
	{
		const float Dist = FVector::Dist(ControlledPawn->GetActorLocation(), Target->GetActorLocation());
		BB->SetValueAsFloat(StarWarsAIBlackboardKeys::DistanceToTarget, Dist);
		BB->SetValueAsBool(StarWarsAIBlackboardKeys::HasLineOfSight, LineOfSightTo(Target));
	}
}

void AStarWarsAIController::SyncBlackboardFromEnemy(const AStarWarsEnemyBase* Enemy)
{
	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB || !Enemy)
	{
		return;
	}

	BB->SetValueAsBool(StarWarsAIBlackboardKeys::IsGuardBroken, Enemy->IsGuardBroken());
	BB->SetValueAsBool(StarWarsAIBlackboardKeys::IsInForceStasis, Enemy->IsInForceStasis());
	BB->SetValueAsInt(StarWarsAIBlackboardKeys::BossPhase, static_cast<int32>(Enemy->GetCurrentBossPhase()));
	BB->SetValueAsInt(StarWarsAIBlackboardKeys::ArchetypeId, static_cast<int32>(Enemy->GetArchetypeConfig().Archetype));
	BB->SetValueAsFloat(StarWarsAIBlackboardKeys::PreferredRange, Enemy->GetArchetypeConfig().PreferredCombatRangeCm);
}

void AStarWarsAIController::RequestTacticalPositionEQS(EEnemyTacticalIntent Intent)
{
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return;
	}

	UEnvQuery* SelectedQuery = nullptr;
	switch (Intent)
	{
	case EEnemyTacticalIntent::FindCover:
		SelectedQuery = CoverEQSQuery.Get();
		break;
	case EEnemyTacticalIntent::FlankTarget:
		SelectedQuery = FlankEQSQuery.Get();
		break;
	case EEnemyTacticalIntent::OptimalRange:
		SelectedQuery = OptimalRangeEQSQuery.Get();
		break;
	}

	if (SelectedQuery)
	{
		FEnvQueryRequest QueryRequest(SelectedQuery, ControlledPawn);
		QueryRequest.Execute(EEnvQueryRunMode::SingleResult, this, &AStarWarsAIController::OnEQSQueryCompleted);
		return;
	}

	// Deterministic NavMesh fallback when EQS asset is not yet assigned in a prototype map.
	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		const FVector FallbackLoc = ComputeFallbackTacticalLocation(Intent, GetCurrentTargetActor());
		BB->SetValueAsVector(StarWarsAIBlackboardKeys::TacticalLocation, FallbackLoc);
	}
}

AActor* AStarWarsAIController::GetCurrentTargetActor() const
{
	if (const UBlackboardComponent* BB = GetBlackboardComponent())
	{
		return Cast<AActor>(BB->GetValueAsObject(StarWarsAIBlackboardKeys::TargetActor));
	}
	return nullptr;
}

void AStarWarsAIController::HandleTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor || !Actor->ActorHasTag(TEXT("Player")))
	{
		// Also accept any player-controlled pawn even if tag is not manually placed.
		const APawn* PerceivedPawn = Cast<APawn>(Actor);
		if (!PerceivedPawn || !PerceivedPawn->IsPlayerControlled())
		{
			return;
		}
	}

	UBlackboardComponent* BB = GetBlackboardComponent();
	if (!BB)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		BB->SetValueAsObject(StarWarsAIBlackboardKeys::TargetActor, Actor);
		BB->SetValueAsVector(StarWarsAIBlackboardKeys::LastKnownLocation, Stimulus.StimulusLocation);
		SetFocus(Actor);
	}
	else
	{
		BB->SetValueAsVector(StarWarsAIBlackboardKeys::LastKnownLocation, Stimulus.StimulusLocation);
	}
}

void AStarWarsAIController::OnEQSQueryCompleted(TSharedPtr<FEnvQueryResult> Result)
{
	if (!Result.IsValid() || !Result->IsSuccessful())
	{
		return;
	}

	if (UBlackboardComponent* BB = GetBlackboardComponent())
	{
		const FVector BestLocation = Result->GetItemAsLocation(0);
		BB->SetValueAsVector(StarWarsAIBlackboardKeys::TacticalLocation, BestLocation);
	}
}

FVector AStarWarsAIController::ComputeFallbackTacticalLocation(EEnemyTacticalIntent Intent, AActor* Target) const
{
	const APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
	{
		return FVector::ZeroVector;
	}

	const FVector SelfLoc = ControlledPawn->GetActorLocation();
	if (!Target)
	{
		return SelfLoc;
	}

	const AStarWarsEnemyBase* Enemy = Cast<AStarWarsEnemyBase>(ControlledPawn);
	const float DesiredRange = Enemy ? Enemy->GetArchetypeConfig().PreferredCombatRangeCm : 800.0f;

	const FVector TargetLoc = Target->GetActorLocation();
	const FVector FromTarget = (SelfLoc - TargetLoc).GetSafeNormal2D();
	const FVector RightOfTarget = FVector::CrossProduct(FVector::UpVector, FromTarget).GetSafeNormal2D();

	FVector Candidate = SelfLoc;
	switch (Intent)
	{
	case EEnemyTacticalIntent::FindCover:
		Candidate = TargetLoc + FromTarget * (DesiredRange * 1.15f) + RightOfTarget * 280.0f;
		break;
	case EEnemyTacticalIntent::FlankTarget:
		Candidate = TargetLoc + RightOfTarget * FMath::Min(DesiredRange, 360.0f);
		break;
	case EEnemyTacticalIntent::OptimalRange:
		Candidate = TargetLoc + FromTarget * DesiredRange;
		break;
	}

	if (const UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		FNavLocation Projected;
		if (NavSys->ProjectPointToNavigation(Candidate, Projected, FVector(400.0f, 400.0f, 250.0f)))
		{
			return Projected.Location;
		}
	}

	return Candidate;
}

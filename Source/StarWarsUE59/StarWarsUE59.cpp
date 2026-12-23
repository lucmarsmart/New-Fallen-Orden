// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#include "StarWarsUE59.h"
#include "Modules/ModuleManager.h"

DEFINE_LOG_CATEGORY(LogStarWarsCombat);
DEFINE_LOG_CATEGORY(LogStarWarsForce);
DEFINE_LOG_CATEGORY(LogStarWarsMounts);
DEFINE_LOG_CATEGORY(LogStarWarsAI);
DEFINE_LOG_CATEGORY(LogStarWarsProgression);

class FStarWarsUE59Module final : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override
	{
		UE_LOG(LogStarWarsCombat, Log, TEXT("StarWarsUE59 runtime module initialized (UE 5.9)."));
	}

	virtual void ShutdownModule() override
	{
		UE_LOG(LogStarWarsCombat, Log, TEXT("StarWarsUE59 runtime module shut down."));
	}
};

IMPLEMENT_PRIMARY_GAME_MODULE(FStarWarsUE59Module, StarWarsUE59, "StarWarsUE59");

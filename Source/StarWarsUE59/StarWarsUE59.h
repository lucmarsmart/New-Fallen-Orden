// Copyright (c) StarWarsUE59 Project. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Logging/LogMacros.h"

DECLARE_LOG_CATEGORY_EXTERN(LogStarWarsCombat, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogStarWarsForce, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogStarWarsMounts, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogStarWarsAI, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogStarWarsProgression, Log, All);

/** Shared collision channels and gameplay constants for StarWarsUE59. */
namespace StarWarsConstants
{
	/** Default trace channel for lightsaber sweeps against enemies and world geometry. */
	constexpr ECollisionChannel SaberTraceChannel = ECC_Visibility;

	/** Default trace channel for repulsor suspension and creature foot IK. */
	constexpr ECollisionChannel MountGroundChannel = ECC_Visibility;

	/** Standard target simulation frame rate used for frame-to-millisecond combat windows. */
	constexpr float ReferenceFrameRate = 60.0f;

	/** Converts a frame count at 60 FPS into seconds. */
	FORCEINLINE constexpr float FramesToSeconds(const int32 Frames)
	{
		return static_cast<float>(Frames) / ReferenceFrameRate;
	}
}

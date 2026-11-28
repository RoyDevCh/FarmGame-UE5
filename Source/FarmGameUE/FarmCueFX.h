#pragma once

#include "CoreMinimal.h"

/** Lightweight Niagara bursts used by gameplay cues. */
namespace FarmCueFX
{
	/** Spawns a burst at Location; bExplosion picks the bigger explosion template. */
	void SpawnBurst(const UObject* WorldContext, const FVector& Location, float Scale, bool bExplosion);
}

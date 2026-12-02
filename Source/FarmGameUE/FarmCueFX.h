#pragma once

#include "CoreMinimal.h"

/** Lightweight Niagara bursts used by gameplay cues. */
namespace FarmCueFX
{
	/** Spawns a burst plus a short colored light flash at Location. */
	void SpawnBurst(const UObject* WorldContext, const FVector& Location, float Scale, bool bExplosion, const FLinearColor& Color);
}

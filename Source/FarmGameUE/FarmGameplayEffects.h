#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "FarmGameplayEffects.generated.h"

/** Instant damage; magnitude comes from SetByCaller Data.Damage (negative value). */
UCLASS()
class FARMGAMEUE_API UFarmDamageEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmDamageEffect();
};

/** Instant heal; magnitude comes from SetByCaller Data.Heal (positive value). */
UCLASS()
class FARMGAMEUE_API UFarmHealEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmHealEffect();
};

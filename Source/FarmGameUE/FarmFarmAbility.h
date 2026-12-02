#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmFarmAbility.generated.h"

class AFarmCharacter;
class AFarmPlot;

/** Farm interaction (till / plant / water / harvest) routed through a GameplayEvent. */
UCLASS()
class FARMGAMEUE_API UFarmFarmAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmFarmAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	/** Plot supplied by the interaction event; falls back to the nearest plot. */
	static AFarmPlot* ResolvePlot(AFarmCharacter* Farmer, const FGameplayEventData* EventData);
};

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmGatherAbility.generated.h"

/** Gathering ability: costs stamina, respects the tool-tier attribute, harvests the nearest node. */
UCLASS()
class FARMGAMEUE_API UFarmGatherAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmGatherAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

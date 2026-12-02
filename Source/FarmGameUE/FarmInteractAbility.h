#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmInteractAbility.generated.h"

/** Routes every non-farm E-key interaction through a GameplayEvent. */
UCLASS()
class FARMGAMEUE_API UFarmInteractAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmInteractAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

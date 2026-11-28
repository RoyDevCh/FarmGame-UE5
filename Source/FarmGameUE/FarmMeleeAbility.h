#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmMeleeAbility.generated.h"

/** Melee attack: finds the nearest hostile animal and deals attack damage. */
UCLASS()
class FARMGAMEUE_API UFarmMeleeAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmMeleeAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmAnimalAbility.generated.h"

class AFarmAnimal;

/** Hostile animal bite, triggered by Event.Animal.Attack from the AI tick. */
UCLASS()
class FARMGAMEUE_API UFarmAnimalAttackAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmAnimalAttackAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

/** Livestock production, triggered by Event.Animal.Produce on day advance. */
UCLASS()
class FARMGAMEUE_API UFarmAnimalProduceAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmAnimalProduceAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

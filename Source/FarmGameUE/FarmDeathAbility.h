#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmDeathAbility.generated.h"

/** Grants death handling to the owner (respawn for the farmer, destroy+loot for animals). */
UCLASS()
class FARMGAMEUE_API UFarmDeathAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UFarmDeathAbility();

	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};

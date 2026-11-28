#include "FarmDeathAbility.h"
#include "FarmAnimal.h"
#include "FarmCharacter.h"

UFarmDeathAbility::UFarmDeathAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
}

void UFarmDeathAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	UE_LOG(LogTemp, Log, TEXT("FarmGame: death ability activated"));
	AActor* Avatar = ActorInfo ? ActorInfo->AvatarActor.Get() : nullptr;
	if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(Avatar))
	{
		Farmer->HandleDeath();
	}
	else if (AFarmAnimal* Animal = Cast<AFarmAnimal>(Avatar))
	{
		Animal->HandleDeath();
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

#include "FarmAnimalAbility.h"
#include "AbilitySystemComponent.h"
#include "FarmAnimal.h"
#include "FarmAttributeSet.h"
#include "FarmCharacter.h"
#include "FarmGameplayTags.h"

UFarmAnimalAttackAbility::UFarmAnimalAttackAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;

	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_AnimalAttack.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TAG_Event_AnimalAttack.GetTag();
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);
}

void UFarmAnimalAttackAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AFarmAnimal* Animal = ActorInfo ? Cast<AFarmAnimal>(ActorInfo->AvatarActor.Get()) : nullptr;
	AFarmCharacter* Target = TriggerEventData ? const_cast<AFarmCharacter*>(Cast<AFarmCharacter>(TriggerEventData->Target.Get())) : nullptr;
	if (!Target && Animal && Animal->GetWorld())
	{
		Target = Cast<AFarmCharacter>(Animal->GetWorld()->GetFirstPlayerController() ? Animal->GetWorld()->GetFirstPlayerController()->GetPawn() : nullptr);
	}

	if (Animal && Target && Animal->IsHostile())
	{
		int32 Damage = 8;
		if (UAbilitySystemComponent* AbilitySystem = Animal->GetAbilitySystemComponent())
		{
			Damage = FMath::Max(1, FMath::RoundToInt(AbilitySystem->GetNumericAttribute(UFarmAttributeSet::GetAttackAttribute())));
		}
		Target->ApplyDamage(Damage, Animal);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: animal attack ability %d -> %s"), Damage, *Target->GetName());
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

UFarmAnimalProduceAbility::UFarmAnimalProduceAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;

	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_AnimalProduce.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TAG_Event_AnimalProduce.GetTag();
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);
}

void UFarmAnimalProduceAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AFarmAnimal* Animal = ActorInfo ? Cast<AFarmAnimal>(ActorInfo->AvatarActor.Get()) : nullptr;
	if (Animal && Animal->CanProduce())
	{
		Animal->CompleteProduction();
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

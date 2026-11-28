#include "FarmDeathAbility.h"
#include "AbilitySystemComponent.h"
#include "FarmAnimal.h"
#include "FarmCharacter.h"
#include "FarmGameplayTags.h"

UFarmDeathAbility::UFarmDeathAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_Death.GetTag());
	SetAssetTags(AssetTags);

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TAG_Event_Death.GetTag();
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);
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
	AFarmCharacter* Killer = TriggerEventData ? const_cast<AFarmCharacter*>(Cast<AFarmCharacter>(TriggerEventData->Instigator)) : nullptr;
	if (ActorInfo && ActorInfo->AbilitySystemComponent.IsValid())
	{
		FGameplayCueParameters CueParams;
		CueParams.Instigator = Avatar;
		CueParams.Location = Avatar ? Avatar->GetActorLocation() : FVector::ZeroVector;
		ActorInfo->AbilitySystemComponent->ExecuteGameplayCue(TAG_Cue_Death.GetTag(), CueParams);
	}
	if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(Avatar))
	{
		Farmer->HandleDeath();
	}
	else if (AFarmAnimal* Animal = Cast<AFarmAnimal>(Avatar))
	{
		Animal->HandleDeath(Killer);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

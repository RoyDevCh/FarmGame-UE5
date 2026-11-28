#include "FarmMeleeAbility.h"
#include "AbilitySystemComponent.h"
#include "FarmAnimal.h"
#include "FarmAttributeSet.h"
#include "FarmCharacter.h"
#include "FarmGameMode.h"
#include "FarmPlayerController.h"
#include "FarmAudio.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"

UFarmMeleeAbility::UFarmMeleeAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
	CostGameplayEffectClass = UFarmMeleeCostEffect::StaticClass();
	CooldownGameplayEffectClass = UFarmMeleeCooldownEffect::StaticClass();
	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_Melee.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());
}

void UFarmMeleeAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	AFarmCharacter* Farmer = ActorInfo ? Cast<AFarmCharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	AFarmGameMode* GM = Farmer && Farmer->GetWorld() ? Farmer->GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!Farmer || !GM)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	const FVector Origin = Farmer->GetActorLocation();
	AFarmAnimal* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (AFarmAnimal* Animal : GM->Animals)
	{
		if (!Animal || Animal->GetHealth() <= 0) continue;
		const float Dist = FVector::Dist2D(Animal->GetActorLocation(), Origin);
		if (Dist > 320.f || Dist >= BestDist) continue;
		Best = Animal;
		BestDist = Dist;
	}

	Farmer->PlayAttackAnim();
	FarmAudio::Play(Farmer, TEXT("/Game/Art/Audio/fast_woosh.fast_woosh"), 0.8f);

	const float Attack = Farmer->GetAttributeSet() ? Farmer->GetAttributeSet()->GetAttack() : 34.0f;
	const int32 Damage = FMath::Max(1, FMath::RoundToInt(Attack));
	if (Best)
	{
		Best->ApplyDamage(Damage, Farmer);
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: melee ability damage %d target %s"), Damage, *GetNameSafe(Best));

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

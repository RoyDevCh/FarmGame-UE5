#include "FarmGatherAbility.h"
#include "AbilitySystemComponent.h"
#include "EngineUtils.h"
#include "FarmCharacter.h"
#include "FarmGameMode.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"
#include "FarmResourceNode.h"

UFarmGatherAbility::UFarmGatherAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;
	CostGameplayEffectClass = UFarmGatherCostEffect::StaticClass();
	CooldownGameplayEffectClass = UFarmGatherCooldownEffect::StaticClass();
	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_Gather.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());
}

void UFarmGatherAbility::ActivateAbility(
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
	if (!Farmer || !Farmer->GetWorld())
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	AFarmResourceNode* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (TActorIterator<AFarmResourceNode> It(Farmer->GetWorld()); It; ++It)
	{
		if (It->GetRemaining() <= 0) continue;
		const float Dist = FVector::Dist2D(It->GetActorLocation(), Farmer->GetActorLocation());
		if (Dist > 320.f || Dist >= BestDist) continue;
		Best = *It;
		BestDist = Dist;
	}

	if (Best)
	{
		FGameplayCueParameters CueParams;
		CueParams.Location = Best->GetActorLocation();
		CueParams.Instigator = Farmer;
		ActorInfo->AbilitySystemComponent->ExecuteGameplayCue(TAG_Cue_Gather.GetTag(), CueParams);
		const int32 Amount = Best->Harvest(Farmer);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: gather ability tier %d stamina %.0f amount %d"), Farmer->GetToolTier(), Farmer->GetStamina(), Amount);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

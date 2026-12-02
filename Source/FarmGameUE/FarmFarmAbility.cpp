#include "FarmFarmAbility.h"
#include "AbilitySystemComponent.h"
#include "EngineUtils.h"
#include "FarmCharacter.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"
#include "FarmPlot.h"

UFarmFarmAbility::UFarmFarmAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;

	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_Farm.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TAG_Event_Interact.GetTag();
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);

	CostGameplayEffectClass = UFarmFarmCostEffect::StaticClass();
	CooldownGameplayEffectClass = UFarmFarmCooldownEffect::StaticClass();
}

AFarmPlot* UFarmFarmAbility::ResolvePlot(AFarmCharacter* Farmer, const FGameplayEventData* EventData)
{
	if (EventData)
	{
		if (AFarmPlot* Target = Cast<AFarmPlot>(const_cast<AActor*>(EventData->Target.Get()))) return Target;
		if (AFarmPlot* Optional = const_cast<AFarmPlot*>(Cast<AFarmPlot>(EventData->OptionalObject))) return Optional;
	}
	if (!Farmer || !Farmer->GetWorld()) return nullptr;

	AFarmPlot* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (TActorIterator<AFarmPlot> It(Farmer->GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(It->GetActorLocation(), Farmer->GetActorLocation());
		if (Dist > 320.f || Dist >= BestDist) continue;
		Best = *It;
		BestDist = Dist;
	}
	return Best;
}

void UFarmFarmAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AFarmCharacter* Farmer = ActorInfo ? Cast<AFarmCharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	AFarmPlot* Plot = ResolvePlot(Farmer, TriggerEventData);
	if (!Farmer || !Plot || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	Plot->Interact(Farmer);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: farm ability acted on plot (stamina %.0f)"), Farmer->GetStamina());

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

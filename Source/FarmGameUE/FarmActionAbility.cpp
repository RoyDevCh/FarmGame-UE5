#include "FarmActionAbility.h"
#include "AbilitySystemComponent.h"
#include "EngineUtils.h"
#include "FarmCharacter.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"

FGameplayTag FarmFarmEventTag(EFarmPlotAction Action)
{
	switch (Action)
	{
	case EFarmPlotAction::Hoe: return TAG_Event_FarmHoe.GetTag();
	case EFarmPlotAction::Plant: return TAG_Event_FarmPlant.GetTag();
	case EFarmPlotAction::Water: return TAG_Event_FarmWater.GetTag();
	case EFarmPlotAction::Harvest: return TAG_Event_FarmHarvest.GetTag();
	default: return FGameplayTag();
	}
}

void UFarmActionAbility::Configure(EFarmPlotAction InAction, FGameplayTag TriggerTag, FGameplayTag AbilityTag)
{
	Action = InAction;
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;

	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(AbilityTag);
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TriggerTag;
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);

	CostGameplayEffectClass = UFarmFarmCostEffect::StaticClass();
	CooldownGameplayEffectClass = UFarmFarmCooldownEffect::StaticClass();
}

AFarmPlot* UFarmActionAbility::ResolvePlot(AFarmCharacter* Farmer, const FGameplayEventData* EventData)
{
	if (EventData)
	{
		if (AFarmPlot* Target = const_cast<AFarmPlot*>(Cast<AFarmPlot>(EventData->Target.Get()))) return Target;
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

void UFarmActionAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AFarmCharacter* Farmer = ActorInfo ? Cast<AFarmCharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	AFarmPlot* Plot = ResolvePlot(Farmer, TriggerEventData);
	if (!Farmer || !Plot || Action == EFarmPlotAction::None || Plot->GetAvailableAction() != Action ||
		!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
		return;
	}

	Plot->PerformAction(Action, Farmer);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: farm action %d performed (stamina %.0f)"), static_cast<int32>(Action), Farmer->GetStamina());

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

UFarmHoeAbility::UFarmHoeAbility()
{
	Configure(EFarmPlotAction::Hoe, TAG_Event_FarmHoe.GetTag(), TAG_Ability_FarmHoe.GetTag());
}

UFarmPlantAbility::UFarmPlantAbility()
{
	Configure(EFarmPlotAction::Plant, TAG_Event_FarmPlant.GetTag(), TAG_Ability_FarmPlant.GetTag());
}

UFarmWaterAbility::UFarmWaterAbility()
{
	Configure(EFarmPlotAction::Water, TAG_Event_FarmWater.GetTag(), TAG_Ability_FarmWater.GetTag());
}

UFarmHarvestAbility::UFarmHarvestAbility()
{
	Configure(EFarmPlotAction::Harvest, TAG_Event_FarmHarvest.GetTag(), TAG_Ability_FarmHarvest.GetTag());
}

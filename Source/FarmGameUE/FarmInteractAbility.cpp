#include "FarmInteractAbility.h"
#include "FarmAnimal.h"
#include "FarmBed.h"
#include "FarmBin.h"
#include "FarmBuilding.h"
#include "FarmCampfire.h"
#include "FarmCharacter.h"
#include "FarmFishingSpot.h"
#include "FarmGameplayTags.h"
#include "FarmLadder.h"
#include "FarmPet.h"
#include "FarmPlot.h"
#include "FarmPortal.h"
#include "FarmResourceNode.h"
#include "FarmRideable.h"
#include "FarmSceneDoor.h"
#include "FarmShop.h"

UFarmInteractAbility::UFarmInteractAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalOnly;

	FGameplayTagContainer AssetTags = GetAssetTags();
	AssetTags.AddTag(TAG_Ability_Interact.GetTag());
	SetAssetTags(AssetTags);
	ActivationBlockedTags.AddTag(TAG_Status_Dead.GetTag());

	FAbilityTriggerData Trigger;
	Trigger.TriggerTag = TAG_Event_Interact.GetTag();
	Trigger.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(Trigger);
}

void UFarmInteractAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AFarmCharacter* Farmer = ActorInfo ? Cast<AFarmCharacter>(ActorInfo->AvatarActor.Get()) : nullptr;
	AActor* Target = TriggerEventData ? const_cast<AActor*>(TriggerEventData->Target.Get()) : nullptr;

	if (Farmer && Target)
	{
		if (AFarmPlot* Plot = Cast<AFarmPlot>(Target)) Plot->Interact(Farmer);
		else if (AFarmBin* Bin = Cast<AFarmBin>(Target)) Bin->Interact(Farmer);
		else if (AFarmBuilding* Building = Cast<AFarmBuilding>(Target)) Building->Interact(Farmer);
		else if (AFarmResourceNode* Node = Cast<AFarmResourceNode>(Target)) Node->Interact(Farmer);
		else if (AFarmPortal* Portal = Cast<AFarmPortal>(Target)) Portal->Interact(Farmer);
		else if (AFarmAnimal* Animal = Cast<AFarmAnimal>(Target)) Animal->Interact(Farmer);
		else if (AFarmShop* Shop = Cast<AFarmShop>(Target)) Shop->Interact(Farmer);
		else if (AFarmSceneDoor* Door = Cast<AFarmSceneDoor>(Target)) Door->Interact(Farmer);
		else if (AFarmBed* Bed = Cast<AFarmBed>(Target)) Bed->Interact(Farmer);
		else if (AFarmFishingSpot* Fishing = Cast<AFarmFishingSpot>(Target)) Fishing->Interact(Farmer);
		else if (AFarmCampfire* Campfire = Cast<AFarmCampfire>(Target)) Campfire->Interact(Farmer);
		else if (AFarmPet* Pet = Cast<AFarmPet>(Target)) Pet->Interact(Farmer);
		else if (AFarmRideable* Mount = Cast<AFarmRideable>(Target))
		{
			if (Mount->IsRidden()) Mount->Dismount();
			else Mount->TryMount(Farmer);
		}
		else if (AFarmLadder* Ladder = Cast<AFarmLadder>(Target)) Ladder->Interact(Farmer);
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, false);
}

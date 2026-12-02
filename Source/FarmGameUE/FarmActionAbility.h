#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "FarmPlot.h"
#include "FarmActionAbility.generated.h"

class AFarmCharacter;

/** Shared base for the four single-step farm actions. */
UCLASS(Abstract)
class FARMGAMEUE_API UFarmActionAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

	static AFarmPlot* ResolvePlot(AFarmCharacter* Farmer, const FGameplayEventData* EventData);

protected:
	void Configure(EFarmPlotAction InAction, FGameplayTag TriggerTag, FGameplayTag AbilityTag);

	EFarmPlotAction Action = EFarmPlotAction::None;
};

UCLASS()
class FARMGAMEUE_API UFarmHoeAbility : public UFarmActionAbility
{
	GENERATED_BODY()
public:
	UFarmHoeAbility();
};

UCLASS()
class FARMGAMEUE_API UFarmPlantAbility : public UFarmActionAbility
{
	GENERATED_BODY()
public:
	UFarmPlantAbility();
};

UCLASS()
class FARMGAMEUE_API UFarmWaterAbility : public UFarmActionAbility
{
	GENERATED_BODY()
public:
	UFarmWaterAbility();
};

UCLASS()
class FARMGAMEUE_API UFarmHarvestAbility : public UFarmActionAbility
{
	GENERATED_BODY()
public:
	UFarmHarvestAbility();
};

/** GameplayEvent tag that asks for the given plot action. */
FGameplayTag FarmFarmEventTag(EFarmPlotAction Action);

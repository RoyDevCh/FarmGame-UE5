#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayEffectTypes.h"
#include "GameplayTagContainer.h"
#include "FarmUIModel.generated.h"

class AFarmPlayerController;
class AFarmCharacter;
class UFarmInventoryComponent;
class AFarmGameMode;

DECLARE_MULTICAST_DELEGATE(FOnFarmUIChanged);

/**
 * UI-facing view model. Subscribes to GAS attributes, status tags, inventory and quests,
 * then rebroadcasts coarse "something changed" events so Slate widgets never poll.
 */
UCLASS()
class FARMGAMEUE_API UFarmUIModel : public UObject
{
	GENERATED_BODY()

public:
	void Init(AFarmPlayerController* InPC);
	void Shutdown();

	AFarmPlayerController* GetPlayerController() const { return PC.Get(); }
	AFarmCharacter* GetCharacter() const { return Character.Get(); }
	UFarmInventoryComponent* GetInventory() const { return Inventory.Get(); }
	AFarmGameMode* GetGameMode() const { return GameMode.Get(); }

	/** Manual ping for changes that do not go through the inventory component. */
	void NotifyInventoryChanged();

	FOnFarmUIChanged OnVitalsChanged;
	FOnFarmUIChanged OnInventoryChanged;
	FOnFarmUIChanged OnQuestsChanged;
	FOnFarmUIChanged OnStatusChanged;
	/** Fired when the interaction prompt changes. */
	FOnFarmUIChanged OnPromptChanged;

	const FString& GetPrompt() const { return CachedPrompt; }
	void SetPrompt(const FString& InPrompt);

private:
	void HandleAttributeChanged(const FOnAttributeChangeData& Data);
	void HandleInventoryChanged();
	void HandleQuestsChanged();
	void HandleTagChanged(FGameplayTag Tag, int32 NewCount);

	TWeakObjectPtr<AFarmPlayerController> PC;
	TWeakObjectPtr<AFarmCharacter> Character;
	TWeakObjectPtr<UFarmInventoryComponent> Inventory;
	TWeakObjectPtr<AFarmGameMode> GameMode;

	FString CachedPrompt;
	TArray<FDelegateHandle> AttributeHandles;
	FDelegateHandle DeadTagHandle;
	FDelegateHandle PoisonTagHandle;
	FDelegateHandle HasteTagHandle;
	FDelegateHandle InventoryHandle;
	FDelegateHandle QuestHandle;
};

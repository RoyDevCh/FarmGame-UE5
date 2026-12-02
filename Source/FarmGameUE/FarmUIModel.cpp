#include "FarmUIModel.h"
#include "AbilitySystemComponent.h"
#include "FarmAttributeSet.h"
#include "FarmCharacter.h"
#include "FarmGameMode.h"
#include "FarmGameplayTags.h"
#include "FarmInventoryComponent.h"
#include "FarmPlayerController.h"

void UFarmUIModel::Init(AFarmPlayerController* InPC)
{
	Shutdown();
	PC = InPC;
	if (!InPC) return;

	Character = Cast<AFarmCharacter>(InPC->GetPawn());
	Inventory = Character.IsValid() ? Character->GetInventory() : nullptr;
	GameMode = InPC->GetWorld() ? InPC->GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;

	if (Inventory.IsValid())
	{
		InventoryHandle = Inventory->OnInventoryChanged.AddUObject(this, &UFarmUIModel::HandleInventoryChanged);
	}
	if (GameMode.IsValid())
	{
		QuestHandle = GameMode->OnQuestsChanged.AddUObject(this, &UFarmUIModel::HandleQuestsChanged);
	}

	if (Character.IsValid())
	{
		if (UAbilitySystemComponent* AbilitySystem = Character->GetAbilitySystemComponent())
		{
			AttributeHandles.Add(AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHealthAttribute()).AddUObject(this, &UFarmUIModel::HandleAttributeChanged));
			AttributeHandles.Add(AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetStaminaAttribute()).AddUObject(this, &UFarmUIModel::HandleAttributeChanged));
			AttributeHandles.Add(AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHungerAttribute()).AddUObject(this, &UFarmUIModel::HandleAttributeChanged));
			AttributeHandles.Add(AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetToolTierAttribute()).AddUObject(this, &UFarmUIModel::HandleAttributeChanged));
			AttributeHandles.Add(AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetXPAttribute()).AddUObject(this, &UFarmUIModel::HandleAttributeChanged));

			DeadTagHandle = AbilitySystem->RegisterGameplayTagEvent(TAG_Status_Dead.GetTag(), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UFarmUIModel::HandleTagChanged);
			PoisonTagHandle = AbilitySystem->RegisterGameplayTagEvent(TAG_Status_Poisoned.GetTag(), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UFarmUIModel::HandleTagChanged);
			HasteTagHandle = AbilitySystem->RegisterGameplayTagEvent(TAG_Status_Hasted.GetTag(), EGameplayTagEventType::NewOrRemoved).AddUObject(this, &UFarmUIModel::HandleTagChanged);
		}
	}
}

void UFarmUIModel::Shutdown()
{
	if (AFarmCharacter* Owner = Character.Get())
	{
		if (UAbilitySystemComponent* AbilitySystem = Owner->GetAbilitySystemComponent())
		{
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHealthAttribute()).RemoveAll(this);
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetStaminaAttribute()).RemoveAll(this);
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHungerAttribute()).RemoveAll(this);
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetToolTierAttribute()).RemoveAll(this);
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetXPAttribute()).RemoveAll(this);
			AbilitySystem->UnregisterGameplayTagEvent(DeadTagHandle, TAG_Status_Dead.GetTag(), EGameplayTagEventType::NewOrRemoved);
			AbilitySystem->UnregisterGameplayTagEvent(PoisonTagHandle, TAG_Status_Poisoned.GetTag(), EGameplayTagEventType::NewOrRemoved);
			AbilitySystem->UnregisterGameplayTagEvent(HasteTagHandle, TAG_Status_Hasted.GetTag(), EGameplayTagEventType::NewOrRemoved);
		}
	}
	if (UFarmInventoryComponent* Bag = Inventory.Get())
	{
		Bag->OnInventoryChanged.RemoveAll(this);
	}
	if (AFarmGameMode* GM = GameMode.Get())
	{
		GM->OnQuestsChanged.RemoveAll(this);
	}
	AttributeHandles.Reset();
	DeadTagHandle.Reset();
	PoisonTagHandle.Reset();
	HasteTagHandle.Reset();
	InventoryHandle.Reset();
	QuestHandle.Reset();
	Character.Reset();
	Inventory.Reset();
	GameMode.Reset();
	PC.Reset();
}

void UFarmUIModel::NotifyInventoryChanged()
{
	OnInventoryChanged.Broadcast();
}

void UFarmUIModel::HandleAttributeChanged(const FOnAttributeChangeData& Data)
{
	OnVitalsChanged.Broadcast();
}

void UFarmUIModel::HandleInventoryChanged()
{
	OnInventoryChanged.Broadcast();
}

void UFarmUIModel::HandleQuestsChanged()
{
	OnQuestsChanged.Broadcast();
}

void UFarmUIModel::HandleTagChanged(FGameplayTag Tag, int32 NewCount)
{
	OnStatusChanged.Broadcast();
}

void UFarmUIModel::SetPrompt(const FString& InPrompt)
{
	if (CachedPrompt == InPrompt) return;
	CachedPrompt = InPrompt;
	OnPromptChanged.Broadcast();
}

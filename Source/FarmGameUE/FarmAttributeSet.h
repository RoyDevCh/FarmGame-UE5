#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "FarmAttributeSet.generated.h"

#define FARM_ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

/** GAS attributes for the farmer: health, max health, attack and defense. */
UCLASS()
class FARMGAMEUE_API UFarmAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UFarmAttributeSet();

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Health;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData MaxHealth;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Attack;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Attack)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Defense;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Defense)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Stamina;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData MaxStamina;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, MaxStamina)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Hunger;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Hunger)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData MaxHunger;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, MaxHunger)

	/** Current tool tier (0 hands, 1 tool, 2 steel); driven by equipment and buffs. */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData ToolTier;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, ToolTier)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData XP;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, XP)

	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData Level;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, Level)

	/** Walk speed; status effects (speed potion) modify this. */
	UPROPERTY(BlueprintReadOnly, Category = "Attributes") FGameplayAttributeData MoveSpeed;
	FARM_ATTRIBUTE_ACCESSORS(UFarmAttributeSet, MoveSpeed)

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
};

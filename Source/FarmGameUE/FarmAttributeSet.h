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

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
};

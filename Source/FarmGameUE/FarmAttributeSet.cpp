#include "FarmAttributeSet.h"
#include "GameplayEffectExtension.h"

UFarmAttributeSet::UFarmAttributeSet()
{
	InitHealth(100.0f);
	InitMaxHealth(100.0f);
	InitAttack(34.0f);
	InitDefense(0.0f);
	InitStamina(100.0f);
	InitMaxStamina(100.0f);
	InitHunger(100.0f);
	InitMaxHunger(100.0f);
	InitToolTier(0.0f);
	InitXP(0.0f);
	InitLevel(1.0f);
	InitMoveSpeed(600.0f);
}

void UFarmAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		NewValue = FMath::Max(1.0f, NewValue);
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxStamina());
	}
	else if (Attribute == GetHungerAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, GetMaxHunger());
	}
	else if (Attribute == GetToolTierAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, 2.0f);
	}
	else if (Attribute == GetMoveSpeedAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.0f, 1200.0f);
	}
	else if (Attribute == GetXPAttribute())
	{
		NewValue = FMath::Max(0.0f, NewValue);
	}
}

void UFarmAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}
	else if (Data.EvaluatedData.Attribute == GetStaminaAttribute())
	{
		SetStamina(FMath::Clamp(GetStamina(), 0.0f, GetMaxStamina()));
	}
	else if (Data.EvaluatedData.Attribute == GetHungerAttribute())
	{
		SetHunger(FMath::Clamp(GetHunger(), 0.0f, GetMaxHunger()));
	}
	else if (Data.EvaluatedData.Attribute == GetXPAttribute())
	{
		const float NewLevel = 1.0f + FMath::FloorToFloat(FMath::Max(0.0f, GetXP()) / 100.0f);
		if (!FMath::IsNearlyEqual(NewLevel, GetLevel()))
		{
			SetLevel(NewLevel);
		}
	}
}

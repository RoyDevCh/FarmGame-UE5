#include "FarmGameplayEffects.h"
#include "FarmAttributeSet.h"
#include "FarmGameplayTags.h"

namespace
{
	void AddSetByCallerModifier(UGameplayEffect* Effect, const FGameplayAttribute& Attribute, EGameplayModOp::Type Op, const FGameplayTag& Tag)
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = Attribute;
		Modifier.ModifierOp = Op;
		FSetByCallerFloat Magnitude;
		Magnitude.DataTag = Tag;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(Magnitude);
		Effect->Modifiers.Add(Modifier);
	}

	void AddFixedModifier(UGameplayEffect* Effect, const FGameplayAttribute& Attribute, EGameplayModOp::Type Op, float Value)
	{
		FGameplayModifierInfo Modifier;
		Modifier.Attribute = Attribute;
		Modifier.ModifierOp = Op;
		Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(Value));
		Effect->Modifiers.Add(Modifier);
	}
}

UFarmDamageEffect::UFarmDamageEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddSetByCallerModifier(this, UFarmAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, TAG_Data_Damage.GetTag());
}

UFarmHealEffect::UFarmHealEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddSetByCallerModifier(this, UFarmAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, TAG_Data_Heal.GetTag());
}

UFarmStaminaCostEffect::UFarmStaminaCostEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddSetByCallerModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, TAG_Data_StaminaCost.GetTag());
}

UFarmHungerRestoreEffect::UFarmHungerRestoreEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddSetByCallerModifier(this, UFarmAttributeSet::GetHungerAttribute(), EGameplayModOp::Additive, TAG_Data_HungerRestore.GetTag());
}

UFarmStaminaRegenEffect::UFarmStaminaRegenEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 1.0f;
	AddFixedModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, 2.0f);
}

UFarmStaminaDrainEffect::UFarmStaminaDrainEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 1.0f;
	AddFixedModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, -6.0f);
}

UFarmHungerDrainEffect::UFarmHungerDrainEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	Period = 1.0f;
	AddFixedModifier(this, UFarmAttributeSet::GetHungerAttribute(), EGameplayModOp::Additive, -0.5f);
}

UFarmToolBuffEffect::UFarmToolBuffEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Infinite;
	AddFixedModifier(this, UFarmAttributeSet::GetToolTierAttribute(), EGameplayModOp::Additive, 1.0f);
}

UFarmMeleeCostEffect::UFarmMeleeCostEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddFixedModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, -8.0f);
}

UFarmGatherCostEffect::UFarmGatherCostEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddFixedModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, -4.0f);
}

UFarmMeleeCooldownEffect::UFarmMeleeCooldownEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(0.45f));
}

UFarmGatherCooldownEffect::UFarmGatherCooldownEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(0.35f));
}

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
	FGameplayEffectCue Cue;
	Cue.GameplayCueTags.AddTag(TAG_Cue_Hit.GetTag());
	GameplayCues.Add(Cue);
	AddSetByCallerModifier(this, UFarmAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, TAG_Data_Damage.GetTag());
}

UFarmHealEffect::UFarmHealEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	FGameplayEffectCue Cue;
	Cue.GameplayCueTags.AddTag(TAG_Cue_Heal.GetTag());
	GameplayCues.Add(Cue);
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
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(60.0f));
	AddFixedModifier(this, UFarmAttributeSet::GetToolTierAttribute(), EGameplayModOp::Additive, 1.0f);
}

UFarmXPEffect::UFarmXPEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddSetByCallerModifier(this, UFarmAttributeSet::GetXPAttribute(), EGameplayModOp::Additive, TAG_Data_XP.GetTag());
}

UFarmPoisonEffect::UFarmPoisonEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(10.0f));
	Period = 1.0f;
	AddFixedModifier(this, UFarmAttributeSet::GetHealthAttribute(), EGameplayModOp::Additive, -2.0f);
}

UFarmSpeedEffect::UFarmSpeedEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(8.0f));
	AddFixedModifier(this, UFarmAttributeSet::GetMoveSpeedAttribute(), EGameplayModOp::Additive, 240.0f);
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

UFarmFarmCostEffect::UFarmFarmCostEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;
	AddFixedModifier(this, UFarmAttributeSet::GetStaminaAttribute(), EGameplayModOp::Additive, -2.0f);
}

UFarmFarmCooldownEffect::UFarmFarmCooldownEffect()
{
	DurationPolicy = EGameplayEffectDurationType::HasDuration;
	DurationMagnitude = FGameplayEffectModifierMagnitude(FScalableFloat(0.2f));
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

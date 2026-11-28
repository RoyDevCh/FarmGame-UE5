#include "FarmGameplayEffects.h"
#include "FarmAttributeSet.h"
#include "FarmGameplayTags.h"

UFarmDamageEffect::UFarmDamageEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UFarmAttributeSet::GetHealthAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	FSetByCallerFloat DamageMagnitude;
	DamageMagnitude.DataTag = TAG_Data_Damage.GetTag();
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(DamageMagnitude);
	Modifiers.Add(Modifier);
}

UFarmHealEffect::UFarmHealEffect()
{
	DurationPolicy = EGameplayEffectDurationType::Instant;

	FGameplayModifierInfo Modifier;
	Modifier.Attribute = UFarmAttributeSet::GetHealthAttribute();
	Modifier.ModifierOp = EGameplayModOp::Additive;
	FSetByCallerFloat HealMagnitude;
	HealMagnitude.DataTag = TAG_Data_Heal.GetTag();
	Modifier.ModifierMagnitude = FGameplayEffectModifierMagnitude(HealMagnitude);
	Modifiers.Add(Modifier);
}

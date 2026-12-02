#pragma once

#include "CoreMinimal.h"
#include "GameplayEffect.h"
#include "FarmGameplayEffects.generated.h"

/** Instant damage; magnitude comes from SetByCaller Data.Damage (negative value). */
UCLASS()
class FARMGAMEUE_API UFarmDamageEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmDamageEffect();
};

/** Instant heal; magnitude comes from SetByCaller Data.Heal (positive value). */
UCLASS()
class FARMGAMEUE_API UFarmHealEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmHealEffect();
};

/** Instant stamina cost; magnitude from SetByCaller Data.StaminaCost (positive, subtracted). */
UCLASS()
class FARMGAMEUE_API UFarmStaminaCostEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmStaminaCostEffect();
};

/** Instant hunger restore; magnitude from SetByCaller Data.HungerRestore. */
UCLASS()
class FARMGAMEUE_API UFarmHungerRestoreEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmHungerRestoreEffect();
};

/** Infinite 1s tick: +2 stamina. */
UCLASS()
class FARMGAMEUE_API UFarmStaminaRegenEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmStaminaRegenEffect();
};

/** Infinite 1s tick: -6 stamina while moving (net -4 with regen). */
UCLASS()
class FARMGAMEUE_API UFarmStaminaDrainEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmStaminaDrainEffect();
};

/** Infinite 1s tick: -0.5 hunger. */
UCLASS()
class FARMGAMEUE_API UFarmHungerDrainEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmHungerDrainEffect();
};

/** Infinite buff: +1 tool tier (e.g. sharpened axe). */
UCLASS()
class FARMGAMEUE_API UFarmToolBuffEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmToolBuffEffect();
};

/** Instant XP grant (SetByCaller Data.XP). */
UCLASS()
class FARMGAMEUE_API UFarmXPEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmXPEffect();
};

/** Duration poison: -2 HP per second. */
UCLASS()
class FARMGAMEUE_API UFarmPoisonEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmPoisonEffect();
};

/** Duration speed buff: +240 walk speed. */
UCLASS()
class FARMGAMEUE_API UFarmSpeedEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmSpeedEffect();
};

/** Instant -8 stamina for a melee swing. */
UCLASS()
class FARMGAMEUE_API UFarmMeleeCostEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmMeleeCostEffect();
};

/** Instant -4 stamina for gathering. */
UCLASS()
class FARMGAMEUE_API UFarmGatherCostEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmGatherCostEffect();
};

/** Instant -2 stamina for a farm action (till/plant/water/harvest). */
UCLASS()
class FARMGAMEUE_API UFarmFarmCostEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmFarmCostEffect();
};

/** 0.2s cooldown for farm actions. */
UCLASS()
class FARMGAMEUE_API UFarmFarmCooldownEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmFarmCooldownEffect();
};

/** 0.45s cooldown for melee. */
UCLASS()
class FARMGAMEUE_API UFarmMeleeCooldownEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmMeleeCooldownEffect();
};

/** 0.35s cooldown for gathering. */
UCLASS()
class FARMGAMEUE_API UFarmGatherCooldownEffect : public UGameplayEffect
{
	GENERATED_BODY()
public:
	UFarmGatherCooldownEffect();
};

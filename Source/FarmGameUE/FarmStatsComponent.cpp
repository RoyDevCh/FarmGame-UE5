#include "FarmStatsComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Pawn.h"

UFarmStatsComponent::UFarmStatsComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.TickGroup = TG_PrePhysics;
}

void UFarmStatsComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const FarmStatsLogic::FStatsStep Step = FarmStatsLogic::StepStats(Stamina, Hunger, MaxStamina, MaxHunger, IsOwnerMoving(), DeltaTime);
	Stamina = Step.Stamina;
	Hunger = Step.Hunger;
	for (FStatModifier& Modifier : Modifiers)
	{
		if (Modifier.Remaining > 0.0f) Modifier.Remaining -= DeltaTime;
	}
	PruneModifiers();
}

void UFarmStatsComponent::AddXP(int32 Amount)
{
	if (Amount <= 0) return;
	XP += Amount;
	Level = FarmStatsLogic::LevelForXP(XP);
}

bool UFarmStatsComponent::ConsumeStamina(float Amount)
{
	if (Amount <= 0.0f) return true;
	if (Stamina < Amount) return false;
	Stamina = FarmStatsLogic::ClampToMax(Stamina - Amount, MaxStamina);
	return true;
}

void UFarmStatsComponent::Feed(float Amount)
{
	if (Amount <= 0.0f) return;
	Hunger = FarmStatsLogic::ClampToMax(Hunger + Amount, MaxHunger);
}

int32 UFarmStatsComponent::GetXPToNextLevel() const
{
	return FMath::Max(0, FarmStatsLogic::XPForLevel(Level + 1) - XP);
}

bool UFarmStatsComponent::IsOwnerMoving() const
{
	const AActor* Owner = GetOwner();
	if (!Owner) return false;
	const APawn* Pawn = Cast<APawn>(Owner);
	return Pawn && Pawn->GetVelocity().Size2D() > FarmStatsLogic::MovingSpeedThreshold;
}

int32 UFarmStatsComponent::GetMaxHealth() const
{
	const float Flat = GetModifierBonus(EFarmStat::MaxHealth);
	return FMath::Max(1, FMath::RoundToInt(static_cast<float>(BaseMaxHealth) + Flat));
}

int32 UFarmStatsComponent::ApplyDamage(int32 Amount)
{
	if (Amount <= 0 || IsDead()) return 0;
	const int32 Before = Health;
	Health = FMath::Clamp(Health - Amount, 0, GetMaxHealth());
	OnHealthChanged.Broadcast(Health, GetMaxHealth());
	if (Health <= 0)
	{
		OnDied.Broadcast();
	}
	return Before - Health;
}

int32 UFarmStatsComponent::Heal(int32 Amount)
{
	if (Amount <= 0 || IsDead()) return 0;
	const int32 Before = Health;
	Health = FMath::Clamp(Health + Amount, 0, GetMaxHealth());
	OnHealthChanged.Broadcast(Health, GetMaxHealth());
	return Health - Before;
}

void UFarmStatsComponent::SetHealth(int32 InHealth)
{
	Health = FMath::Clamp(InHealth, 0, GetMaxHealth());
	OnHealthChanged.Broadcast(Health, GetMaxHealth());
}

void UFarmStatsComponent::AddModifier(EFarmStat Stat, float Value, float Duration, bool bPercent, FName Source)
{
	if (FMath::IsNearlyZero(Value)) return;
	FStatModifier Modifier;
	Modifier.Stat = Stat;
	Modifier.Value = Value;
	Modifier.Remaining = Duration > 0.0f ? Duration : -1.0f;
	Modifier.bPercent = bPercent;
	Modifier.Source = Source;
	Modifiers.Add(Modifier);
	if (Stat == EFarmStat::MaxHealth)
	{
		Health = FMath::Clamp(Health, 0, GetMaxHealth());
		OnHealthChanged.Broadcast(Health, GetMaxHealth());
	}
}

float UFarmStatsComponent::GetModifierBonus(EFarmStat Stat) const
{
	float Flat = 0.0f;
	float Percent = 0.0f;
	for (const FStatModifier& Modifier : Modifiers)
	{
		if (Modifier.Stat != Stat) continue;
		if (Modifier.bPercent) Percent += Modifier.Value;
		else Flat += Modifier.Value;
	}
	const float Base = Stat == EFarmStat::MaxHealth ? static_cast<float>(BaseMaxHealth) : 0.0f;
	return Flat + Base * Percent;
}

int32 UFarmStatsComponent::PruneModifiers()
{
	const int32 Before = Modifiers.Num();
	Modifiers.RemoveAll([](const FStatModifier& Modifier) { return Modifier.Remaining <= 0.0f && Modifier.Remaining != -1.0f; });
	const int32 Removed = Before - Modifiers.Num();
	if (Removed > 0)
	{
		Health = FMath::Clamp(Health, 0, GetMaxHealth());
		OnHealthChanged.Broadcast(Health, GetMaxHealth());
	}
	return Removed;
}

bool UFarmStatsComponent::TryConsumeAction(FName ActionId, float Now, float Cooldown, float StaminaCost)
{
	if (const float* Ready = ActionReadyTimes.Find(ActionId))
	{
		if (Now < *Ready) return false;
	}
	if (!ConsumeStamina(StaminaCost)) return false;
	ActionReadyTimes.Add(ActionId, Now + FMath::Max(0.0f, Cooldown));
	return true;
}

float UFarmStatsComponent::GetActionCooldownRemaining(FName ActionId, float Now) const
{
	const float* Ready = ActionReadyTimes.Find(ActionId);
	return Ready ? FMath::Max(0.0f, *Ready - Now) : 0.0f;
}

void UFarmStatsComponent::ResetForNewGame()
{
	Stamina = MaxStamina;
	Hunger = MaxHunger;
	XP = 0;
	Level = FarmStatsLogic::LevelForXP(0);
	Modifiers.Reset();
	ActionReadyTimes.Reset();
	Health = GetMaxHealth();
}

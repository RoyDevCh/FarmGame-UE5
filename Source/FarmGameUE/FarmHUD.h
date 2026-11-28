#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameplayEffectTypes.h"
#include "FarmHUD.generated.h"

class AFarmCharacter;

/** Immediate-mode HUD: day, gold, inventory, selected seed, interaction prompt. */
UCLASS()
class FARMGAMEUE_API AFarmHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void BindToCharacter(AFarmCharacter* Character);
	void Unbind();

	void OnHealthChanged(const FOnAttributeChangeData& Data);
	void OnStaminaChanged(const FOnAttributeChangeData& Data);
	void OnHungerChanged(const FOnAttributeChangeData& Data);
	void OnToolTierChanged(const FOnAttributeChangeData& Data);
	void OnXPChanged(const FOnAttributeChangeData& Data);

	TWeakObjectPtr<AFarmCharacter> BoundCharacter;
	FDelegateHandle HealthHandle;
	FDelegateHandle StaminaHandle;
	FDelegateHandle HungerHandle;
	FDelegateHandle ToolTierHandle;
	FDelegateHandle XPHandle;

	int32 CachedHealth = 100;
	int32 CachedMaxHealth = 100;
	float CachedStamina = 100.0f;
	float CachedMaxStamina = 100.0f;
	float CachedHunger = 100.0f;
	float CachedMaxHunger = 100.0f;
	int32 CachedToolTier = 0;
	int32 CachedLevel = 1;
	int32 CachedXP = 0;
};

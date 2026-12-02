#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "GameplayCueInterface.h"
#include "FarmTypes.h"
#include "FarmCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class UFarmInventoryComponent;
class UAbilitySystemComponent;
class UFarmAttributeSet;

/** Top-down farmer pawn. */
UCLASS()
class FARMGAMEUE_API AFarmCharacter : public ACharacter, public IAbilitySystemInterface, public IGameplayCueInterface
{
	GENERATED_BODY()

public:
	AFarmCharacter();

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UFarmInventoryComponent* GetInventory() const { return Inventory; }
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void HandleGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters) override;
	virtual bool ShouldAcceptGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters) override;
	UFarmAttributeSet* GetAttributeSet() const { return AttributeSet; }
	float GetStamina() const;
	float GetMaxStamina() const;
	float GetHunger() const;
	float GetMaxHunger() const;
	int32 GetToolTier() const;
	/** Restores hunger through a GAS instant effect. */
	void RestoreHunger(int32 Amount);
	void AddXP(int32 Amount);
	int32 GetXP() const;
	int32 GetLevel() const;
	void SetStamina(float InStamina);
	void SetHunger(float InHunger);
	void SetToolTierBase(int32 Tier);
	/** Infinite-tier buff for a while (whetstone). */
	void ApplyToolBuff(float Duration);
	/** Damage over time (poison vial). */
	void ApplyPoison(float Duration);
	/** Walk-speed buff (speed potion). */
	void ApplySpeedBuff(float Duration);
	/** Remaining seconds of an active effect class (0 when inactive). */
	float GetStatusTimeRemaining(TSubclassOf<class UGameplayEffect> EffectClass) const;
	/** Captures all timed effects so they can be re-applied after loading. */
	void CaptureActiveEffects(TArray<FFarmSavedEffect>& Out) const;
	void RestoreActiveEffects(const TArray<FFarmSavedEffect>& In);
	void ClearPoisonTag();
	void ClearSpeedTag();

	void ApplyDamage(int32 Amount, AActor* Source);
	void Heal(int32 Amount);
	void PlayAttackAnim();
	void UpdateToolVisual();
	virtual void Tick(float DeltaSeconds) override;
	void SetHealth(int32 InHealth);
	void Respawn();
	/** Death entry point used by the GAS death ability. */
	void HandleDeath();
	void OnHealthAttributeChanged(const FOnAttributeChangeData& Data);
	int32 GetHealth() const;
	int32 GetMaxHealth() const;
	bool IsDead() const;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Farm") USpringArmComponent* SpringArm;
	UPROPERTY(VisibleAnywhere, Category = "Farm") UCameraComponent* Camera;
	UPROPERTY(VisibleAnywhere, Category = "Farm") UStaticMeshComponent* BodyMesh;
	UPROPERTY(VisibleAnywhere, Category = "Farm") UStaticMeshComponent* ToolMesh;
	UPROPERTY(VisibleAnywhere, Category = "Farm") UFarmInventoryComponent* Inventory;
	UPROPERTY(VisibleAnywhere, Category = "GAS") UAbilitySystemComponent* AbilitySystem;
	UPROPERTY(VisibleAnywhere, Category = "GAS") UFarmAttributeSet* AttributeSet;
	FActiveGameplayEffectHandle MovementDrainHandle;
	int32 LastToolTier = -1;
	bool bPendingDeath = false;
	FTimerHandle PoisonTagTimer;
	FTimerHandle SpeedTagTimer;

	FVector HomeLocation = FVector::ZeroVector;
	UPROPERTY() class UAnimSequence* IdleAnim = nullptr;
	UPROPERTY() class UAnimSequence* RunAnim = nullptr;
	UPROPERTY() class UAnimSequence* AttackAnim = nullptr;
	bool bRunningAnim = false;
	float AttackAnimUntil = 0.f;

	void MoveForward(float Value);
	void MoveRight(float Value);
};

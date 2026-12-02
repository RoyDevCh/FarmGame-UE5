#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AbilitySystemInterface.h"
#include "GameplayEffectTypes.h"
#include "GameplayCueInterface.h"
#include "FarmAnimal.generated.h"

class UStaticMeshComponent;
class AFarmCharacter;
class AFarmPlayerController;
class UAbilitySystemComponent;
class UFarmAttributeSet;

UENUM()
enum class EAnimalType : uint8
{
	Chicken,
	Cow,
	Boar
};

/** Livestock that produces goods when fed, plus hostile boars. */
UCLASS()
class FARMGAMEUE_API AFarmAnimal : public AActor, public IAbilitySystemInterface, public IGameplayCueInterface
{
	GENERATED_BODY()

public:
	AFarmAnimal();
	virtual void BeginPlay() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void HandleGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters) override;
	virtual bool ShouldAcceptGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters) override;

	void Configure(EAnimalType InType, const FVector& InHome);
	virtual void Tick(float DeltaSeconds) override;

	void Interact(AFarmCharacter* Character);
	FString GetPrompt(const AFarmPlayerController* PC) const;
	void AdvanceDay();
	void ApplyDamage(int32 Amount, AFarmCharacter* Attacker);
	/** Death entry point used by the GAS death ability. */
	void HandleDeath(AFarmCharacter* Killer = nullptr);
	/** Called by the animal production ability when a day passes. */
	void CompleteProduction();
	/** True for livestock that can produce goods. */
	bool CanProduce() const { return !IsHostile(); }
	void OnHealthAttributeChanged(const FOnAttributeChangeData& Data);

	EAnimalType GetType() const { return Type; }
	int32 GetHealth() const;
	int32 GetMaxHealth() const;
	bool IsHostile() const { return Type == EAnimalType::Boar; }
	bool HasProduct() const { return bProductReady; }
	bool IsFed() const { return bFed; }

	FVector HomeLocation = FVector::ZeroVector;

	void RestoreState(bool bInFed, bool bInProduct, int32 InHealth);

protected:
	UPROPERTY(VisibleAnywhere) USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Body;
	UPROPERTY(VisibleAnywhere) class USkeletalMeshComponent* SkelBody;
	UPROPERTY(VisibleAnywhere) UStaticMeshComponent* Head;

	EAnimalType Type = EAnimalType::Chicken;
	UPROPERTY() UAbilitySystemComponent* AbilitySystem = nullptr;
	UPROPERTY() UFarmAttributeSet* AttributeSet = nullptr;
	int32 PendingMaxHealth = 30;
	AFarmCharacter* LastAttacker = nullptr;
	bool bPendingDeath = false;
	bool bDeathHandled = false;
	bool bFed = false;
	bool bProductReady = false;
	float AttackCooldown = 0.f;
	float WanderTimer = 0.f;
	FVector WanderDir = FVector::ZeroVector;

	void ApplyVisual();
	void AdvanceAnimation();
	FName ProductItem() const;
	UPROPERTY() class UAnimSequence* IdleAnim = nullptr;
	UPROPERTY() class UAnimSequence* WalkAnim = nullptr;
	UPROPERTY() class UAnimSequence* AttackAnim = nullptr;
	bool bWalkingAnim = false;
};

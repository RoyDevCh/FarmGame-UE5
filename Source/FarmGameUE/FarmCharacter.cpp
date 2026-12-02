#include "FarmCharacter.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "FarmArt.h"
#include "FarmGameMode.h"
#include "FarmInventoryComponent.h"
#include "FarmStatsComponent.h"
#include "FarmDeathAbility.h"
#include "FarmAttributeSet.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"
#include "FarmAudio.h"
#include "FarmCueFX.h"
#include "FarmMeleeAbility.h"
#include "FarmGatherAbility.h"
#include "FarmActionAbility.h"
#include "FarmInteractAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "FarmPlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"

AFarmCharacter::AFarmCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 88.f);
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = 520.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	GetMesh()->SetVisibility(false);

	ToolMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ToolMesh"));
	ToolMesh->SetupAttachment(GetMesh());
	ToolMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ToolMesh->SetVisibility(false);

	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	BodyMesh->SetupAttachment(GetCapsuleComponent());
	BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
	BodyMesh->SetRelativeScale3D(FVector(0.45f, 0.45f, 1.0f));
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->TargetArmLength = 1400.f;
	SpringArm->SetRelativeRotation(FRotator(-58.f, 0.f, 0.f));
	SpringArm->bDoCollisionTest = false;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bInheritPitch = false;
	SpringArm->bInheritYaw = false;
	SpringArm->bInheritRoll = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	Inventory = CreateDefaultSubobject<UFarmInventoryComponent>(TEXT("Inventory"));
	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	AttributeSet = CreateDefaultSubobject<UFarmAttributeSet>(TEXT("AttributeSet"));
	if (AbilitySystem)
	{
		AbilitySystem->AddAttributeSetSubobject<UFarmAttributeSet>(AttributeSet);
	}
}

void AFarmCharacter::BeginPlay()
{
	Super::BeginPlay();
	HomeLocation = GetActorLocation();
	if (AbilitySystem)
	{
		AbilitySystem->InitAbilityActorInfo(this, this);
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmMeleeAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmGatherAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmHoeAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmPlantAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmWaterAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmHarvestAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmInteractAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmDeathAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHealthAttribute()).AddUObject(this, &AFarmCharacter::OnHealthAttributeChanged);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetMaxHealthAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHealthAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetMaxStaminaAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetStaminaAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetMaxHungerAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHungerAttribute(), 100.0f);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetToolTierAttribute(), 0.0f);

		FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
		AbilitySystem->ApplyGameplayEffectToSelf(GetDefault<UFarmStaminaRegenEffect>(), 1.0f, Context);
		AbilitySystem->ApplyGameplayEffectToSelf(GetDefault<UFarmHungerDrainEffect>(), 1.0f, Context);
	}

	if (USkeletalMeshComponent* Skel = GetMesh())
	{
		if (USkeletalMesh* SkelAsset = LoadObject<USkeletalMesh>(nullptr, TEXT("/Game/Art/Character/FarmerBoySkel.FarmerBoySkel")))
		{
			Skel->SetSkeletalMesh(SkelAsset);
			const float MeshHeight = SkelAsset->GetBounds().BoxExtent.Z * 2.f;
			const float SkelScale = MeshHeight > 1.f ? 170.f / MeshHeight : 1.f;
			Skel->SetRelativeScale3D(FVector(SkelScale));
			Skel->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
			Skel->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
			Skel->SetVisibility(true, true);
			if (BodyMesh) BodyMesh->SetVisibility(false);

			IdleAnim = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Art/Character/character_idle.character_idle"));
			RunAnim = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Art/Character/character_run.character_run"));
			AttackAnim = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Art/Character/character_attack.character_attack"));
			if (IdleAnim) Skel->PlayAnimation(IdleAnim, true);

			if (ToolMesh)
			{
				ToolMesh->AttachToComponent(Skel, FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("hand_R"));
			}
		}
		else if (FarmArt::ApplyHeight(BodyMesh, TEXT("/Game/Art/Character/FarmerBoy.FarmerBoy"), 170.f))
		{
			BodyMesh->SetRelativeLocation(FVector(0.f, 0.f, -88.f));
		}
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: player spawned at %s"), *HomeLocation.ToCompactString());

	if (AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr)
	{
		GM->InitializePlayer(this);
	}
}

void AFarmCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AFarmCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AFarmCharacter::MoveRight);
}

void AFarmCharacter::UpdateToolVisual()
{
	if (!ToolMesh) return;
	UFarmInventoryComponent* Bag = GetInventory();
	if (!Bag) return;

	const FName Equipped = Bag->EquippedTool;
	const TCHAR* Path = nullptr;
	if (Equipped == TEXT("axe") || Equipped == TEXT("steel_axe"))
	{
		Path = TEXT("/Game/Art/Props/Axe.Axe");
	}
	else if (Equipped == TEXT("pickaxe") || Equipped == TEXT("steel_pickaxe"))
	{
		Path = TEXT("/Game/Art/Props/Pickaxe.Pickaxe");
	}

	if (!Path)
	{
		ToolMesh->SetVisibility(false);
		return;
	}

	if (!ToolMesh->GetStaticMesh() || ToolMesh->GetStaticMesh()->GetPathName() != Path)
	{
		if (UStaticMesh* ToolAsset = LoadObject<UStaticMesh>(nullptr, Path))
		{
			ToolMesh->SetStaticMesh(ToolAsset);
			const FVector Size = ToolAsset->GetBoundingBox().GetSize();
			const float Scale = Size.Z > 1.f ? 45.f / Size.Z : 1.f;
			ToolMesh->SetRelativeScale3D(FVector(Scale));
			ToolMesh->SetRelativeLocation(FVector::ZeroVector);
			ToolMesh->SetRelativeRotation(FRotator::ZeroRotator);
		}
	}
	ToolMesh->SetVisibility(true);
}

void AFarmCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateToolVisual();

	if (bPendingDeath)
	{
		bPendingDeath = false;
		if (IsDead() && AbilitySystem)
		{
			const bool bActivated = AbilitySystem->TryActivateAbilityByClass(UFarmDeathAbility::StaticClass());
			UE_LOG(LogTemp, Log, TEXT("FarmGame: death ability activation %d"), bActivated ? 1 : 0);
		}
	}

	if (AbilitySystem && AttributeSet)
	{
		const int32 Tier = Inventory ? FarmLogic::ToolTier(Inventory->EquippedTool) : 0;
		if (Tier != LastToolTier)
		{
			AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetToolTierAttribute(), static_cast<float>(Tier));
			LastToolTier = Tier;
		}

		if (AttributeSet)
		{
			GetCharacterMovement()->MaxWalkSpeed = FMath::Max(100.0f, AttributeSet->GetMoveSpeed());
		}

		const bool bWalking = GetVelocity().Size2D() > FarmStatsLogic::MovingSpeedThreshold;
		if (bWalking && !MovementDrainHandle.IsValid())
		{
			FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
			MovementDrainHandle = AbilitySystem->ApplyGameplayEffectToSelf(GetDefault<UFarmStaminaDrainEffect>(), 1.0f, Context);
		}
		else if (!bWalking && MovementDrainHandle.IsValid())
		{
			AbilitySystem->RemoveActiveGameplayEffect(MovementDrainHandle);
			MovementDrainHandle.Invalidate();
		}
	}

	USkeletalMeshComponent* Skel = GetMesh();
	if (!Skel || !Skel->GetSkeletalMeshAsset()) return;

	const float Now = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.f;
	if (Now < AttackAnimUntil) return;

	const bool bMoving = GetVelocity().Size2D() > 20.f;
	if (bMoving == bRunningAnim && Skel->IsPlaying()) return;

	bRunningAnim = bMoving;
	if (bRunningAnim && RunAnim)
	{
		Skel->PlayAnimation(RunAnim, true);
	}
	else if (!bRunningAnim && IdleAnim)
	{
		Skel->PlayAnimation(IdleAnim, true);
	}
}

void AFarmCharacter::Heal(int32 Amount)
{
	if (!AbilitySystem || !AttributeSet || Amount <= 0) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmHealEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetSetByCallerMagnitude(TAG_Data_Heal.GetTag(), static_cast<float>(Amount));
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: healed %d -> HP %d"), Amount, GetHealth());
}

void AFarmCharacter::SetHealth(int32 InHealth)
{
	if (!AbilitySystem) return;
	AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHealthAttribute(), FMath::Clamp(static_cast<float>(InHealth), 0.0f, static_cast<float>(GetMaxHealth())));
}

int32 AFarmCharacter::GetHealth() const
{
	return AttributeSet ? FMath::RoundToInt(AttributeSet->GetHealth()) : 0;
}

int32 AFarmCharacter::GetMaxHealth() const
{
	return AttributeSet ? FMath::Max(1, FMath::RoundToInt(AttributeSet->GetMaxHealth())) : 1;
}

bool AFarmCharacter::IsDead() const
{
	return GetHealth() <= 0;
}

float AFarmCharacter::GetStamina() const
{
	return AttributeSet ? AttributeSet->GetStamina() : 0.0f;
}

float AFarmCharacter::GetMaxStamina() const
{
	return AttributeSet ? AttributeSet->GetMaxStamina() : 1.0f;
}

float AFarmCharacter::GetHunger() const
{
	return AttributeSet ? AttributeSet->GetHunger() : 0.0f;
}

float AFarmCharacter::GetMaxHunger() const
{
	return AttributeSet ? AttributeSet->GetMaxHunger() : 1.0f;
}

int32 AFarmCharacter::GetToolTier() const
{
	return AttributeSet ? FMath::RoundToInt(AttributeSet->GetToolTier()) : 0;
}

void AFarmCharacter::AddXP(int32 Amount)
{
	if (!AbilitySystem || Amount <= 0) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmXPEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetSetByCallerMagnitude(TAG_Data_XP.GetTag(), static_cast<float>(Amount));
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
}

int32 AFarmCharacter::GetXP() const
{
	return AttributeSet ? FMath::RoundToInt(AttributeSet->GetXP()) : 0;
}

int32 AFarmCharacter::GetLevel() const
{
	return AttributeSet ? FMath::Max(1, FMath::RoundToInt(AttributeSet->GetLevel())) : 1;
}

void AFarmCharacter::SetStamina(float InStamina)
{
	if (AbilitySystem) AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetStaminaAttribute(), FMath::Clamp(InStamina, 0.0f, GetMaxStamina()));
}

void AFarmCharacter::SetHunger(float InHunger)
{
	if (AbilitySystem) AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHungerAttribute(), FMath::Clamp(InHunger, 0.0f, GetMaxHunger()));
}

void AFarmCharacter::SetToolTierBase(int32 Tier)
{
	if (AbilitySystem) AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetToolTierAttribute(), static_cast<float>(FMath::Clamp(Tier, 0, 2)));
	LastToolTier = FMath::Clamp(Tier, 0, 2);
}

void AFarmCharacter::ApplyToolBuff(float Duration)
{
	if (!AbilitySystem) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmToolBuffEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetDuration(Duration, true);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
}

void AFarmCharacter::ApplyPoison(float Duration)
{
	if (!AbilitySystem) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmPoisonEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetDuration(Duration, true);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
	AbilitySystem->AddLooseGameplayTag(TAG_Status_Poisoned.GetTag());
	GetWorldTimerManager().ClearTimer(PoisonTagTimer);
	GetWorldTimerManager().SetTimer(PoisonTagTimer, this, &AFarmCharacter::ClearPoisonTag, FMath::Max(0.1f, Duration), false);
}

void AFarmCharacter::ApplySpeedBuff(float Duration)
{
	if (!AbilitySystem) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmSpeedEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetDuration(Duration, true);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
	AbilitySystem->AddLooseGameplayTag(TAG_Status_Hasted.GetTag());
	GetWorldTimerManager().ClearTimer(SpeedTagTimer);
	GetWorldTimerManager().SetTimer(SpeedTagTimer, this, &AFarmCharacter::ClearSpeedTag, FMath::Max(0.1f, Duration), false);
}

void AFarmCharacter::ClearPoisonTag()
{
	if (AbilitySystem) AbilitySystem->RemoveLooseGameplayTag(TAG_Status_Poisoned.GetTag());
}

void AFarmCharacter::ClearSpeedTag()
{
	if (AbilitySystem) AbilitySystem->RemoveLooseGameplayTag(TAG_Status_Hasted.GetTag());
}

float AFarmCharacter::GetStatusTimeRemaining(TSubclassOf<UGameplayEffect> EffectClass) const
{
	if (!AbilitySystem || !EffectClass) return 0.0f;
	if (EffectClass == UFarmPoisonEffect::StaticClass())
	{
		return GetWorldTimerManager().GetTimerRemaining(PoisonTagTimer);
	}
	if (EffectClass == UFarmSpeedEffect::StaticClass())
	{
		return GetWorldTimerManager().GetTimerRemaining(SpeedTagTimer);
	}
	return 0.0f;
}

void AFarmCharacter::CaptureActiveEffects(TArray<FFarmSavedEffect>& Out) const
{
	if (!AbilitySystem || !GetWorld()) return;
	const float Now = GetWorld()->GetTimeSeconds();
	const FGameplayEffectQuery Query;
	for (const FActiveGameplayEffectHandle& Handle : AbilitySystem->GetActiveEffects(Query))
	{
		const FActiveGameplayEffect* Active = AbilitySystem->GetActiveGameplayEffect(Handle);
		if (!Active || !Active->Spec.Def) continue;
		if (Active->Spec.Def->DurationPolicy != EGameplayEffectDurationType::HasDuration) continue;
		if (Active->Spec.Def->GetName().Contains(TEXT("Cooldown"))) continue;
		const float Remaining = Active->GetTimeRemaining(Now);
		if (Remaining <= 0.f) continue;

		FFarmSavedEffect Saved;
		Saved.ClassPath = Active->Spec.Def->GetClass()->GetPathName();
		Saved.Remaining = Remaining;
		Out.Add(Saved);
	}
}

void AFarmCharacter::RestoreActiveEffects(const TArray<FFarmSavedEffect>& In)
{
	if (!AbilitySystem) return;
	for (const FFarmSavedEffect& Saved : In)
	{
		if (Saved.Remaining <= 0.f || Saved.ClassPath.IsEmpty()) continue;
		UClass* EffectClass = LoadObject<UClass>(nullptr, *Saved.ClassPath);
		if (!EffectClass || !EffectClass->IsChildOf(UGameplayEffect::StaticClass()))
		{
			UE_LOG(LogTemp, Warning, TEXT("FarmGame: could not restore effect class %s"), *Saved.ClassPath);
			continue;
		}
		const UGameplayEffect* Def = EffectClass->GetDefaultObject<UGameplayEffect>();
		if (!Def) continue;

		// Drop a still-active copy so load is idempotent.
		for (const FActiveGameplayEffectHandle& Handle : AbilitySystem->GetActiveEffects(FGameplayEffectQuery()))
		{
			const FActiveGameplayEffect* Active = AbilitySystem->GetActiveGameplayEffect(Handle);
			if (Active && Active->Spec.Def && Active->Spec.Def->GetClass() == EffectClass)
			{
				AbilitySystem->RemoveActiveGameplayEffect(Handle);
			}
		}

		FGameplayEffectSpec Spec(Def, AbilitySystem->MakeEffectContext(), 1.f);
		Spec.SetDuration(Saved.Remaining, true);
		AbilitySystem->ApplyGameplayEffectSpecToSelf(Spec);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: restored effect %s (%.1fs)"), *EffectClass->GetName(), Saved.Remaining);
	}
}

void AFarmCharacter::RestoreHunger(int32 Amount)
{
	if (!AbilitySystem || Amount <= 0) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(this);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmHungerRestoreEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetSetByCallerMagnitude(TAG_Data_HungerRestore.GetTag(), static_cast<float>(Amount));
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
}

void AFarmCharacter::PlayAttackAnim()
{
	if (!AttackAnim) return;
	if (USkeletalMeshComponent* Skel = GetMesh())
	{
		Skel->PlayAnimation(AttackAnim, false);
		AttackAnimUntil = GetWorld() ? GetWorld()->GetTimeSeconds() + 0.7f : 0.f;
	}
}

UAbilitySystemComponent* AFarmCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

bool AFarmCharacter::ShouldAcceptGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters)
{
	return EventType == EGameplayCueEvent::Executed || EventType == EGameplayCueEvent::OnActive;
}

void AFarmCharacter::HandleGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters)
{
	if (EventType != EGameplayCueEvent::Executed && EventType != EGameplayCueEvent::OnActive) return;
	UE_LOG(LogTemp, Log, TEXT("FarmGame: cue %s on %s"), *CueTag.ToString(), *GetNameSafe(this));
	if (CueTag.MatchesTag(TAG_Cue_Hit.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/flesh_hit.flesh_hit"), 0.7f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 0.35f, false, FLinearColor(1.f, 0.15f, 0.1f));
	}
	else if (CueTag.MatchesTag(TAG_Cue_Gather.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/hit_wood.hit_wood"), 0.6f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 0.3f, false, FLinearColor(1.f, 0.85f, 0.3f));
	}
	else if (CueTag.MatchesTag(TAG_Cue_Heal.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/pop.pop"), 0.5f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 0.3f, false, FLinearColor(0.3f, 1.f, 0.4f));
	}
	else if (CueTag.MatchesTag(TAG_Cue_Death.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/flesh_hit.flesh_hit"), 0.9f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 1.0f, true, FLinearColor(1.f, 0.45f, 0.1f));
	}
}

void AFarmCharacter::ApplyDamage(int32 Amount, AActor* Source)
{
	if (!AbilitySystem || !AttributeSet || Amount <= 0 || IsDead()) return;
	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(Source);
	FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmDamageEffect::StaticClass(), 1.0f, Context);
	if (Spec.IsValid())
	{
		Spec.Data->SetSetByCallerMagnitude(TAG_Data_Damage.GetTag(), -static_cast<float>(Amount));
		AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
	}
	const int32 Dealt = Amount;
	UE_LOG(LogTemp, Log, TEXT("FarmGame: damage %d from %s at distance %.0f -> HP %d"), Dealt,
		*GetNameSafe(Source), Source ? FVector::Dist2D(Source->GetActorLocation(), GetActorLocation()) : -1.f, GetHealth());
	if (IsDead() && AbilitySystem)
	{
		bPendingDeath = true;
		AbilitySystem->AddLooseGameplayTag(TAG_Status_Dead.GetTag());
		const bool bActivated = AbilitySystem->TryActivateAbilityByClass(UFarmDeathAbility::StaticClass());
		UE_LOG(LogTemp, Log, TEXT("FarmGame: direct death activation %d"), bActivated ? 1 : 0);
	}
}

void AFarmCharacter::Respawn()
{
	HandleDeath();
}

void AFarmCharacter::HandleDeath()
{
	UE_LOG(LogTemp, Log, TEXT("FarmGame: player death handled (respawn)"));
	if (AbilitySystem) AbilitySystem->RemoveLooseGameplayTag(TAG_Status_Dead.GetTag());
	SetActorLocation(HomeLocation);
	SetHealth(GetMaxHealth());
	SetStamina(GetMaxStamina());
	if (AFarmPlayerController* PC = GetController<AFarmPlayerController>())
	{
		PC->ShowToast(TEXT("You passed out... back at the farm"));
	}
}

void AFarmCharacter::OnHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue <= 0.0f && !bPendingDeath)
	{
		bPendingDeath = true;
	}
}

void AFarmCharacter::MoveForward(float Value)
{
	if (FMath::Abs(Value) > KINDA_SMALL_NUMBER && Controller)
	{
		AddMovementInput(FVector(1.f, 0.f, 0.f), Value);
	}
}

void AFarmCharacter::MoveRight(float Value)
{
	if (FMath::Abs(Value) > KINDA_SMALL_NUMBER && Controller)
	{
		AddMovementInput(FVector(0.f, 1.f, 0.f), Value);
	}
}

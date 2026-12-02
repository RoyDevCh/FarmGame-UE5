#include "FarmAnimal.h"
#include "FarmAttributeSet.h"
#include "FarmGameplayEffects.h"
#include "FarmGameplayTags.h"
#include "FarmDeathAbility.h"
#include "FarmAnimalAbility.h"
#include "FarmGameplayTags.h"
#include "FarmCueFX.h"
#include "AbilitySystemComponent.h"
#include "FarmArt.h"
#include "FarmAudio.h"
#include "FarmCharacter.h"
#include "FarmInventoryComponent.h"
#include "FarmItems.h"
#include "FarmPlayerController.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AFarmAnimal::AFarmAnimal()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(SceneRoot);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (Cube.Succeeded()) Body->SetStaticMesh(Cube.Object);
	Body->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	SkelBody = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkelBody"));
	SkelBody->SetupAttachment(SceneRoot);
	SkelBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Head = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Head"));
	Head->SetupAttachment(Body);
	Head->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Head->SetVisibility(false);

	AbilitySystem = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystem"));
	AttributeSet = CreateDefaultSubobject<UFarmAttributeSet>(TEXT("AttributeSet"));
	if (AbilitySystem)
	{
		AbilitySystem->AddAttributeSetSubobject<UFarmAttributeSet>(AttributeSet);
	}
}

void AFarmAnimal::BeginPlay()
{
	Super::BeginPlay();
	if (AbilitySystem)
	{
		AbilitySystem->InitAbilityActorInfo(this, this);
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetMaxHealthAttribute(), static_cast<float>(PendingMaxHealth));
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHealthAttribute(), static_cast<float>(PendingMaxHealth));
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetAttackAttribute(), IsHostile() ? 8.0f : 0.0f);
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmDeathAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmAnimalAttackAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GiveAbility(FGameplayAbilitySpec(UFarmAnimalProduceAbility::StaticClass(), 1, INDEX_NONE, this));
		AbilitySystem->GetGameplayAttributeValueChangeDelegate(UFarmAttributeSet::GetHealthAttribute()).AddUObject(this, &AFarmAnimal::OnHealthAttributeChanged);
	}
}

UAbilitySystemComponent* AFarmAnimal::GetAbilitySystemComponent() const
{
	return AbilitySystem;
}

bool AFarmAnimal::ShouldAcceptGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters)
{
	return EventType == EGameplayCueEvent::Executed || EventType == EGameplayCueEvent::OnActive;
}

void AFarmAnimal::HandleGameplayCue(UObject* Self, FGameplayTag CueTag, EGameplayCueEvent::Type EventType, const FGameplayCueParameters& Parameters)
{
	if (EventType != EGameplayCueEvent::Executed && EventType != EGameplayCueEvent::OnActive) return;
	UE_LOG(LogTemp, Log, TEXT("FarmGame: cue %s on %s"), *CueTag.ToString(), *GetNameSafe(this));
	if (CueTag.MatchesTag(TAG_Cue_Hit.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/flesh_hit.flesh_hit"), 0.7f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 0.35f, false, FLinearColor(1.f, 0.15f, 0.1f));
	}
	else if (CueTag.MatchesTag(TAG_Cue_Death.GetTag()))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/flesh_hit.flesh_hit"), 0.7f);
		FarmCueFX::SpawnBurst(this, GetActorLocation(), 0.8f, true, FLinearColor(1.f, 0.45f, 0.1f));
	}
}

int32 AFarmAnimal::GetHealth() const
{
	return AttributeSet ? FMath::RoundToInt(AttributeSet->GetHealth()) : 0;
}

int32 AFarmAnimal::GetMaxHealth() const
{
	return AttributeSet ? FMath::Max(1, FMath::RoundToInt(AttributeSet->GetMaxHealth())) : 1;
}

void AFarmAnimal::Configure(EAnimalType InType, const FVector& InHome)
{
	Type = InType;
	HomeLocation = InHome;
	switch (Type)
	{
	case EAnimalType::Chicken:
		PendingMaxHealth = 30;
		break;
	case EAnimalType::Cow:
		PendingMaxHealth = 70;
		break;
	case EAnimalType::Boar:
		PendingMaxHealth = 60;
		break;
	}
	if (AbilitySystem)
	{
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetMaxHealthAttribute(), static_cast<float>(PendingMaxHealth));
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHealthAttribute(), static_cast<float>(PendingMaxHealth));
	}
	SetActorLocation(InHome);
	ApplyVisual();

	const TCHAR* SkelPath = Type == EAnimalType::Chicken ? TEXT("/Game/Art/Animals/ChickenSkel.ChickenSkel")
		: Type == EAnimalType::Cow ? TEXT("/Game/Art/Animals/CowSkel.CowSkel")
		: TEXT("/Game/Art/Animals/BearSkel.BearSkel");
	const float AnimalHeight = Type == EAnimalType::Chicken ? 55.f : Type == EAnimalType::Cow ? 140.f : 120.f;
	if (USkeletalMesh* Skel = LoadObject<USkeletalMesh>(nullptr, SkelPath))
	{
		SkelBody->SetSkeletalMesh(Skel);
		const float MeshHeight = Skel->GetBounds().BoxExtent.Z * 2.f;
		const float SkelScale = MeshHeight > 1.f ? AnimalHeight / MeshHeight : 1.f;
		SkelBody->SetRelativeScale3D(FVector(SkelScale));
		SkelBody->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
		Body->SetVisibility(false);
		Head->SetVisibility(false);

		const TCHAR* IdlePath = Type == EAnimalType::Chicken ? TEXT("/Game/Art/Animals/chicken_idle.chicken_idle")
			: Type == EAnimalType::Cow ? TEXT("/Game/Art/Animals/cow_idle.cow_idle")
			: TEXT("/Game/Art/Animals/bear_idle.bear_idle");
		const TCHAR* WalkPath = Type == EAnimalType::Chicken ? TEXT("/Game/Art/Animals/chicken_walk.chicken_walk")
			: Type == EAnimalType::Cow ? TEXT("/Game/Art/Animals/cow_walk.cow_walk")
			: TEXT("/Game/Art/Animals/bear_run.bear_run");
		if (IdlePath) IdleAnim = LoadObject<UAnimSequence>(nullptr, IdlePath);
		if (WalkPath) WalkAnim = LoadObject<UAnimSequence>(nullptr, WalkPath);
		if (Type == EAnimalType::Boar)
		{
			AttackAnim = LoadObject<UAnimSequence>(nullptr, TEXT("/Game/Art/Animals/bear_attack.bear_attack"));
		}
		if (IdleAnim) SkelBody->PlayAnimation(IdleAnim, true);
	}
}

void AFarmAnimal::ApplyVisual()
{
	UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	UMaterialInstanceDynamic* MID = BaseMaterial ? UMaterialInstanceDynamic::Create(BaseMaterial, this) : nullptr;

	const TCHAR* ArtPath = Type == EAnimalType::Chicken ? TEXT("/Game/Art/Animals/Chicken.Chicken")
		: Type == EAnimalType::Cow ? TEXT("/Game/Art/Animals/Cow.Cow")
		: TEXT("/Game/Art/Animals/bear.bear");
	const float ArtHeight = Type == EAnimalType::Chicken ? 55.f : Type == EAnimalType::Cow ? 140.f : 120.f;
	if (FarmArt::ApplyHeight(Body, ArtPath, ArtHeight))
	{
		Head->SetVisibility(false);
		return;
	}

	FVector Scale(0.6f, 0.9f, 0.6f);
	FLinearColor Color(0.95f, 0.95f, 0.9f);
	switch (Type)
	{
	case EAnimalType::Chicken:
		Scale = FVector(0.45f, 0.6f, 0.5f);
		Color = FLinearColor(0.95f, 0.95f, 0.9f);
		break;
	case EAnimalType::Cow:
		Scale = FVector(1.0f, 1.5f, 0.9f);
		Color = FLinearColor(0.85f, 0.8f, 0.75f);
		break;
	case EAnimalType::Boar:
		Scale = FVector(0.8f, 1.2f, 0.75f);
		Color = FLinearColor(0.35f, 0.3f, 0.28f);
		break;
	}
	Body->SetRelativeScale3D(Scale);
	Body->SetRelativeLocation(FVector(0.f, 0.f, Scale.Z * 50.f));
	if (MID)
	{
		MID->SetVectorParameterValue(TEXT("Color"), Color);
		Body->SetMaterial(0, MID);
	}

	Head->SetVisibility(true);
	if (UStaticMesh* Sphere = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Sphere.Sphere")))
	{
		Head->SetStaticMesh(Sphere);
	}
	Head->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));
	Head->SetRelativeLocation(FVector(0.9f, 0.f, 0.9f));
	if (BaseMaterial && Type == EAnimalType::Boar)
	{
		UMaterialInstanceDynamic* HeadMid = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		HeadMid->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.2f, 0.16f, 0.14f));
		Head->SetMaterial(0, HeadMid);
	}
}

void AFarmAnimal::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bPendingDeath)
	{
		bPendingDeath = false;
		if (GetHealth() <= 0 && AbilitySystem)
		{
			AbilitySystem->TryActivateAbilityByClass(UFarmDeathAbility::StaticClass());
		}
	}
	if (GetHealth() <= 0) return;

	APawn* PlayerPawn = nullptr;
	if (UWorld* World = GetWorld())
	{
		if (APlayerController* PC = World->GetFirstPlayerController())
		{
			PlayerPawn = PC->GetPawn();
		}
	}
	const FVector MyLocation = GetActorLocation();

	if (IsHostile() && PlayerPawn)
	{
		const float DistToPlayer = FVector::Dist2D(MyLocation, PlayerPawn->GetActorLocation());
		AttackCooldown = FMath::Max(0.f, AttackCooldown - DeltaSeconds);
		if (DistToPlayer < 700.f)
		{
			const FVector Dir = (PlayerPawn->GetActorLocation() - MyLocation).GetSafeNormal2D();
			SetActorLocation(MyLocation + Dir * 260.f * DeltaSeconds);
			if (DistToPlayer < 210.f && AttackCooldown <= 0.f)
			{
				AttackCooldown = 1.6f;
				if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(PlayerPawn))
				{
					if (AbilitySystem)
					{
						FGameplayEventData Payload;
						Payload.EventTag = TAG_Event_AnimalAttack.GetTag();
						Payload.Instigator = this;
						Payload.Target = Farmer;
						AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
					}
					else
					{
						Farmer->ApplyDamage(8, this);
					}
				}
			}
		}
		return;
	}

	WanderTimer -= DeltaSeconds;
	if (WanderTimer <= 0.f)
	{
		WanderTimer = FMath::FRandRange(2.f, 5.f);
		WanderDir = FVector(FMath::FRandRange(-1.f, 1.f), FMath::FRandRange(-1.f, 1.f), 0.f).GetSafeNormal();
	}
	FVector Next = MyLocation + WanderDir * 60.f * DeltaSeconds;
	if (FVector::Dist2D(Next, HomeLocation) > 450.f)
	{
		Next = HomeLocation + (Next - HomeLocation).GetSafeNormal() * 450.f;
	}
	SetActorLocation(Next);
	AdvanceAnimation();
}

FName AFarmAnimal::ProductItem() const
{
	return Type == EAnimalType::Cow ? FName(TEXT("milk")) : FName(TEXT("egg"));
}

FString AFarmAnimal::GetPrompt(const AFarmPlayerController* PC) const
{
	if (IsHostile())
	{
		return FString::Printf(TEXT("Wild boar (HP %d/%d) - Left click to attack"), GetHealth(), GetMaxHealth());
	}
	if (bProductReady)
	{
		return FString::Printf(TEXT("E: Collect %s"), *FarmItems::LabelOf(ProductItem()));
	}
	if (bFed)
	{
		return TEXT("Well fed - product ready tomorrow");
	}
	return TEXT("E: Feed hay (craft hay from corn with C)");
}

void AFarmAnimal::Interact(AFarmCharacter* Character)
{
	if (!Character || IsHostile() || GetHealth() <= 0) return;
	UFarmInventoryComponent* Inventory = Character->GetInventory();
	AFarmPlayerController* PC = Character->GetController<AFarmPlayerController>();
	if (!Inventory) return;

	if (bProductReady)
	{
		Inventory->AddItem(ProductItem(), 1);
		bProductReady = false;
		UE_LOG(LogTemp, Log, TEXT("FarmGame: collected %s"), *ProductItem().ToString());
		if (PC) PC->ShowToast(FString::Printf(TEXT("+1 %s"), *FarmItems::LabelOf(ProductItem())));
		return;
	}

	if (!bFed)
	{
		if (Inventory->RemoveItem(TEXT("hay"), 1))
		{
			bFed = true;
			UE_LOG(LogTemp, Log, TEXT("FarmGame: animal fed (%s)"), *UEnum::GetValueAsString(Type));
			if (PC) PC->ShowToast(TEXT("Animal fed"));
		}
		else if (PC)
		{
			PC->ShowToast(TEXT("Need hay (craft from corn)"));
		}
	}
}

void AFarmAnimal::RestoreState(bool bInFed, bool bInProduct, int32 InHealth)
{
	bFed = bInFed;
	bProductReady = bInProduct;
	if (AbilitySystem)
	{
		AbilitySystem->SetNumericAttributeBase(UFarmAttributeSet::GetHealthAttribute(), static_cast<float>(InHealth));
	}
	PendingMaxHealth = FMath::Max(PendingMaxHealth, InHealth);
}

void AFarmAnimal::AdvanceDay()
{
	if (IsHostile() || !bFed) return;
	if (AbilitySystem)
	{
		FGameplayEventData Payload;
		Payload.EventTag = TAG_Event_AnimalProduce.GetTag();
		Payload.Target = this;
		AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
	}
	else
	{
		CompleteProduction();
	}
}

void AFarmAnimal::CompleteProduction()
{
	bProductReady = true;
	bFed = false;
	UE_LOG(LogTemp, Log, TEXT("FarmGame: animal produced (ability)"));
}

void AFarmAnimal::AdvanceAnimation()
{
	if (!SkelBody || !SkelBody->GetSkeletalMeshAsset()) return;
	const bool bMoving = GetVelocity().Size2D() > 5.f;
	if (bMoving == bWalkingAnim && SkelBody->IsPlaying()) return;
	bWalkingAnim = bMoving;
	if (bWalkingAnim && WalkAnim) SkelBody->PlayAnimation(WalkAnim, true);
	else if (!bWalkingAnim && IdleAnim) SkelBody->PlayAnimation(IdleAnim, true);
}

void AFarmAnimal::ApplyDamage(int32 Amount, AFarmCharacter* Attacker)
{
	if (GetHealth() <= 0) return;
	LastAttacker = Attacker;
	if (AbilitySystem && AttributeSet)
	{
		FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
		Context.AddSourceObject(Attacker);
		FGameplayEffectSpecHandle Spec = AbilitySystem->MakeOutgoingSpec(UFarmDamageEffect::StaticClass(), 1.0f, Context);
		if (Spec.IsValid())
		{
			Spec.Data->SetSetByCallerMagnitude(TAG_Data_Damage.GetTag(), -static_cast<float>(Amount));
			AbilitySystem->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());
		}
	}
	const int32 HealthAfter = GetHealth();
	if (AttackAnim && SkelBody && SkelBody->GetSkeletalMeshAsset())
	{
		SkelBody->PlayAnimation(AttackAnim, false);
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: animal hit for %d (hp %d)"), Amount, HealthAfter);
	if (HealthAfter > 0) return;
	bPendingDeath = true;
	if (AbilitySystem)
	{
		FGameplayEventData Payload;
		Payload.EventTag = TAG_Event_Death.GetTag();
		Payload.Instigator = Attacker;
		Payload.Target = this;
		AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
	}
	else
	{
		HandleDeath(Attacker);
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: animal died (death event sent)"));
}

void AFarmAnimal::OnHealthAttributeChanged(const FOnAttributeChangeData& Data)
{
	if (Data.NewValue <= 0.0f && !bPendingDeath)
	{
		bPendingDeath = true;
	}
}

void AFarmAnimal::HandleDeath(AFarmCharacter* Killer)
{
	if (bDeathHandled) return;
	bDeathHandled = true;
	if (Killer) LastAttacker = Killer;
	const int32 Meat = IsHostile() ? 2 : 1;
	if (LastAttacker && LastAttacker->GetInventory())
	{
		LastAttacker->GetInventory()->AddItem(TEXT("meat"), Meat);
	}
	if (AFarmPlayerController* PC = LastAttacker ? LastAttacker->GetController<AFarmPlayerController>() : nullptr)
	{
		PC->ShowToast(FString::Printf(TEXT("+%d meat"), Meat));
	}
	UE_LOG(LogTemp, Log, TEXT("FarmGame: animal death handled"));
	Destroy();
}

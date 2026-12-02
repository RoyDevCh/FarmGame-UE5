#include "FarmPlayerController.h"
#include "FarmBin.h"
#include "FarmBuilding.h"
#include "FarmAnimal.h"
#include "FarmCharacter.h"
#include "FarmGameMode.h"
#include "FarmAudio.h"
#include "FarmInventoryComponent.h"
#include "FarmInventoryWidget.h"
#include "FarmMenuWidget.h"
#include "FarmShop.h"
#include "FarmShopWidget.h"
#include "FarmSceneDoor.h"
#include "FarmBed.h"
#include "FarmFishingSpot.h"
#include "FarmCampfire.h"
#include "FarmPet.h"
#include "FarmRideable.h"
#include "FarmMeleeAbility.h"
#include "FarmGatherAbility.h"
#include "FarmActionAbility.h"
#include "FarmGameplayTags.h"
#include "FarmResourceNode.h"
#include "AbilitySystemComponent.h"
#include "FarmLadder.h"
#include "EngineUtils.h"
#include "FarmSettingsWidget.h"
#include "FarmStorageWidget.h"
#include "FarmStatsComponent.h"
#include "FarmEquipWidget.h"
#include "FarmUIModel.h"
#include "FarmBuilding.h"
#include "GameFramework/GameUserSettings.h"
#include "AudioDevice.h"
#include "Misc/ConfigCacheIni.h"
#include "FarmItems.h"
#include "FarmPlot.h"
#include "FarmPortal.h"
#include "FarmRecipes.h"
#include "FarmResourceNode.h"
#include "EngineUtils.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Framework/Application/SlateApplication.h"
#include "Kismet/KismetSystemLibrary.h"

AFarmPlayerController::AFarmPlayerController()
{
	PrimaryActorTick.bCanEverTick = true;
}

UFarmUIModel* AFarmPlayerController::GetUIModel()
{
	if (!UIModel)
	{
		UIModel = NewObject<UFarmUIModel>(this);
		UIModel->Init(this);
	}
	else if (!UIModel->GetCharacter() && GetPawn())
	{
		UIModel->Init(this);
	}
	return UIModel;
}

void AFarmPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UIModel)
	{
		UIModel->Shutdown();
		UIModel = nullptr;
	}
	if (GEngine && GEngine->GameViewport)
	{
		TSharedPtr<SWidget> Widgets[] = { InventoryWidget, MenuWidget, ShopWidget, SettingsWidget };
		for (const TSharedPtr<SWidget>& Widget : Widgets)
		{
			if (Widget.IsValid())
			{
				GEngine->GameViewport->RemoveViewportWidgetContent(Widget.ToSharedRef());
			}
		}
	}
	Super::EndPlay(EndPlayReason);
}

void AFarmPlayerController::BeginPlay()
{
	Super::BeginPlay();
	bShowMouseCursor = false;
	SetInputMode(FInputModeGameOnly());

	if (GConfig)
	{
		int32 SavedVolume = 100;
		if (GConfig->GetInt(TEXT("FarmGame.Audio"), TEXT("Volume"), SavedVolume, GGameUserSettingsIni))
		{
			MasterVolume = FMath::Clamp(SavedVolume / 100.f, 0.f, 1.f);
		}
	}
	if (GEngine)
	{
		if (FAudioDevice* Audio = GEngine->GetMainAudioDevice().GetAudioDevice())
		{
			Audio->SetTransientPrimaryVolume(MasterVolume);
		}
	}

	if (GEngine && GEngine->GameViewport)
	{
		SAssignNew(InventoryWidget, SFarmInventoryWidget).PlayerController(this);
		GEngine->GameViewport->AddViewportWidgetContent(InventoryWidget.ToSharedRef());
		InventoryWidget->SetVisibility(EVisibility::Collapsed);

		SAssignNew(MenuWidget, SFarmMenuWidget).PlayerController(this);
		GEngine->GameViewport->AddViewportWidgetContent(MenuWidget.ToSharedRef());
		MenuWidget->SetVisibility(EVisibility::Collapsed);
		AFarmGameMode* BootGM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
		if (BootGM && BootGM->IsGameStarted())
		{
			OnAutostart();
			UE_LOG(LogTemp, Log, TEXT("FarmGame: menu skipped (already started)"));
		}
		else
		{
			ShowMenu(true);
			if (BootGM && BootGM->ConsumeSkipMenu())
			{
				BootGM->StartGame();
				HideMenu();
				UE_LOG(LogTemp, Log, TEXT("FarmGame: menu skipped (autostart)"));
			}
		}
	}

	GetUIModel();
}

void AFarmPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AFarmPlayerController::Interact);
	InputComponent->BindAction(TEXT("CycleSeed"), IE_Pressed, this, &AFarmPlayerController::CycleSeed);
	InputComponent->BindAction(TEXT("BuySeed"), IE_Pressed, this, &AFarmPlayerController::BuySeed);
	InputComponent->BindAction(TEXT("SaveGame"), IE_Pressed, this, &AFarmPlayerController::SaveGame);
	InputComponent->BindAction(TEXT("LoadGame"), IE_Pressed, this, &AFarmPlayerController::LoadGame);
	InputComponent->BindAction(TEXT("Sleep"), IE_Pressed, this, &AFarmPlayerController::Sleep);
	InputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &AFarmPlayerController::Attack);
	InputComponent->BindAction(TEXT("Build"), IE_Pressed, this, &AFarmPlayerController::ToggleBuildMode);
	InputComponent->BindAction(TEXT("CraftMenu"), IE_Pressed, this, &AFarmPlayerController::ToggleCraftMenu);
	InputComponent->BindAction(TEXT("Inventory"), IE_Pressed, this, &AFarmPlayerController::ToggleInventory);
	InputComponent->BindAction(TEXT("Eat"), IE_Pressed, this, &AFarmPlayerController::EatFood);
	InputComponent->BindAction(TEXT("Equip"), IE_Pressed, this, &AFarmPlayerController::CycleEquipment);
	InputComponent->BindAction(TEXT("EquipPanel"), IE_Pressed, this, &AFarmPlayerController::ToggleEquipPanel);
	InputComponent->BindAction(TEXT("Sharpen"), IE_Pressed, this, &AFarmPlayerController::SharpenTool);
	InputComponent->BindAction(TEXT("Cancel"), IE_Pressed, this, &AFarmPlayerController::CancelMode);

	InputComponent->BindAction(TEXT("Craft1"), IE_Pressed, this, &AFarmPlayerController::Craft1);
	InputComponent->BindAction(TEXT("Craft2"), IE_Pressed, this, &AFarmPlayerController::Craft2);
	InputComponent->BindAction(TEXT("Craft3"), IE_Pressed, this, &AFarmPlayerController::Craft3);
	InputComponent->BindAction(TEXT("Craft4"), IE_Pressed, this, &AFarmPlayerController::Craft4);
	InputComponent->BindAction(TEXT("Craft5"), IE_Pressed, this, &AFarmPlayerController::Craft5);
}

void AFarmPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateTarget();
	UpdateGhost();
	if (UIModel)
	{
		UIModel->SetPrompt(GetPromptText());
	}
}

void AFarmPlayerController::UpdateTarget()
{
	CurrentTarget = nullptr;
	APawn* MyPawn = GetPawn();
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!MyPawn || !GM) return;

	const FVector PawnLocation = MyPawn->GetActorLocation();
	float BestDistance = 320.f;

	for (AFarmPlot* Plot : GM->Plots)
	{
		if (!Plot) continue;
		const float Dist = FVector::Dist2D(PawnLocation, Plot->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = Plot;
		}
	}

	for (AFarmBuilding* Building : GM->Buildings)
	{
		if (!Building) continue;
		const float Dist = FVector::Dist2D(PawnLocation, Building->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = Building;
		}
	}

	for (AFarmResourceNode* Node : GM->ResourceNodes)
	{
		if (!Node) continue;
		const float Dist = FVector::Dist2D(PawnLocation, Node->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = Node;
		}
	}

	for (AFarmAnimal* Animal : GM->Animals)
	{
		if (!Animal || Animal->GetHealth() <= 0) continue;
		const float Dist = FVector::Dist2D(PawnLocation, Animal->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = Animal;
		}
	}

	for (AFarmPortal* Portal : GM->Portals)
	{
		if (!Portal) continue;
		const float Dist = FVector::Dist2D(PawnLocation, Portal->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = Portal;
		}
	}

	if (GM->GetBin() && FVector::Dist2D(PawnLocation, GM->GetBin()->GetActorLocation()) < BestDistance)
	{
		CurrentTarget = GM->GetBin();
	}

	if (AFarmShop* Shop = GM->GetShop())
	{
		const float Dist = FVector::Dist2D(PawnLocation, Shop->GetActorLocation());
		if (Dist < BestDistance)
		{
			CurrentTarget = Shop;
		}
	}

	for (TActorIterator<AFarmSceneDoor> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmBed> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmFishingSpot> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmCampfire> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmPet> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmRideable> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
	for (TActorIterator<AFarmLadder> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(PawnLocation, It->GetActorLocation());
		if (Dist < BestDistance)
		{
			BestDistance = Dist;
			CurrentTarget = *It;
		}
	}
}

void AFarmPlayerController::UpdateGhost()
{
	if (BuildModeIndex < 0)
	{
		if (Ghost)
		{
			Ghost->Destroy();
			Ghost = nullptr;
		}
		return;
	}

	APawn* MyPawn = GetPawn();
	UWorld* World = GetWorld();
	if (!MyPawn || !World) return;

	if (!Ghost)
	{
		Ghost = World->SpawnActor<AFarmBuilding>(AFarmBuilding::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
		if (Ghost)
		{
			Ghost->Configure(BuildModeIndex == 0 ? EBuildingType::Fence
			: BuildModeIndex == 1 ? EBuildingType::Furnace
			: BuildModeIndex == 2 ? EBuildingType::Chest
			: BuildModeIndex == 3 ? EBuildingType::Sprinkler
			: EBuildingType::MixingPot);
			Ghost->SetActorEnableCollision(false);
			Ghost->SetActorTickEnabled(false);
		}
	}

	if (Ghost)
	{
		FVector Target = MyPawn->GetActorLocation() + MyPawn->GetActorForwardVector() * 220.f;
		Target.X = FMath::RoundToFloat(Target.X / 100.f) * 100.f;
		Target.Y = FMath::RoundToFloat(Target.Y / 100.f) * 100.f;
		Target.Z = 0.f;
		Ghost->SetActorLocation(Target);
		Ghost->SetActorHiddenInGame(false);
	}
}

FName AFarmPlayerController::GetSelectedCropId() const
{
	const AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!GM || GM->Crops.Num() == 0) return NAME_None;
	return GM->Crops[SelectedCropIndex % GM->Crops.Num()].Id;
}

FString AFarmPlayerController::GetSelectedCropLabel() const
{
	const AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!GM || GM->Crops.Num() == 0) return TEXT("none");
	return GM->Crops[SelectedCropIndex % GM->Crops.Num()].DisplayName.ToString();
}

FString AFarmPlayerController::GetPromptText() const
{
	if (IsBuildMode())
	{
		return TEXT("E: Place building    G: next type    Esc: cancel");
	}
	if (const AFarmPlot* Plot = Cast<AFarmPlot>(CurrentTarget.Get()))
	{
		return Plot->GetPrompt(this);
	}
	if (const AFarmBin* Bin = Cast<AFarmBin>(CurrentTarget.Get()))
	{
		return Bin->GetPrompt(this);
	}
	if (const AFarmBuilding* Building = Cast<AFarmBuilding>(CurrentTarget.Get()))
	{
		return Building->GetPrompt(this);
	}
	if (const AFarmResourceNode* Node = Cast<AFarmResourceNode>(CurrentTarget.Get()))
	{
		return Node->GetPrompt(this);
	}
	if (const AFarmPortal* Portal = Cast<AFarmPortal>(CurrentTarget.Get()))
	{
		return Portal->GetPrompt();
	}
	if (const AFarmAnimal* Animal = Cast<AFarmAnimal>(CurrentTarget.Get()))
	{
		return Animal->GetPrompt(this);
	}
	if (const AFarmShop* Shop = Cast<AFarmShop>(CurrentTarget.Get()))
	{
		return Shop->GetPrompt(this);
	}
	if (const AFarmSceneDoor* Door = Cast<AFarmSceneDoor>(CurrentTarget.Get()))
	{
		return Door->GetPrompt(this);
	}
	if (const AFarmBed* Bed = Cast<AFarmBed>(CurrentTarget.Get()))
	{
		return Bed->GetPrompt(this);
	}
	if (const AFarmFishingSpot* Fishing = Cast<AFarmFishingSpot>(CurrentTarget.Get()))
	{
		return Fishing->GetPrompt(this);
	}
	if (const AFarmCampfire* Campfire = Cast<AFarmCampfire>(CurrentTarget.Get()))
	{
		return Campfire->GetPrompt(this);
	}
	if (const AFarmPet* Pet = Cast<AFarmPet>(CurrentTarget.Get()))
	{
		return Pet->GetPrompt(this);
	}
	if (const AFarmRideable* Mount = Cast<AFarmRideable>(CurrentTarget.Get()))
	{
		return Mount->GetPrompt(this);
	}
	if (const AFarmLadder* Ladder = Cast<AFarmLadder>(CurrentTarget.Get()))
	{
		return Ladder->GetPrompt(this);
	}
	return FString();
}

void AFarmPlayerController::ShowToast(const FString& Text)
{
	ToastText = Text;
	ToastEndTime = GetWorld() ? GetWorld()->GetTimeSeconds() + 3.5f : 0.f;
	if (UIModel) UIModel->SyncViewState();
}

float AFarmPlayerController::GetToastAlpha() const
{
	if (!GetWorld() || ToastText.IsEmpty()) return 0.f;
	const float Remaining = ToastEndTime - GetWorld()->GetTimeSeconds();
	return FMath::Clamp(Remaining / 1.2f, 0.f, 1.f);
}

void AFarmPlayerController::Interact()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer) return;
	UE_LOG(LogTemp, Log, TEXT("FarmGame: interact at %s target=%s"),
		*Farmer->GetActorLocation().ToCompactString(), *GetNameSafe(CurrentTarget.Get()));

	if (IsBuildMode())
	{
		PlaceBuilding();
		return;
	}

	AActor* Target = CurrentTarget.Get();
	if (!Target) return;

	if (AFarmPlot* Plot = Cast<AFarmPlot>(Target))
	{
		const EFarmPlotAction Action = Plot->GetAvailableAction();
		const FGameplayTag EventTag = FarmFarmEventTag(Action);
		if (!EventTag.IsValid()) return;
		if (UAbilitySystemComponent* AbilitySystem = Farmer ? Farmer->GetAbilitySystemComponent() : nullptr)
		{
			FGameplayEventData Payload;
			Payload.EventTag = EventTag;
			Payload.Instigator = Farmer;
			Payload.Target = Plot;
			const int32 Activated = AbilitySystem->HandleGameplayEvent(EventTag, &Payload);
			if (Activated <= 0)
			{
				ShowToast(TEXT("Too tired to work"));
			}
		}
	}
	else
	{
		if (UAbilitySystemComponent* AbilitySystem = Farmer->GetAbilitySystemComponent())
		{
			FGameplayEventData Payload;
			Payload.EventTag = TAG_Event_Interact.GetTag();
			Payload.Instigator = Farmer;
			Payload.Target = Target;
			AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
		}
	}
}

void AFarmPlayerController::Attack()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer) return;

	if (UAbilitySystemComponent* AbilitySystem = Farmer->GetAbilitySystemComponent())
	{
		if (!AbilitySystem->TryActivateAbilityByClass(UFarmMeleeAbility::StaticClass()))
		{
			ShowToast(Farmer->GetStamina() < 8.f ? TEXT("Too tired to attack") : TEXT("Attack not ready"));
		}
	}
}

void AFarmPlayerController::SharpenTool()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	if (Farmer->GetInventory()->GetCount(TEXT("whetstone")) <= 0)
	{
		ShowToast(TEXT("Need a whetstone"));
		return;
	}
	Farmer->GetInventory()->RemoveItem(TEXT("whetstone"), 1);
	Farmer->ApplyToolBuff(60.f);
	FarmAudio::Play(this, TEXT("/Game/Art/Audio/craft.craft"), 0.7f);
	ShowToast(TEXT("Tool sharpened (+1 tier)"));
}

void AFarmPlayerController::TryGatherNode(AFarmResourceNode* Node)
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Node) return;

	if (UAbilitySystemComponent* AbilitySystem = Farmer->GetAbilitySystemComponent())
	{
		if (!AbilitySystem->TryActivateAbilityByClass(UFarmGatherAbility::StaticClass()))
		{
			ShowToast(Farmer->GetStamina() < 4.f ? TEXT("Too tired to gather") : TEXT("Too fast"));
		}
	}
}

void AFarmPlayerController::ToggleBuildMode()
{
	BuildModeIndex = (BuildModeIndex + 2) % 6 - 1; // -1 -> 0 -> 1 -> 2 -> 3 -> 4 -> -1
	if (BuildModeIndex < 0)
	{
		ExitBuildMode();
		ShowToast(TEXT("Build mode off"));
	}
	else
	{
		ShowToast(FString::Printf(TEXT("Build mode: %s (G to cycle)"), *GetBuildLabel()));
	}
}

void AFarmPlayerController::ExitBuildMode()
{
	BuildModeIndex = -1;
	if (Ghost)
	{
		Ghost->Destroy();
		Ghost = nullptr;
	}
}

FString AFarmPlayerController::GetBuildLabel() const
{
	if (BuildModeIndex == 0) return TEXT("Fence");
	if (BuildModeIndex == 1) return TEXT("Furnace");
	if (BuildModeIndex == 2) return TEXT("Chest");
	if (BuildModeIndex == 3) return TEXT("Sprinkler");
	if (BuildModeIndex == 4) return TEXT("MixingPot");
	return TEXT("none");
}

void AFarmPlayerController::PlaceBuilding()
{
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!GM || !Farmer || !Ghost) return;

	const FName KitItem = BuildModeIndex == 0 ? FName(TEXT("fence_kit"))
		: BuildModeIndex == 1 ? FName(TEXT("furnace_kit"))
		: BuildModeIndex == 2 ? FName(TEXT("chest_kit"))
		: BuildModeIndex == 3 ? FName(TEXT("sprinkler_kit"))
		: FName(TEXT("mixing_pot_kit"));
	if (Farmer->GetInventory()->GetCount(KitItem) <= 0)
	{
		ShowToast(FString::Printf(TEXT("Need %s (craft it with C)"), *FarmItems::LabelOf(KitItem)));
		return;
	}

	const FVector Location = Ghost->GetActorLocation();
	if (!GM->IsBuildLocationFree(Location, 105.f))
	{
		ShowToast(TEXT("Too close to something else"));
		return;
	}

	Farmer->GetInventory()->RemoveItem(KitItem, 1);
	const EBuildingType Type = BuildModeIndex == 0 ? EBuildingType::Fence
		: BuildModeIndex == 1 ? EBuildingType::Furnace
		: BuildModeIndex == 2 ? EBuildingType::Chest
		: BuildModeIndex == 3 ? EBuildingType::Sprinkler
		: EBuildingType::MixingPot;
	GM->SpawnBuilding(Type, Location);
	FarmAudio::Play(this, TEXT("/Game/Art/Audio/build.build"));
	ShowToast(FString::Printf(TEXT("Placed %s"), *GetBuildLabel()));
}

void AFarmPlayerController::ToggleInventory()
{
	if (FlowState == EFarmFlowState::Inventory)
	{
		SetFlowState(EFarmFlowState::Playing);
		return;
	}
	SetFlowState(EFarmFlowState::Inventory);
}

void AFarmPlayerController::ToggleCraftMenu()
{
	if (FlowState == EFarmFlowState::Crafting)
	{
		SetFlowState(EFarmFlowState::Playing);
		return;
	}
	if (FlowState == EFarmFlowState::Inventory)
	{
		SetFlowState(EFarmFlowState::Playing);
	}
	SetFlowState(EFarmFlowState::Crafting);
}

const TArray<AFarmPlayerController::FShopEntry>& AFarmPlayerController::GetShopStock()
{
	static const TArray<FShopEntry> Stock = {
		{ TEXT("carrot_seed"), 3 }, { TEXT("potato_seed"), 5 }, { TEXT("corn_seed"), 6 },
		{ TEXT("tomato_seed"), 7 }, { TEXT("pumpkin_seed"), 10 },
		{ TEXT("hay"), 4 }, { TEXT("ore"), 8 }, { TEXT("wood"), 2 }, { TEXT("stone"), 2 },
		{ TEXT("apple"), 5 }, { TEXT("bread"), 8 }, { TEXT("whetstone"), 15 }
	};
	return Stock;
}

void AFarmPlayerController::OpenShop()
{
	if (!ShopWidget.IsValid() && GEngine && GEngine->GameViewport)
	{
		SAssignNew(ShopWidget, SFarmShopWidget).PlayerController(this);
		GEngine->GameViewport->AddViewportWidgetContent(ShopWidget.ToSharedRef());
	}
	if (!ShopWidget.IsValid()) return;
	SetFlowState(EFarmFlowState::Shop);
}

void AFarmPlayerController::CloseShop()
{
	SetFlowState(EFarmFlowState::Playing);
}

void AFarmPlayerController::BuyFromShop(FName ItemId, int32 Price)
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	UFarmInventoryComponent* Inventory = Farmer->GetInventory();
	if (!Inventory->SpendGold(Price))
	{
		ShowToast(TEXT("Not enough gold"));
		return;
	}
	Inventory->AddItem(ItemId, 1);
	if (AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr)
	{
		GM->NotifyProduced(ItemId, 1);
	}
	FarmAudio::Play(this, TEXT("/Game/Art/Audio/craft.craft"), 0.7f);
	ShowToast(FString::Printf(TEXT("Bought %s"), *FarmItems::LabelOf(ItemId)));
	if (ShopWidget.IsValid()) ShopWidget->Refresh();
}

void AFarmPlayerController::OpenSettings()
{
	if (!SettingsWidget.IsValid() && GEngine && GEngine->GameViewport)
	{
		SAssignNew(SettingsWidget, SFarmSettingsWidget).PlayerController(this);
		GEngine->GameViewport->AddViewportWidgetContent(SettingsWidget.ToSharedRef());
	}
	if (!SettingsWidget.IsValid()) return;
	FlowReturnState = FlowState;
	SetFlowState(EFarmFlowState::Settings);
}

void AFarmPlayerController::CloseSettings()
{
	SetFlowState(FlowReturnState == EFarmFlowState::Settings ? EFarmFlowState::Playing : FlowReturnState);
}

void AFarmPlayerController::ToggleFullscreen()
{
	if (!GEngine) return;
	if (UGameUserSettings* Settings = GEngine->GetGameUserSettings())
	{
		const bool bWasFullscreen = Settings->GetFullscreenMode() != EWindowMode::Windowed;
		Settings->SetFullscreenMode(bWasFullscreen ? EWindowMode::Windowed : EWindowMode::WindowedFullscreen);
		Settings->ApplySettings(false);
	}
	if (SettingsWidget.IsValid()) SettingsWidget->Refresh();
}

void AFarmPlayerController::CycleQuality()
{
	if (!GEngine) return;
	if (UGameUserSettings* Settings = GEngine->GetGameUserSettings())
	{
		int32 Level = Settings->GetOverallScalabilityLevel();
		if (Level < 0) Level = 2;
		Level = (Level + 1) % 4;
		Settings->SetOverallScalabilityLevel(Level);
		Settings->ApplySettings(false);
	}
	if (SettingsWidget.IsValid()) SettingsWidget->Refresh();
}

void AFarmPlayerController::CycleVolume()
{
	static const float Steps[] = { 1.f, 0.75f, 0.5f, 0.25f, 0.f };
	int32 Current = 0;
	for (int32 i = 0; i < UE_ARRAY_COUNT(Steps); ++i)
	{
		if (FMath::IsNearlyEqual(Steps[i], MasterVolume, 0.01f)) { Current = i; break; }
	}
	MasterVolume = Steps[(Current + 1) % UE_ARRAY_COUNT(Steps)];

	if (GEngine)
	{
		if (FAudioDevice* Audio = GEngine->GetMainAudioDevice().GetAudioDevice())
		{
			Audio->SetTransientPrimaryVolume(MasterVolume);
		}
	}
	if (GConfig)
	{
		GConfig->SetInt(TEXT("FarmGame.Audio"), TEXT("Volume"), GetMasterVolumePercent(), GGameUserSettingsIni);
		GConfig->Flush(false, GGameUserSettingsIni);
	}
	if (SettingsWidget.IsValid()) SettingsWidget->Refresh();
}

void AFarmPlayerController::SellAllAtShop()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	const int32 Earned = Farmer->GetInventory()->SellEverything();
	ShowToast(Earned > 0 ? FString::Printf(TEXT("Sold goods for %dg"), Earned) : TEXT("Nothing to sell"));
	FarmAudio::Play(this, TEXT("/Game/Art/Audio/craft.craft"), 0.7f);
	if (ShopWidget.IsValid()) ShopWidget->Refresh();
}

void AFarmPlayerController::EquipToolItem(FName ItemId)
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	if (Farmer->GetInventory()->GetCount(ItemId) <= 0)
	{
		ShowToast(FString::Printf(TEXT("No %s in the bag"), *FarmItems::LabelOf(ItemId)));
		return;
	}
	Farmer->GetInventory()->SetEquippedTool(ItemId);
	Farmer->UpdateToolVisual();
	ShowToast(FString::Printf(TEXT("Equipped %s"), *FarmItems::LabelOf(ItemId)));
	if (EquipWidget.IsValid()) EquipWidget->Refresh();
}

void AFarmPlayerController::ToggleEquipPanel()
{
	if (EquipWidget.IsValid() && EquipWidget->GetVisibility() == EVisibility::Visible)
	{
		CloseEquipPanel();
		return;
	}
	OpenEquipPanel();
}

void AFarmPlayerController::OpenEquipPanel()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory() || !GEngine || !GEngine->GameViewport) return;
	if (!EquipWidget.IsValid())
	{
		SAssignNew(EquipWidget, SFarmEquipWidget).PlayerController(this).Inventory(Farmer->GetInventory());
		GEngine->GameViewport->AddViewportWidgetContent(EquipWidget.ToSharedRef());
	}
	SetFlowState(EFarmFlowState::Equip);
}

void AFarmPlayerController::CloseEquipPanel()
{
	SetFlowState(EFarmFlowState::Playing);
}

void AFarmPlayerController::OpenStorage(AFarmBuilding* Chest)
{
	if (!Chest) return;
	OpenChest = Chest;
	if (!StorageWidget.IsValid() && GEngine && GEngine->GameViewport)
	{
		SAssignNew(StorageWidget, SFarmStorageWidget).PlayerController(this);
		GEngine->GameViewport->AddViewportWidgetContent(StorageWidget.ToSharedRef());
	}
	if (!StorageWidget.IsValid()) return;
	StorageWidget->SetChest(Chest);
	SetFlowState(EFarmFlowState::Storage);
}

void AFarmPlayerController::CloseStorage()
{
	SetFlowState(EFarmFlowState::Playing);
}

void AFarmPlayerController::StorageDepositAll()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory() || !OpenChest.IsValid()) return;
	const int32 Moved = Farmer->GetInventory()->DepositResources(OpenChest->GetStorageMutable());
	ShowToast(Moved > 0 ? FString::Printf(TEXT("Stored %d resources"), Moved) : TEXT("No resources to store"));
	if (StorageWidget.IsValid()) StorageWidget->Refresh();
}

void AFarmPlayerController::StorageWithdrawAll()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory() || !OpenChest.IsValid()) return;
	const int32 Moved = Farmer->GetInventory()->WithdrawResources(OpenChest->GetStorageMutable());
	ShowToast(Moved > 0 ? FString::Printf(TEXT("Took out %d resources"), Moved) : TEXT("Storage is empty"));
	if (StorageWidget.IsValid()) StorageWidget->Refresh();
}

void AFarmPlayerController::CycleEquipment()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	UFarmInventoryComponent* Inventory = Farmer->GetInventory();

	static const FName Tools[] = { TEXT("axe"), TEXT("pickaxe"), TEXT("steel_axe"), TEXT("steel_pickaxe") };
	TArray<FName> Owned;
	for (const FName& Id : Tools)
	{
		if (Inventory->GetCount(Id) > 0) Owned.Add(Id);
	}
	if (Owned.Num() == 0)
	{
		Inventory->SetEquippedTool(NAME_None);
		ShowToast(TEXT("No tools to equip"));
		return;
	}

	int32 Current = Owned.IndexOfByKey(Inventory->EquippedTool);
	const FName Next = Owned[(Current + 1) % Owned.Num()];
	Inventory->SetEquippedTool(Next);
	FarmAudio::Play(this, TEXT("/Game/Art/Audio/pop.pop"), 0.6f);
	ShowToast(FString::Printf(TEXT("Equipped %s"), *FarmItems::LabelOf(Next)));
}

void AFarmPlayerController::EatFood()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !Farmer->GetInventory()) return;
	UFarmInventoryComponent* Inventory = Farmer->GetInventory();

	if (Inventory->GetCount(TEXT("potion_green")) > 0)
	{
		Inventory->RemoveItem(TEXT("potion_green"), 1);
		Farmer->ApplySpeedBuff(8.f);
		ShowToast(TEXT("Drank a speed potion"));
		return;
	}
	if (Inventory->GetCount(TEXT("potion_black")) > 0)
	{
		Inventory->RemoveItem(TEXT("potion_black"), 1);
		Farmer->ApplyPoison(10.f);
		ShowToast(TEXT("Drank a poison vial"));
		return;
	}

	struct FFood { FName Id; int32 Heal; };
	const FFood Foods[] = { { TEXT("cooked_fish"), 30 }, { TEXT("soup"), 25 }, { TEXT("bread"), 20 }, { TEXT("cheese"), 15 }, { TEXT("apple"), 10 }, { TEXT("fish"), 12 }, { TEXT("meat"), 15 }, { TEXT("milk"), 8 }, { TEXT("egg"), 5 } };
	for (const FFood& Food : Foods)
	{
		if (Inventory->GetCount(Food.Id) > 0)
		{
			Inventory->RemoveItem(Food.Id, 1);
			Farmer->Heal(Food.Heal);
			Farmer->RestoreHunger(25);
			FarmAudio::Play(this, TEXT("/Game/Art/Audio/pop.pop"), 0.8f);
			ShowToast(FString::Printf(TEXT("Ate %s (+%d HP)"), *FarmItems::LabelOf(Food.Id), Food.Heal));
			return;
		}
	}
	ShowToast(TEXT("No food in the bag"));
}

bool AFarmPlayerController::IsShopOpen() const
{
	return FlowState == EFarmFlowState::Shop;
}

void AFarmPlayerController::SetFlowState(EFarmFlowState NewState)
{
	FlowState = NewState;

	auto Collapse = [](auto& Widget)
	{
		if (Widget.IsValid()) Widget->SetVisibility(EVisibility::Collapsed);
	};
	Collapse(MenuWidget);
	Collapse(InventoryWidget);
	Collapse(ShopWidget);
	Collapse(StorageWidget);
	Collapse(EquipWidget);
	Collapse(SettingsWidget);

	TSharedPtr<SWidget> Focus;
	switch (NewState)
	{
	case EFarmFlowState::StartMenu:
	case EFarmFlowState::Paused:
		Focus = MenuWidget;
		if (MenuWidget.IsValid())
		{
			MenuWidget->SetStartMode(NewState == EFarmFlowState::StartMenu);
			MenuWidget->RefreshLabels();
			MenuWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	case EFarmFlowState::Shop:
		Focus = ShopWidget;
		if (ShopWidget.IsValid())
		{
			ShopWidget->Refresh();
			ShopWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	case EFarmFlowState::Storage:
		Focus = StorageWidget;
		if (StorageWidget.IsValid())
		{
			StorageWidget->Refresh();
			StorageWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	case EFarmFlowState::Equip:
		Focus = EquipWidget;
		if (EquipWidget.IsValid())
		{
			EquipWidget->Refresh();
			EquipWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	case EFarmFlowState::Inventory:
		Focus = InventoryWidget;
		if (InventoryWidget.IsValid())
		{
			InventoryWidget->Refresh();
			InventoryWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	case EFarmFlowState::Settings:
		Focus = SettingsWidget;
		if (SettingsWidget.IsValid())
		{
			SettingsWidget->Refresh();
			SettingsWidget->SetVisibility(EVisibility::Visible);
		}
		break;
	default:
		break;
	}

	const bool bPlaying = NewState == EFarmFlowState::Playing || NewState == EFarmFlowState::Crafting;
	bShowMouseCursor = !bPlaying;
	if (bPlaying)
	{
		SetInputMode(FInputModeGameOnly());
	}
	else
	{
		FInputModeUIOnly InputMode;
		if (Focus.IsValid()) InputMode.SetWidgetToFocus(Focus);
		SetInputMode(InputMode);
		if (FSlateApplication::IsInitialized() && Focus.IsValid())
		{
			FSlateApplication::Get().SetKeyboardFocus(Focus, EFocusCause::SetDirectly);
		}
	}

	if (AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr)
	{
		GM->SetGamePaused(!bPlaying);
	}
	if (UIModel) UIModel->SyncViewState();
}

void AFarmPlayerController::ShowMenu(bool bStartMode)
{
	if (!MenuWidget.IsValid()) return;
	SetFlowState(bStartMode ? EFarmFlowState::StartMenu : EFarmFlowState::Paused);
}

void AFarmPlayerController::OnAutostart()
{
	SetFlowState(EFarmFlowState::Playing);
}

void AFarmPlayerController::HideMenu()
{
	SetFlowState(EFarmFlowState::Playing);
}

int32 AFarmPlayerController::GetMenuSlot() const
{
	const AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	return GM ? GM->GetSaveSlot() : 1;
}

bool AFarmPlayerController::HasSaveInSlot(int32 Slot) const
{
	const AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	return GM ? GM->HasSaveInSlot(Slot) : false;
}

void AFarmPlayerController::HandleMenuPrimary()
{
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!GM)
	{
		return;
	}

	if (FlowState != EFarmFlowState::StartMenu)
	{
		HideMenu();
		return;
	}

	if (GM->HasSaveInSlot(GM->GetSaveSlot()))
	{
		if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn()))
		{
			GM->LoadGame(Farmer);
		}
		GM->StartGame();
		HideMenu();
	}
	else
	{
		GM->NewGame();
	}
}

void AFarmPlayerController::DebugNewGame()
{
	HandleMenuNewGame();
}

void AFarmPlayerController::DebugDamage(int32 Amount)
{
	if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn()))
	{
		Farmer->ApplyDamage(Amount, nullptr);
	}
}

void AFarmPlayerController::DebugAttack()
{
	Attack();
}

void AFarmPlayerController::FarmKillAnimal()
{
	DebugKillAnimal();
}

void AFarmPlayerController::DebugSaveLoadEffects()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer) return;
	Farmer->ApplyPoison(20.f);
	Farmer->ApplySpeedBuff(15.f);
	TArray<FFarmSavedEffect> Before;
	Farmer->CaptureActiveEffects(Before);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: save/load test before=%d"), Before.Num());

	SaveGame();
	LoadGame();

	TArray<FFarmSavedEffect> After;
	Farmer->CaptureActiveEffects(After);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: save/load test after=%d"), After.Num());
	for (const FFarmSavedEffect& Effect : After)
	{
		UE_LOG(LogTemp, Log, TEXT("FarmGame: after load %s %.1fs"), *Effect.ClassPath, Effect.Remaining);
	}
}

void AFarmPlayerController::DebugCaptureEffects()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer) return;
	Farmer->ApplyPoison(10.f);
	Farmer->ApplySpeedBuff(8.f);
	TArray<FFarmSavedEffect> Effects;
	Farmer->CaptureActiveEffects(Effects);
	UE_LOG(LogTemp, Log, TEXT("FarmGame: captured %d active effects"), Effects.Num());
	for (const FFarmSavedEffect& Effect : Effects)
	{
		UE_LOG(LogTemp, Log, TEXT("FarmGame: captured effect %s %.1fs"), *Effect.ClassPath, Effect.Remaining);
	}
}

void AFarmPlayerController::DebugAnimalAbilities()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !GetWorld()) return;
	AFarmGameMode* GM = GetWorld()->GetAuthGameMode<AFarmGameMode>();
	if (!GM) return;

	for (AFarmAnimal* Animal : GM->Animals)
	{
		if (!Animal) continue;
		UAbilitySystemComponent* AbilitySystem = Animal->GetAbilitySystemComponent();
		if (!AbilitySystem) continue;

		FGameplayEventData Payload;
		Payload.Instigator = Animal;
		Payload.Target = Animal->IsHostile() ? static_cast<AActor*>(Farmer) : static_cast<AActor*>(Animal);
		if (Animal->IsHostile())
		{
			Payload.EventTag = TAG_Event_AnimalAttack.GetTag();
			const int32 Activated = AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
			UE_LOG(LogTemp, Log, TEXT("FarmGame: debug animal attack activated %d"), Activated);
		}
		else
		{
			Payload.EventTag = TAG_Event_AnimalProduce.GetTag();
			const int32 Activated = AbilitySystem->HandleGameplayEvent(Payload.EventTag, &Payload);
			UE_LOG(LogTemp, Log, TEXT("FarmGame: debug animal produce activated %d"), Activated);
		}
	}
}

void AFarmPlayerController::DebugInteract()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !GetWorld()) return;
	AActor* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (TActorIterator<AFarmAnimal> It(GetWorld()); It; ++It)
	{
		const float Dist = FVector::Dist2D(It->GetActorLocation(), Farmer->GetActorLocation());
		if (Dist >= BestDist) continue;
		Best = *It;
		BestDist = Dist;
	}
	if (!Best) return;
	Farmer->SetActorLocation(Best->GetActorLocation() + FVector(120.f, 0.f, 0.f));
	if (UAbilitySystemComponent* AbilitySystem = Farmer->GetAbilitySystemComponent())
	{
		FGameplayEventData Payload;
		Payload.EventTag = TAG_Event_Interact.GetTag();
		Payload.Instigator = Farmer;
		Payload.Target = Best;
		const int32 Activated = AbilitySystem->HandleGameplayEvent(TAG_Event_Interact.GetTag(), &Payload);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: debug interact activated %d target %s"), Activated, *Best->GetName());
	}
}

void AFarmPlayerController::DebugFarm()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!Farmer || !GM || GM->Plots.Num() == 0) return;
	AFarmPlot* Plot = GM->Plots[0];
	if (!Plot) return;
	Farmer->SetActorLocation(Plot->GetActorLocation() + FVector(150.f, 0.f, 0.f));
	if (UAbilitySystemComponent* AbilitySystem = Farmer->GetAbilitySystemComponent())
	{
		const FGameplayTag EventTag = FarmFarmEventTag(Plot->GetAvailableAction());
		if (!EventTag.IsValid()) return;
		FGameplayEventData Payload;
		Payload.EventTag = EventTag;
		Payload.Instigator = Farmer;
		Payload.Target = Plot;
		const int32 Activated = AbilitySystem->HandleGameplayEvent(EventTag, &Payload);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: debug farm activated %d (action %d)"), Activated, static_cast<int32>(Plot->GetAvailableAction()));
	}
}

void AFarmPlayerController::DebugKillAnimal()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!Farmer || !GM) return;
	AFarmAnimal* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (AFarmAnimal* Animal : GM->Animals)
	{
		if (!Animal || Animal->GetHealth() <= 0) continue;
		const float Dist = FVector::Dist2D(Animal->GetActorLocation(), Farmer->GetActorLocation());
		if (Dist >= BestDist) continue;
		Best = Animal;
		BestDist = Dist;
	}
	if (Best)
	{
		Farmer->SetActorLocation(Best->GetActorLocation() + FVector(140.f, 0.f, 0.f));
		Best->ApplyDamage(999, Farmer);
	}
}

void AFarmPlayerController::DebugGather()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	if (!Farmer || !GetWorld()) return;
	AFarmResourceNode* Best = nullptr;
	float BestDist = TNumericLimits<float>::Max();
	for (TActorIterator<AFarmResourceNode> It(GetWorld()); It; ++It)
	{
		if (It->GetRemaining() <= 0) continue;
		const float Dist = FVector::Dist2D(It->GetActorLocation(), Farmer->GetActorLocation());
		if (Dist >= BestDist) continue;
		Best = *It;
		BestDist = Dist;
	}
	if (Best)
	{
		Farmer->SetActorLocation(Best->GetActorLocation() + FVector(150.f, 0.f, 0.f));
		TryGatherNode(Best);
	}
}

void AFarmPlayerController::DebugHeal(int32 Amount)
{
	if (AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn()))
	{
		Farmer->Heal(Amount);
	}
}

void AFarmPlayerController::FarmNewGame()
{
	HandleMenuNewGame();
}

void AFarmPlayerController::HandleMenuNewGame()
{
	if (AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr)
	{
		GM->NewGame();
	}
}

void AFarmPlayerController::HandleMenuCycleSlot()
{
	if (AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr)
	{
		GM->SetSaveSlot((GM->GetSaveSlot() % 3) + 1);
	}
	if (MenuWidget.IsValid())
	{
		MenuWidget->RefreshLabels();
	}
}

void AFarmPlayerController::HandleMenuEscape()
{
	if (FlowState == EFarmFlowState::Paused)
	{
		HideMenu();
	}
}

void AFarmPlayerController::HandleMenuQuit()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, false);
}

void AFarmPlayerController::CancelMode()
{
	switch (FlowState)
	{
	case EFarmFlowState::Storage:
		CloseStorage();
		return;
	case EFarmFlowState::Shop:
		CloseShop();
		return;
	case EFarmFlowState::Equip:
		CloseEquipPanel();
		return;
	case EFarmFlowState::Inventory:
		SetFlowState(EFarmFlowState::Playing);
		return;
	case EFarmFlowState::Settings:
		CloseSettings();
		return;
	case EFarmFlowState::Paused:
		HideMenu();
		return;
	case EFarmFlowState::StartMenu:
		return;
	default:
		break;
	}

	if (FlowState == EFarmFlowState::Crafting)
	{
		SetFlowState(EFarmFlowState::Playing);
		return;
	}
	if (IsBuildMode())
	{
		ExitBuildMode();
		return;
	}
	ShowMenu(false);
}

bool AFarmPlayerController::IsNearMixingPot() const
{
	APawn* MyPawn = GetPawn();
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!MyPawn || !GM) return false;
	for (const AFarmBuilding* Building : GM->Buildings)
	{
		if (Building && Building->GetBuildingType() == EBuildingType::MixingPot &&
			FVector::Dist2D(MyPawn->GetActorLocation(), Building->GetActorLocation()) < 320.f)
		{
			return true;
		}
	}
	return false;
}

bool AFarmPlayerController::IsNearFurnace() const
{
	APawn* MyPawn = GetPawn();
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!MyPawn || !GM) return false;
	for (const AFarmBuilding* Building : GM->Buildings)
	{
		if (Building && Building->GetBuildingType() == EBuildingType::Furnace &&
			FVector::Dist2D(MyPawn->GetActorLocation(), Building->GetActorLocation()) < 320.f)
		{
			return true;
		}
	}
	return false;
}

bool AFarmPlayerController::CanCraftRecipe(int32 Index) const
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	const TArray<FCraftRecipe>& Recipes = FarmRecipes::All();
	if (!Farmer || !Recipes.IsValidIndex(Index)) return false;
	if (Recipes[Index].bNeedsFurnace && !IsNearFurnace()) return false;
	if (Recipes[Index].bNeedsMixingPot && !IsNearMixingPot()) return false;
	return Farmer->GetInventory()->CanCraft(Recipes[Index]);
}

void AFarmPlayerController::CraftRecipe(int32 Index)
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	const TArray<FCraftRecipe>& Recipes = FarmRecipes::All();
	if (!Farmer || !Recipes.IsValidIndex(Index)) return;

	const FCraftRecipe& Recipe = Recipes[Index];
	if (Recipe.bNeedsMixingPot && !IsNearMixingPot())
	{
		ShowToast(TEXT("Need a mixing pot nearby"));
		return;
	}
	if (Recipe.bNeedsFurnace && !IsNearFurnace())
	{
		ShowToast(TEXT("Stand next to a furnace to smelt"));
		return;
	}
	if (Farmer->GetInventory()->Craft(Recipe))
	{
		FarmAudio::Play(this, TEXT("/Game/Art/Audio/craft.craft"));
		if (AFarmGameMode* Gm = GetWorld()->GetAuthGameMode<AFarmGameMode>()) Gm->NotifyProduced(Recipe.OutputId, Recipe.OutputCount);
		UE_LOG(LogTemp, Log, TEXT("FarmGame: crafted %s"), *Recipe.OutputId.ToString());
		ShowToast(FString::Printf(TEXT("Crafted %s"), *FarmItems::LabelOf(Recipe.OutputId)));
	}
	else
	{
		ShowToast(TEXT("Missing ingredients"));
	}
}

void AFarmPlayerController::Craft1() { CraftRecipe(0); }
void AFarmPlayerController::Craft2() { CraftRecipe(1); }
void AFarmPlayerController::Craft3() { CraftRecipe(2); }
void AFarmPlayerController::Craft4() { CraftRecipe(3); }
void AFarmPlayerController::Craft5() { CraftRecipe(4); }

void AFarmPlayerController::CycleSeed()
{
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!GM || GM->Crops.Num() == 0) return;
	SelectedCropIndex = (SelectedCropIndex + 1) % GM->Crops.Num();
	ShowToast(FString::Printf(TEXT("Selected seed: %s"), *GetSelectedCropLabel()));
}

void AFarmPlayerController::BuySeed()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!Farmer || !GM || !CurrentTarget.IsValid() || !Cast<AFarmBin>(CurrentTarget.Get())) return;

	const FCropDef* Crop = GM->FindCrop(GetSelectedCropId());
	if (!Crop) return;
	if (Farmer->GetInventory()->BuyItem(FarmItems::SeedId(Crop->Id), 1))
	{
		ShowToast(FString::Printf(TEXT("Bought 1 %s seed for %d gold"), *Crop->DisplayName.ToString(), Crop->SeedCost));
	}
	else
	{
		ShowToast(TEXT("Not enough gold"));
	}
}

void AFarmPlayerController::SaveGame()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (Farmer && GM)
	{
		GM->SaveGame(Farmer);
		ShowToast(TEXT("Game saved (Ctrl+L to load)"));
	}
}

void AFarmPlayerController::LoadGame()
{
	AFarmCharacter* Farmer = Cast<AFarmCharacter>(GetPawn());
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (Farmer && GM)
	{
		ShowToast(GM->LoadGame(Farmer) ? TEXT("Game loaded") : TEXT("No save found"));
	}
}

void AFarmPlayerController::Sleep()
{
	AFarmGameMode* GM = GetWorld() ? GetWorld()->GetAuthGameMode<AFarmGameMode>() : nullptr;
	if (!GM) return;
	const int32 Before = GM->GetDay();
	GM->AdvanceDay();
	ShowToast(FString::Printf(TEXT("You sleep... day %d -> %d"), Before, GM->GetDay()));
}

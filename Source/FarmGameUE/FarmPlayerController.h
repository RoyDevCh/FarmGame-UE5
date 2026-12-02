#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "FarmPlayerController.generated.h"

class AFarmPlot;
class AFarmBin;
class AFarmBuilding;
class SFarmInventoryWidget;
class SFarmMenuWidget;
class SFarmShopWidget;
class SFarmSettingsWidget;
class SFarmStorageWidget;
class SFarmEquipWidget;
class UFarmUIModel;
class UFarmUIModel;
class AFarmBuilding;

enum class EFarmFlowState : uint8
{
	StartMenu,
	Playing,
	Crafting,
	Paused,
	Shop,
	Storage,
	Equip,
	Inventory,
	Settings
};

UCLASS()
class FARMGAMEUE_API AFarmPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AFarmPlayerController();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaSeconds) override;

	FName GetSelectedCropId() const;
	FString GetSelectedCropLabel() const;
	FString GetPromptText() const;
	/** Lazily created view model that Slate panels subscribe to. */
	UFarmUIModel* GetUIModel();

	void ShowToast(const FString& Text);
	const FString& GetToastText() const { return ToastText; }
	float GetToastEndTime() const { return ToastEndTime; }
	float GetToastAlpha() const;

	AActor* GetInteractTarget() const { return CurrentTarget.Get(); }

	void Interact();
	void CycleSeed();
	void BuySeed();
	void SaveGame();
	void LoadGame();
	void Sleep();

	void Attack();
	void ToggleInventory();
	void EatFood();
	void CycleEquipment();
	/** Action gate used by gathering: stamina + short cooldown. */
	/** Activates the GAS gathering ability against the nearest node. */
	void TryGatherNode(class AFarmResourceNode* Node);
	void SharpenTool();
	bool IsInventoryOpen() const { return FlowState == EFarmFlowState::Inventory; }
	bool IsSlateInventoryActive() const { return InventoryWidget.IsValid(); }

	struct FShopEntry
	{
		FName Id;
		int32 Price = 0;
	};
	static const TArray<FShopEntry>& GetShopStock();
	void OpenShop();
	void CloseShop();
	void BuyFromShop(FName ItemId, int32 Price);
	void SellAllAtShop();
	void OpenEquipPanel();
	void CloseEquipPanel();
	void ToggleEquipPanel();
	void EquipToolItem(FName ItemId);
	void OpenStorage(AFarmBuilding* Chest);
	void CloseStorage();
	void StorageDepositAll();
	void StorageWithdrawAll();
	void OpenSettings();
	void CloseSettings();
	void ToggleFullscreen();
	void CycleQuality();
	void CycleVolume();
	int32 GetMasterVolumePercent() const { return FMath::RoundToInt(MasterVolume * 100.f); }
	float GetMasterVolume() const { return MasterVolume; }
	bool IsShopOpen() const;
	/** Single source of truth for panels, pause, input mode and cursor. */
	void SetFlowState(EFarmFlowState NewState);
	EFarmFlowState GetFlowState() const { return FlowState; }

	// Start / pause menu
	void HandleMenuPrimary();
	void HandleMenuEscape();
	void HandleMenuQuit();
	void HandleMenuNewGame();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugNewGame();
	UFUNCTION(Exec) void FarmNewGame();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugDamage(int32 Amount);
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugHeal(int32 Amount);
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugAttack();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugGather();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugKillAnimal();
	UFUNCTION(Exec) void FarmKillAnimal();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugFarm();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugInteract();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugAnimalAbilities();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugCaptureEffects();
	UFUNCTION(BlueprintCallable, Category = "Farm") void DebugSaveLoadEffects();
	void HandleMenuCycleSlot();
	int32 GetMenuSlot() const;
	bool HasSaveInSlot(int32 Slot) const;
	void ShowMenu(bool bStartMode);
	void HideMenu();
	/** Called by the game mode when the level was loaded with autostart. */
	void OnAutostart();
	void ToggleBuildMode();
	void ToggleCraftMenu();
	void CancelMode();
	void CraftRecipe(int32 Index);
	void Craft1();
	void Craft2();
	void Craft3();
	void Craft4();
	void Craft5();

	bool IsBuildMode() const { return BuildModeIndex >= 0; }
	bool IsCraftMenuOpen() const { return FlowState == EFarmFlowState::Crafting; }
	int32 GetBuildModeIndex() const { return BuildModeIndex; }
	FString GetBuildLabel() const;
	bool IsNearFurnace() const;
	bool IsNearMixingPot() const;
	bool CanCraftRecipe(int32 Index) const;

protected:
	TWeakObjectPtr<AActor> CurrentTarget;
	int32 SelectedCropIndex = 0;
	FString ToastText;
	float ToastEndTime = 0.f;

	int32 BuildModeIndex = -1;
	TSharedPtr<SFarmInventoryWidget> InventoryWidget;
	TSharedPtr<SFarmMenuWidget> MenuWidget;
	TSharedPtr<SFarmShopWidget> ShopWidget;
	TSharedPtr<SFarmSettingsWidget> SettingsWidget;
	TSharedPtr<SFarmStorageWidget> StorageWidget;
	TSharedPtr<SFarmEquipWidget> EquipWidget;
	UPROPERTY() UFarmUIModel* UIModel = nullptr;
	TWeakObjectPtr<AFarmBuilding> OpenChest;
	EFarmFlowState FlowState = EFarmFlowState::StartMenu;
	EFarmFlowState FlowReturnState = EFarmFlowState::Playing;
	float MasterVolume = 1.f;

	UPROPERTY() AFarmBuilding* Ghost = nullptr;

	void UpdateTarget();
	void UpdateGhost();
	void PlaceBuilding();
	void ExitBuildMode();
};

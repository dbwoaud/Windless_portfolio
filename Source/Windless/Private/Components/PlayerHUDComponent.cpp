#include "Components/PlayerHUDComponent.h"
#include "Components/AttributeComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/QuickSlotComponent.h"
#include "Components/MaintenanceComponent.h"
#include "Components/PlayerSaveComponent.h"
#include "GameFramework/PlayerController.h"
#include "HUD/WindlessHUD.h"
#include "HUD/WindlessOverlay.h"
#include "UI/ViewModel/PlayerStatusViewModel.h"
#include "UI/ViewModel/BodyStatusViewModel.h"
#include "UI/ViewModel/QuickSlotViewModel.h"

UPlayerHUDComponent::UPlayerHUDComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UPlayerHUDComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	RefreshGauges();
}

void UPlayerHUDComponent::Initialize(APlayerController* playerController)
{
	RefreshStatus();
	RefreshQuickSlots();
	if (bodyParts)
		bodyParts->BroadcastAllParts();

	const AWindlessHUD* windlessHUD = playerController ? Cast<AWindlessHUD>(playerController->GetHUD()) : nullptr;
	UWindlessOverlay* overlay = windlessHUD ? windlessHUD->GetWindlessOverlay() : nullptr;
	if (!overlay)
		return;

	overlay->BindStatusViewModel(statusViewModel);
	overlay->BindBodyStatusViewModel(bodyStatusViewModel);
	overlay->BindQuickSlotViewModel(quickSlotViewModel);
}

void UPlayerHUDComponent::ToggleBodyStatus()
{
	if (bodyStatusViewModel)
		bodyStatusViewModel->SetPanelVisible(!bodyStatusViewModel->IsPanelVisible());
}

void UPlayerHUDComponent::BeginPlay()
{
	Super::BeginPlay();

	statusViewModel = NewObject<UPlayerStatusViewModel>(this);
	bodyStatusViewModel = NewObject<UBodyStatusViewModel>(this);
	quickSlotViewModel = NewObject<UQuickSlotViewModel>(this);

	AActor* owner = GetOwner();
	if (!owner)
		return;

	PrimaryComponentTick.AddPrerequisite(owner, owner->PrimaryActorTick);

	attributes = owner->FindComponentByClass<UAttributeComponent>();
	bodyParts = owner->FindComponentByClass<UBodyPartComponent>();
	inventory = owner->FindComponentByClass<UInventoryComponent>();
	quickSlots = owner->FindComponentByClass<UQuickSlotComponent>();

	if (bodyParts)
		bodyParts->onBodyPartChanged.AddDynamic(this, &UPlayerHUDComponent::HandleBodyPartChanged);

	if (attributes)
	{
		attributes->onChaosStateChanged.AddDynamic(this, &UPlayerHUDComponent::HandleChaosStateChanged);
		attributes->onMoltingChanged.AddDynamic(this, &UPlayerHUDComponent::HandleMoltingChanged);
	}

	if (inventory)
		inventory->OnQuickSlotChanged.AddDynamic(this, &UPlayerHUDComponent::HandleQuickSlotChanged);

	if (quickSlots)
		quickSlots->OnHighlightChanged.AddDynamic(this, &UPlayerHUDComponent::HandleQuickSlotHighlightChanged);

	if (UMaintenanceComponent* maintenance = owner->FindComponentByClass<UMaintenanceComponent>())
		maintenance->onMaintenanceStateChanged.AddDynamic(this, &UPlayerHUDComponent::HandleMaintenanceStateChanged);

	if (UPlayerSaveComponent* saveComponent = owner->FindComponentByClass<UPlayerSaveComponent>())
		saveComponent->onSaveApplied.AddUObject(this, &UPlayerHUDComponent::RefreshQuickSlots);
}

void UPlayerHUDComponent::HandleBodyPartChanged(EBodyPart part, float healthPercent, bool bInjured, bool bDisabled)
{
	if (!bodyParts)
		return;

	if (bodyStatusViewModel)
	{
		FBodyPartView view;
		view.health = bodyParts->GetPartHealth(part);
		view.maxHealth = bodyParts->GetPartMaxHealth(part);
		view.bInjured = bInjured;
		view.bDisabled = bDisabled;
		bodyStatusViewModel->SetPart(part, view);
	}

	if (statusViewModel)
		statusViewModel->SetHealthPercent(bodyParts->GetTotalHealthPercent());
}

void UPlayerHUDComponent::HandleChaosStateChanged(EChaosState newState)
{
	if (statusViewModel)
		statusViewModel->SetChaosState(newState);
}

void UPlayerHUDComponent::HandleMoltingChanged(int32 newLevel, float expPercent)
{
	if (statusViewModel && attributes)
		statusViewModel->SetMoltStones(attributes->GetMoltStones());
}

void UPlayerHUDComponent::HandleQuickSlotChanged(EQuickSlot quickSlot)
{
	RefreshQuickSlots();
}

void UPlayerHUDComponent::HandleQuickSlotHighlightChanged(EQuickSlot quickSlot)
{
	if (quickSlotViewModel)
		quickSlotViewModel->SetSelectedSlot(quickSlot);
}

void UPlayerHUDComponent::HandleMaintenanceStateChanged(bool bInMaintenance)
{
	if (statusViewModel)
		statusViewModel->SetHudVisible(!bInMaintenance);
}

void UPlayerHUDComponent::RefreshStatus()
{
	if (!statusViewModel)
		return;

	if (attributes)
	{
		statusViewModel->SetStaminaPercent(attributes->GetStaminaPercent());
		statusViewModel->SetStaminaLockRatio(attributes->GetStaminaLockRatio());
		statusViewModel->SetChaosPercent(attributes->GetChaosPercent());
		statusViewModel->SetChaosState(attributes->GetChaosState());
		statusViewModel->SetMoltStones(attributes->GetMoltStones());
	}

	if (bodyParts)
		statusViewModel->SetHealthPercent(bodyParts->GetTotalHealthPercent());
}

void UPlayerHUDComponent::RefreshGauges()
{
	if (statusViewModel && attributes)
	{
		statusViewModel->SetStaminaPercent(attributes->GetStaminaPercent());
		statusViewModel->SetChaosPercent(attributes->GetChaosPercent());
		statusViewModel->SetStaminaLockRatio(attributes->GetStaminaLockRatio());
	}

	if (quickSlotViewModel && quickSlots)
	{
		for (uint8 i = (uint8)EQuickSlot::EQS_Recovery; i < (uint8)EQuickSlot::EQS_MAX; ++i)
		{
			const EQuickSlot quickSlot = (EQuickSlot)i;
			quickSlotViewModel->SetCooldownRatio(quickSlot, quickSlots->GetSlotCooldownRatio(quickSlot));
		}
	}
}

void UPlayerHUDComponent::RefreshQuickSlots()
{
	if (!quickSlotViewModel || !inventory)
		return;

	for (uint8 i = (uint8)EQuickSlot::EQS_Recovery; i < (uint8)EQuickSlot::EQS_MAX; ++i)
	{
		const EQuickSlot quickSlot = (EQuickSlot)i;
		const int64 uid = inventory->GetQuickSlotInstanceUID(quickSlot);

		if (uid == 0)
		{
			quickSlotViewModel->SetContent(quickSlot, nullptr, 0);
			continue;
		}

		const FItemInstance inst = inventory->FindInstance(uid);
		FItemData data;
		if (!inventory->GetItemData(inst.itemId, data))
			continue;

		quickSlotViewModel->SetContent(quickSlot, data.icon, inst.currentStackCount);
	}
}

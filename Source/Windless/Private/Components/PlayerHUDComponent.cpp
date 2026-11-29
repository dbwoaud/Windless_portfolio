#include "Components/PlayerHUDComponent.h"
#include "Components/AttributeComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/InventoryComponent.h"
#include "Components/QuickSlotComponent.h"
#include "Components/MaintenanceComponent.h"
#include "Components/PlayerSaveComponent.h"
#include "HUD/WindlessHUD.h"
#include "HUD/WindlessOverlay.h"
#include "GameFramework/PlayerController.h"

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
	AWindlessHUD* windlessHUD = playerController ? Cast<AWindlessHUD>(playerController->GetHUD()) : nullptr;
	overlay = windlessHUD ? windlessHUD->GetWindlessOverlay() : nullptr;
	if (!overlay)
		return;

	if (bodyParts)
		bodyParts->BroadcastAllParts();

	if (attributes)
	{
		overlay->SetStaminaBarPercent(1.f);
		overlay->SetChaosBarPercent(attributes->GetChaosPercent());
		overlay->SetMoltStones(attributes->GetMoltStones());
	}

	RefreshQuickSlots();
}

void UPlayerHUDComponent::ToggleBodyStatus()
{
	if (!overlay)
		return;

	overlay->ToggleBodyStatus();
	if (overlay->IsBodyStatusVisible() && bodyParts)
		bodyParts->BroadcastAllParts();
}

void UPlayerHUDComponent::RefreshQuickSlots()
{
	if (!overlay || !inventory)
		return;

	for (uint8 i = (uint8)EQuickSlot::EQS_Recovery; i < (uint8)EQuickSlot::EQS_MAX; ++i)
	{
		const EQuickSlot quickSlot = (EQuickSlot)i;
		const int64 uid = inventory->GetQuickSlotInstanceUID(quickSlot);

		if (uid == 0)
		{
			overlay->UpdateQuickSlot(quickSlot, nullptr, 0);
			continue;
		}

		const FItemInstance inst = inventory->FindInstance(uid);
		FItemData data;
		if (!inventory->GetItemData(inst.itemId, data))
			continue;

		overlay->UpdateQuickSlot(quickSlot, data.icon, inst.currentStackCount);
	}
}

void UPlayerHUDComponent::BeginPlay()
{
	Super::BeginPlay();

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
	if (!overlay)
		return;

	overlay->UpdateBodyPart(part, healthPercent, bInjured, bDisabled);
	if (bodyParts)
		overlay->SetHealthBarPercent(bodyParts->GetTotalHealthPercent());
}

void UPlayerHUDComponent::HandleChaosStateChanged(EChaosState newState)
{
	if (overlay)
		overlay->SetChaosBarColor(newState);
}

void UPlayerHUDComponent::HandleMoltingChanged(int32 newLevel, float expPercent)
{
	if (overlay && attributes)
		overlay->SetMoltStones(attributes->GetMoltStones());
}

void UPlayerHUDComponent::HandleQuickSlotChanged(EQuickSlot quickSlot)
{
	RefreshQuickSlots();
}

void UPlayerHUDComponent::HandleQuickSlotHighlightChanged(EQuickSlot quickSlot)
{
	if (overlay)
		overlay->SetSelectedQuickSlot(quickSlot);
}

void UPlayerHUDComponent::HandleMaintenanceStateChanged(bool bInMaintenance)
{
	if (overlay)
		overlay->SetRenderOpacity(bInMaintenance ? 0.f : 1.f);
}

void UPlayerHUDComponent::RefreshGauges()
{
	if (!overlay)
		return;

	if (attributes)
	{
		overlay->SetStaminaBarPercent(attributes->GetStaminaPercent());
		overlay->SetChaosBarPercent(attributes->GetChaosPercent());
		overlay->SetStaminaLockRatio(attributes->GetStaminaLockRatio());
	}

	if (quickSlots)
	{
		for (uint8 i = (uint8)EQuickSlot::EQS_Recovery; i < (uint8)EQuickSlot::EQS_MAX; ++i)
		{
			const EQuickSlot quickSlot = (EQuickSlot)i;
			overlay->SetQuickSlotCooldown(quickSlot, quickSlots->GetSlotCooldownRatio(quickSlot));
		}
	}
}
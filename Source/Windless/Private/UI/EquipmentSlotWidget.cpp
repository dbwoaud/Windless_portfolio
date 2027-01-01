#include "UI/EquipmentSlotWidget.h"
#include "Components/Image.h"
#include "Components/InventoryComponent.h"
#include "Components/ItemCastComponent.h"
#include "Components/ProgressBar.h"
#include "UI/ItemDragDrop.h"
#include "UI/WindlessUIStyle.h"

void UEquipmentSlotWidget::InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget)
{
	WindlessUI::Bar(durabilityBar);
	Super::InitializeSlot(inventory, ownerWidget);
}

int64 UEquipmentSlotWidget::GetItemUID() const
{
	return owningInventory->GetEquippedInstanceUID(GetEquipSlot());
}

EEquipSlot UEquipmentSlotWidget::GetEquipSlot() const
{
	return owningInventory->GetOccupyingSlot(slotType);
}

void UEquipmentSlotWidget::ApplyItem(const WindlessItemSlot::FItemSlotView& view)
{
	const bool bMirrored = (GetEquipSlot() != slotType);
	const float displayOpacity = bMirrored ? 0.4f : 1.f;

	if (icon)
		icon->SetRenderOpacity(displayOpacity);

	/* 바탕 */
	if (gradeBorder)
	{
		gradeBorder->SetVisibility(view.bHasItem ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		gradeBorder->SetColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.5f));
		gradeBorder->SetRenderOpacity(displayOpacity);
	}

	/* 내구도 */
	WindlessItemSlot::ApplyDurability(durabilityBar, bMirrored ? WindlessItemSlot::FItemSlotView() : view);
}

void UEquipmentSlotWidget::SetupDrag(UItemDragDrop* op)
{
	op->sourceType = EDragSource::EDS_EquipSlot;
	op->sourceSlot = GetEquipSlot();
}

bool UEquipmentSlotWidget::CanAcceptItem(const UItemDragDrop* op) const
{
	const EBodyPart part = owningInventory->GetBodyPartForSlot(slotType);
	if (op->bUseOnly)
		return owningInventory->CanUseItemOnPart(op->instanceUID, part);

	const FItemData* data = owningInventory->FindItemData(owningInventory->FindInstance(op->instanceUID).itemId);
	if (!data || op->sourceType == EDragSource::EDS_QuickSlot)
		return false;

	if (data->category == EItemCategory::EIC_Equipment)
		return owningInventory->CanEquipToSlot(data->itemId, slotType);

	return data->category == EItemCategory::EIC_Consumable
		&& data->effectType != EItemEffect::EIE_Ammo
		&& part != EBodyPart::EBP_None;
}

bool UEquipmentSlotWidget::HandleItemDropped(const UItemDragDrop* op)
{
	const FItemData* data = owningInventory->FindItemData(owningInventory->FindInstance(op->instanceUID).itemId);
	if (!data)
		return false;

	if (data->category == EItemCategory::EIC_Equipment)
	{
		owningInventory->EquipItem(op->instanceUID, slotType);
		return true;
	}

	return CanAcceptItem(op) && UseItemOnPart(op->instanceUID, owningInventory->GetBodyPartForSlot(slotType));
}

bool UEquipmentSlotWidget::UseItemOnPart(int64 instanceUID, EBodyPart part) const
{
	const AActor* owner = owningInventory->GetOwner();
	UItemCastComponent* itemCast = owner ? owner->FindComponentByClass<UItemCastComponent>() : nullptr;
	return itemCast && itemCast->TryUseItem(instanceUID, part);
}
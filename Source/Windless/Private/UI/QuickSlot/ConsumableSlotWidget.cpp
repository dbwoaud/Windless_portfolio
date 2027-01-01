#include "UI/QuickSlot/ConsumableSlotWidget.h"
#include "Components/Image.h"
#include "Components/InventoryComponent.h"
#include "Components/TextBlock.h"
#include "UI/InventoryWidget.h"
#include "UI/ItemDragDrop.h"
#include "UI/WindlessUIStyle.h"

static const TCHAR* GetKeyLabel(EQuickSlot slotType)
{
	switch (slotType)
	{
	case EQuickSlot::EQS_Recovery: return TEXT("G");
	case EQuickSlot::EQS_Consume1: return TEXT("1");
	case EQuickSlot::EQS_Consume2: return TEXT("2");
	case EQuickSlot::EQS_Consume3: return TEXT("3");
	case EQuickSlot::EQS_Consume4: return TEXT("4");
	default:                       return TEXT("");
	}
}

void UConsumableSlotWidget::InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget)
{
	WindlessUI::Text(keyText, 10.f, 0, WindlessUI::Gold);
	WindlessUI::Text(countText, 10.f, 0, WindlessUI::Cream);

	if (keyText)
		keyText->SetText(FText::FromString(GetKeyLabel(slotType)));

	Super::InitializeSlot(inventory, ownerWidget);
}

int64 UConsumableSlotWidget::GetItemUID() const
{
	return owningInventory->GetQuickSlotInstanceUID(slotType);
}

void UConsumableSlotWidget::ApplyItem(const WindlessItemSlot::FItemSlotView& view)
{
	if (!countText)
		return;

	countText->SetText(FText::AsNumber(view.stackCount));
	countText->SetVisibility(view.bHasItem ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

void UConsumableSlotWidget::SetupDrag(UItemDragDrop* op)
{
	op->sourceType = EDragSource::EDS_QuickSlot;
	op->sourceQuickSlot = slotType;
	op->bUseOnly = (slotType == EQuickSlot::EQS_Recovery);

	if (owningInventoryWidget)
		owningInventoryWidget->BeginConsumableDrag(op);
}

bool UConsumableSlotWidget::IsDropTarget(const UItemDragDrop* op) const
{
	return !op->bUseOnly;
}

bool UConsumableSlotWidget::CanAcceptItem(const UItemDragDrop* op) const
{
	return owningInventory->CanAssignToQuickSlot(owningInventory->FindInstance(op->instanceUID).itemId, slotType);
}

bool UConsumableSlotWidget::HandleItemDropped(const UItemDragDrop* op)
{
	return owningInventory->EquipToQuickSlot(op->instanceUID, slotType);
}
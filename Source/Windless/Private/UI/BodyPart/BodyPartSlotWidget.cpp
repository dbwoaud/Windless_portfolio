#include "UI/BodyPart/BodyPartSlotWidget.h"
#include "Components/InventoryComponent.h"
#include "Components/BodyPartComponent.h"
#include "Components/ItemCastComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "UI/InventoryWidget.h"
#include "UI/ItemDragDrop.h"
#include "UI/ViewModel/BodyStatusViewModel.h"

void UBodyPartSlotWidget::InitializeSlot(UInventoryComponent* inventory, UBodyPartComponent* bodyParts, UInventoryWidget* ownerWidget)
{
	owningInventory = inventory;
	owningBodyParts = bodyParts;
	owningInventoryWidget = ownerWidget;

	ClearHighlight();
	RefreshSlot();
}

void UBodyPartSlotWidget::RefreshSlot()
{
	if (!owningBodyParts)
		return;

	FBodyPartView view;
	view.health = owningBodyParts->GetPartHealth(partType);
	view.maxHealth = owningBodyParts->GetPartMaxHealth(partType);

	if (hpBar)
		hpBar->SetPercent(UBodyStatusViewModel::GetHealthPercent(view));

	if (hpText)
		hpText->SetText(UBodyStatusViewModel::GetHealthText(view));
}

void UBodyPartSlotWidget::ClearHighlight()
{
	if (partImage)
		partImage->SetColorAndOpacity(normalColor);
}

bool UBodyPartSlotWidget::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	UItemDragDrop* op = Cast<UItemDragDrop>(InOperation);
	if (!op || !owningInventory)
		return false;

	if (owningInventoryWidget)
		owningInventoryWidget->HideAllPlacementHighlights();

	SetHighlight(owningInventory->CanUseItemOnPart(op->instanceUID, partType));
	return true;
}

void UBodyPartSlotWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
	ClearHighlight();
}

bool UBodyPartSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	ClearHighlight();

	UItemDragDrop* op = Cast<UItemDragDrop>(InOperation);
	if (!op || !owningInventory)
		return false;

	if (!owningInventory->CanUseItemOnPart(op->instanceUID, partType))
		return false;

	UItemCastComponent* itemCast = owningInventory->GetOwner()->FindComponentByClass<UItemCastComponent>();
	return itemCast && itemCast->TryUseItem(op->instanceUID, partType);
}

void UBodyPartSlotWidget::SetHighlight(bool bUsable)
{
	if (partImage)
		partImage->SetColorAndOpacity(bUsable ? usableColor : unusableColor);
}

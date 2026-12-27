#include "UI/BodyPart/BodyPartSlotWidget.h"
#include "Components/InventoryComponent.h"
#include "Components/ItemCastComponent.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "UI/InventoryWidget.h"
#include "UI/ItemDragDrop.h"
#include "UI/ViewModel/BodyStatusViewModel.h"

void UBodyPartSlotWidget::InitializeSlot(UInventoryComponent* inventory, UBodyStatusViewModel* bodyStatus, UInventoryWidget* ownerWidget)
{
	owningInventory = inventory;
	owningInventoryWidget = ownerWidget;

	ClearHighlight();
	BindBodyStatusViewModel(bodyStatus);
}

void UBodyPartSlotWidget::ClearHighlight()
{
	if (partImage)
		partImage->SetColorAndOpacity(normalColor);
}

void UBodyPartSlotWidget::NativeDestruct()
{
	BindBodyStatusViewModel(nullptr);
	Super::NativeDestruct();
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

void UBodyPartSlotWidget::BindBodyStatusViewModel(UBodyStatusViewModel* viewModel)
{
	UWindlessViewModel::Rebind(bodyStatusViewModel, viewModel, bodyStatusChangedHandle, this, &UBodyPartSlotWidget::HandleBodyStatusChanged);
}

void UBodyPartSlotWidget::SetHighlight(bool bUsable)
{
	if (partImage)
		partImage->SetColorAndOpacity(bUsable ? usableColor : unusableColor);
}

void UBodyPartSlotWidget::HandleBodyStatusChanged(uint8 field)
{
	if (!bodyStatusViewModel || partType == EBodyPart::EBP_None)
		return;

	if (UBodyStatusViewModel::GetFieldPart(static_cast<EBodyStatusField>(field)) != partType)
		return;

	const FBodyPartView& view = bodyStatusViewModel->GetPart(partType);
	if (hpBar)
		hpBar->SetPercent(UBodyStatusViewModel::GetHealthPercent(view));

	if (hpText)
		hpText->SetText(UBodyStatusViewModel::GetHealthText(view));
}

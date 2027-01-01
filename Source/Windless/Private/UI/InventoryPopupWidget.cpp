#include "UI/InventoryPopupWidget.h"
#include "Components/InventoryComponent.h"
#include "UI/InventoryWidget.h"
#include "UI/WindlessUIStyle.h"

void UInventoryPopupWidget::SetTarget(UInventoryWidget* ownerWidget, UInventoryComponent* inventory, int64 uid)
{
	owningInventoryWidget = ownerWidget;
	owningInventory = inventory;
	targetUID = uid;
}

bool UInventoryPopupWidget::HasValidTarget() const
{
	return owningInventory && owningInventory->FindInstance(targetUID).IsValid();
}

void UInventoryPopupWidget::ClosePopup()
{
	if (owningInventoryWidget)
		owningInventoryWidget->ClosePopup(this);
	else
		RemoveFromParent();
}

void UInventoryPopupWidget::NativeConstruct()
{
	Super::NativeConstruct();
	WindlessUI::StyleTree(this);
	SetIsFocusable(true);
}

FReply UInventoryPopupWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		ClosePopup();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply UInventoryPopupWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	const UWidget* panel = GetPopupPanel();
	if (panel && panel->GetCachedGeometry().IsUnderLocation(InMouseEvent.GetScreenSpacePosition()))
		return FReply::Handled();

	ClosePopup();
	return FReply::Handled();
}

const FItemData* UInventoryPopupWidget::FindTargetData() const
{
	return owningInventory ? owningInventory->FindItemData(owningInventory->FindInstance(targetUID).itemId) : nullptr;
}
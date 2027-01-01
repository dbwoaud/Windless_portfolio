#include "UI/InventorySlotWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Image.h"
#include "Components/InventoryComponent.h"
#include "UI/InventoryWidget.h"
#include "UI/ItemDragDrop.h"
#include "UI/WindlessUIStyle.h"

void UInventorySlotWidget::InitializeSlot(UInventoryComponent* inventory, UInventoryWidget* ownerWidget)
{
	owningInventory = inventory;
	owningInventoryWidget = ownerWidget;

	WindlessUI::EmptyIcon(emptyIcon);
	ClearSlotHighlight();
	RefreshSlot();
}

void UInventorySlotWidget::RefreshSlot()
{
	if (!owningInventory)
		return;

	const int64 uid = GetItemUID();
	const WindlessItemSlot::FItemSlotView view = WindlessItemSlot::ReadView(owningInventory, uid);

	WindlessItemSlot::ApplyIcon(this, icon, view);
	if (emptyIcon)
		emptyIcon->SetVisibility(view.bHasItem ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);

	ApplyItem(view);

	if (IsHovered() && owningInventoryWidget)
		owningInventoryWidget->SetHoveredItem(owningInventory, uid);
}

FReply UInventorySlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	const int64 uid = owningInventory ? GetItemUID() : 0;
	if (uid == 0)
		return FReply::Unhandled();

	/* 우클릭 시 팝업 출력 */
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		if (owningInventoryWidget && !InMouseEvent.IsShiftDown())
			owningInventoryWidget->OpenContextMenu(owningInventory, uid, GetEquipSlot(), InMouseEvent.GetScreenSpacePosition());

		return FReply::Handled();
	}

	/* 좌클릭 시 드래그 시작 */
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
		return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton).NativeReply;

	return FReply::Unhandled();
}

void UInventorySlotWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseEnter(InGeometry, InMouseEvent);

	if (!owningInventory || !owningInventoryWidget)
		return;

	const int64 uid = GetItemUID();
	owningInventoryWidget->SetHoveredItem(owningInventory, uid);
	owningInventoryWidget->BeginHoverInfo(owningInventory, uid);
}

void UInventorySlotWidget::NativeOnMouseLeave(const FPointerEvent& InMouseEvent)
{
	Super::NativeOnMouseLeave(InMouseEvent);

	if (!owningInventoryWidget)
		return;

	owningInventoryWidget->SetHoveredItem(nullptr, 0);
	owningInventoryWidget->CancelHoverInfo();
}

void UInventorySlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	const int64 uid = owningInventory ? GetItemUID() : 0;
	if (uid == 0)
		return;

	UItemDragDrop* op = Cast<UItemDragDrop>(UWidgetBlueprintLibrary::CreateDragDropOperation(UItemDragDrop::StaticClass()));
	if (!op)
		return;

	const float cellSize = owningInventoryWidget ? owningInventoryWidget->GetCellSize() : 48.f;
	op->instanceUID = uid;
	op->sourceInventory = owningInventory;
	op->Pivot = EDragPivot::MouseDown;
	op->DefaultDragVisual = WindlessItemSlot::MakeDragVisual(this, owningInventory, uid, cellSize);
	SetupDrag(op);

	OutOperation = op;
}

bool UInventorySlotWidget::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	const UItemDragDrop* op = Cast<UItemDragDrop>(InOperation);
	if (!op || !owningInventory || !IsDropTarget(op))
		return false;

	if (owningInventoryWidget)
		owningInventoryWidget->HideAllPlacementHighlights();

	SetSlotHighlight(IsFromOwnInventory(op) && CanAcceptItem(op));
	return true;
}

void UInventorySlotWidget::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
	ClearSlotHighlight();
}

bool UInventorySlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	ClearSlotHighlight();

	const UItemDragDrop* op = Cast<UItemDragDrop>(InOperation);
	if (!op || !owningInventory || !IsDropTarget(op))
		return false;

	if (owningInventoryWidget)
		owningInventoryWidget->HideAllPlacementHighlights();

	return IsFromOwnInventory(op) && HandleItemDropped(op);
}

void UInventorySlotWidget::SetSlotHighlight(bool bValid)
{
	if (!slotBackground)
		return;

	const FLinearColor color = bValid ? validColor : invalidColor;
	slotBackground->SetBrush(WindlessUI::Box(WindlessUI::Alpha(color, 0.45f), WindlessUI::Alpha(color, 1.f)));
}

void UInventorySlotWidget::ClearSlotHighlight()
{
	if (!slotBackground)
		return;

	slotBackground->SetBrush(WindlessUI::Tile(0.06f, 0.45f));
	slotBackground->SetColorAndOpacity(FLinearColor::White);
}

bool UInventorySlotWidget::IsFromOwnInventory(const UItemDragDrop* op) const
{
	return !op->bSplitDrag && op->sourceInventory == owningInventory;
}
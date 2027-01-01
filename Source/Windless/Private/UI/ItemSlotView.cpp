#include "UI/ItemSlotView.h"
#include "Components/InventoryComponent.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Engine/Texture2D.h"
#include "Items/StackRules.h"
#include "UI/WindlessUIStyle.h"

FText WindlessItemSlot::MakeGridQuantity(int32 stackCount, int32 carryCount, int32 carryLimit)
{
	if (carryLimit > 0)
	{
		return FText::FromString((stackCount > 1)
			? FString::Printf(TEXT("%d  (%d/%d)"), stackCount, carryCount, carryLimit)
			: FString::Printf(TEXT("(%d/%d)"), carryCount, carryLimit));
	}

	return (stackCount > 1) ? FText::AsNumber(stackCount) : FText::GetEmpty();
}

WindlessItemSlot::FItemSlotView WindlessItemSlot::MakeView(const FItemData& data, const FItemSlotSource& source)
{
	FItemSlotView view;
	view.bHasItem = true;

	/* 아이콘 */
	view.icon = data.icon;
	view.label = data.icon ? FText::GetEmpty() : data.itemName;
	view.iconAngle = source.bRotated ? 90.f : 0.f;

	/* 수량 */
	view.stackCount = source.stackCount;
	view.gridQuantity = MakeGridQuantity(source.stackCount, source.carryCount, source.carryLimit);
	view.bCarryLimitReached = WindlessStack::RemainingCarrySpace(source.carryLimit, source.carryCount) <= 0;

	/* 내구도 */
	view.bHasDurability = data.maxDurability > 0.f;
	if (view.bHasDurability)
	{
		view.durabilityPercent = source.durability / data.maxDurability;
		view.bBroken = source.durability <= 0.f;
	}

	return view;
}

WindlessItemSlot::FItemSlotView WindlessItemSlot::ReadView(const UInventoryComponent* inventory, int64 uid)
{
	if (!inventory)
		return FItemSlotView();

	const FItemInstance inst = inventory->FindInstance(uid);
	const FItemData* data = inventory->FindItemData(inst.itemId);
	if (!inst.IsValid() || !data)
		return FItemSlotView();

	FItemSlotSource source;
	source.stackCount = inst.currentStackCount;
	source.durability = inst.currentDurability;
	source.bRotated = inst.bIsRotated;
	source.carryCount = inventory->GetItemTotalCount(inst.itemId);
	source.carryLimit = inventory->GetCarryLimit(inst.itemId);
	return MakeView(*data, source);
}

void WindlessItemSlot::ApplyIcon(UUserWidget* owner, UImage* icon, const FItemSlotView& view)
{
	if (icon)
	{
		if (view.icon)
			icon->SetBrushFromTexture(view.icon);

		icon->SetVisibility(view.icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	}

	WindlessUI::NameLabel(owner, icon, view.label);
}

WINDLESS_API UWidget* WindlessItemSlot::MakeDragVisual(UObject* outer, const UInventoryComponent* inventory, int64 uid, float cellSize)
{
	if (!outer || !inventory)
		return nullptr;

	UImage* ghost = NewObject<UImage>(outer);
	if (UTexture2D* texture = ReadView(inventory, uid).icon)
		ghost->SetBrushFromTexture(texture);
	ghost->SetRenderOpacity(0.6f);

	int32 width = 1, height = 1;
	inventory->GetInstanceFootprint(uid, false, width, height);

	USizeBox* wrapper = NewObject<USizeBox>(outer);
	wrapper->SetWidthOverride(width * cellSize);
	wrapper->SetHeightOverride(height * cellSize);
	wrapper->AddChild(ghost);
	return wrapper;
}

void WindlessItemSlot::ApplyDurability(UProgressBar* bar, const FItemSlotView& view)
{
	if (!bar)
		return;

	if (view.bHasDurability)
		bar->SetPercent(view.durabilityPercent);

	bar->SetVisibility(view.bHasDurability ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}
#include "UI/ItemInfoWidgetBase.h"
#include "Components/InventoryComponent.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "UI/InventoryWidget.h"

void UItemInfoWidgetBase::SetupInfo(UInventoryWidget* inOwnerWidget, UInventoryComponent* inInventory, int64 uid)
{
	owningInventoryWidget = inOwnerWidget;
	owningInventory = inInventory;
	targetUID = uid;

	RefreshInfo();
}

void UItemInfoWidgetBase::RefreshInfo()
{
	FItemData data;
	WindlessItemInfo::FItemInfoSource source;
	if (!ReadTargetItem(data, source))
	{
		HandleInvalidTarget();
		return;
	}

	ApplyItemInfo(WindlessItemInfo::MakeView(data, source));
}

void UItemInfoWidgetBase::ApplyItemInfo(const WindlessItemInfo::FItemInfoView& view)
{
	if (itemNameText)
	{
		itemNameText->SetText(view.name);
		itemNameText->SetColorAndOpacity(FSlateColor(view.gradeColor));
	}

	if (categoryText)
		categoryText->SetText(view.category);

	if (statText)
		statText->SetText(view.stats);
}

void UItemInfoWidgetBase::HandleInvalidTarget()
{
	RemoveFromParent();
}

bool UItemInfoWidgetBase::ReadTargetItem(FItemData& outData, WindlessItemInfo::FItemInfoSource& outSource) const
{
	if (!owningInventory)
		return false;

	const FItemInstance inst = owningInventory->FindInstance(targetUID);
	if (!inst.IsValid() || !owningInventory->GetItemData(inst.itemId, outData))
		return false;

	outSource.durability = inst.currentDurability;
	outSource.stackCount = inst.currentStackCount;
	outSource.castTime = owningInventory->GetItemCastTime(targetUID);
	outSource.carryCount = owningInventory->GetItemTotalCount(inst.itemId);
	outSource.carryLimit = owningInventory->GetCarryLimit(inst.itemId);
	return true;
}
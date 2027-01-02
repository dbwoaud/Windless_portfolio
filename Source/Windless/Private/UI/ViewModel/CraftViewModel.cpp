#include "UI/ViewModel/CraftViewModel.h"

#define LOCTEXT_NAMESPACE "CraftViewModel"

void UCraftViewModel::SetCategory(ECraftCategory newCategory)
{
	category = newCategory;
	selectedRecipeId = NAME_None;
	craftCount = 1;
}

void UCraftViewModel::SetEntries(const TArray<FCraftRecipeEntry>& newEntries)
{
	entries = newEntries;

	if (!GetSelectedEntry())
	{
		selectedRecipeId = entries.IsEmpty() ? NAME_None : entries[0].recipeId;
		craftCount = 1;
	}

	craftCount = FMath::Clamp(craftCount, 1, GetMaxCount());
	BroadcastAll();
}

void UCraftViewModel::SelectRecipe(FName recipeId)
{
	selectedRecipeId = recipeId;
	craftCount = 1;

	NotifyField(ECraftField::Selection);
	NotifyField(ECraftField::Count);
}

void UCraftViewModel::SetCraftCount(int32 count)
{
	craftCount = FMath::Clamp(count, 1, GetMaxCount());
	NotifyField(ECraftField::Count);
}

const FCraftRecipeEntry* UCraftViewModel::GetSelectedEntry() const
{
	return entries.FindByPredicate([this](const FCraftRecipeEntry& entry) { return entry.recipeId == selectedRecipeId; });
}

int32 UCraftViewModel::GetMaxCount() const
{
	const FCraftRecipeEntry* selected = GetSelectedEntry();
	return selected ? FMath::Max(1, selected->maxCraftableCount) : 1;
}

bool UCraftViewModel::CanCraft() const
{
	const FCraftRecipeEntry* selected = GetSelectedEntry();
	return selected && selected->maxCraftableCount >= craftCount;
}

FText UCraftViewModel::GetCountText() const
{
	return FText::FromString(FString::Printf(TEXT("%d / %d"), craftCount, GetMaxCount()));
}

FText UCraftViewModel::GetBlockReasonText() const
{
	const FCraftRecipeEntry* selected = GetSelectedEntry();
	if (!selected || CanCraft())
		return FText::GetEmpty();

	switch (selected->blockReason)
	{
	case ECraftBlockReason::ECBR_NoMaterial:    return LOCTEXT("NoMaterial", "재료가 부족합니다");
	case ECraftBlockReason::ECBR_NoSpace:       return LOCTEXT("NoSpace", "소지품 공간이 부족합니다");
	case ECraftBlockReason::ECBR_GradeMismatch: return LOCTEXT("GradeMismatch", "이전 등급 창고가 필요합니다");
	case ECraftBlockReason::ECBR_CarryLimit:    return LOCTEXT("CarryLimit", "소지 한도를 초과합니다");
	default:                                    return LOCTEXT("CannotCraft", "제작할 수 없습니다");
	}
}

void UCraftViewModel::NotifyField(ECraftField field) const
{
	onFieldChanged.Broadcast(static_cast<uint8>(field));
}

#undef LOCTEXT_NAMESPACE

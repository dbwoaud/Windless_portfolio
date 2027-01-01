#include "UI/ItemInfoText.h"
#include "Components/InventoryComponent.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "Items/StackRules.h"

FString WindlessItemInfo::GetCategoryName(EItemCategory category)
{
	switch (category)
	{
	case EItemCategory::EIC_Equipment:  return TEXT("장비");
	case EItemCategory::EIC_Material:   return TEXT("재료");
	case EItemCategory::EIC_Consumable: return TEXT("소비");
	default:                            return TEXT("기타");
	}
}

FString WindlessItemInfo::GetGradeName(EItemGrade grade)
{
	switch (grade)
	{
	case EItemGrade::EIG_Common:    return TEXT("일반");
	case EItemGrade::EIG_Uncommon:  return TEXT("고급");
	case EItemGrade::EIG_Rare:      return TEXT("희귀");
	case EItemGrade::EIG_Unique:    return TEXT("유일");
	case EItemGrade::EIG_Legendary: return TEXT("전설");
	default:                        return TEXT("-");
	}
}

FString WindlessItemInfo::MakeCategoryLine(const FItemData& data)
{
	return FString::Printf(TEXT("%s  |  %s  |  %d x %d칸"),
		*GetCategoryName(data.category), *GetGradeName(data.grade), data.width, data.height);
}

TArray<FString> WindlessItemInfo::MakeStatLines(const FItemData& data, const FItemInfoSource& source)
{
	TArray<FString> lines;

	/* 내구도 */
	if (data.maxDurability > 0.f)
	{
		lines.Add(FString::Printf(TEXT("내구도  %.0f / %.0f%s"), source.durability, data.maxDurability,
			(source.durability <= 0.f) ? TEXT("  [파괴됨]") : TEXT("")));
	}

	/* 공격력 */
	if (!FMath::IsNearlyZero(data.attackPowerBonus))
		lines.Add(FString::Printf(TEXT("공격력  +%.0f"), data.attackPowerBonus));

	/* 생명력 */
	if (!FMath::IsNearlyZero(data.maxLimbHPBonus))
		lines.Add(FString::Printf(TEXT("부위 생명력  +%.0f"), data.maxLimbHPBonus));

	/* 소모성 아이템 */
	if (data.category == EItemCategory::EIC_Consumable)
	{
		if (!FMath::IsNearlyZero(data.effectAmount))
			lines.Add(FString::Printf(TEXT("효과량  %.0f"), data.effectAmount));

		if (source.castTime > 0.f)
			lines.Add(FString::Printf(TEXT("시전 시간  %.1f초"), source.castTime));

		if (data.cooldown > 0.f)
			lines.Add(FString::Printf(TEXT("재사용 대기  %.1f초"), data.cooldown));
	}

	/* 스택 표시 */
	if (data.bStackable)
		lines.Add(FString::Printf(TEXT("수량  %d / %d"), source.stackCount, data.maxStack));

	/* 소지 개수 제한 표시 */
	if (source.carryLimit > 0)
	{
		const bool bReached = WindlessStack::RemainingCarrySpace(source.carryLimit, source.carryCount) <= 0;
		lines.Add(FString::Printf(TEXT("소지 한도  %d / %d%s"), source.carryCount, source.carryLimit,
			bReached ? TEXT("  [한도 도달]") : TEXT("")));
	}

	/* 버리기 여부 */
	if (!data.bDroppable)
		lines.Add(TEXT("버릴 수 없는 아이템"));

	return lines;
}

WindlessItemInfo::FItemInfoView WindlessItemInfo::MakeView(const FItemData& data, const FItemInfoSource& source)
{
	FItemInfoView view;
	view.name = data.itemName;
	view.category = FText::FromString(MakeCategoryLine(data));
	view.stats = FText::FromString(FString::Join(MakeStatLines(data, source), TEXT("\n")));
	view.description = data.itemDescription;
	view.gradeColor = FLinearColor(GetItemGradeColor(data.grade));
	view.icon = data.icon;
	return view;
}

bool WindlessItemInfo::ReadView(const UInventoryComponent* inventory, int64 uid, FItemInfoView& outView)
{
	if (!inventory)
		return false;

	const FItemInstance inst = inventory->FindInstance(uid);
	const FItemData* data = inventory->FindItemData(inst.itemId);
	if (!inst.IsValid() || !data)
		return false;

	FItemInfoSource source;
	source.durability = inst.currentDurability;
	source.stackCount = inst.currentStackCount;
	source.castTime = inventory->GetItemCastTime(uid);
	source.carryCount = inventory->GetItemTotalCount(inst.itemId);
	source.carryLimit = inventory->GetCarryLimit(inst.itemId);

	outView = MakeView(*data, source);
	return true;
}

void WindlessItemInfo::ApplyTexts(UTextBlock* nameText, UTextBlock* categoryText, UTextBlock* statText, const FItemInfoView& view)
{
	if (nameText)
	{
		nameText->SetText(view.name);
		nameText->SetColorAndOpacity(FSlateColor(view.gradeColor));
	}

	if (categoryText)
		categoryText->SetText(view.category);

	if (statText)
		statText->SetText(view.stats);
}

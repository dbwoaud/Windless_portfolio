#include "UI/ViewModel/QuickSlotViewModel.h"
#include "Engine/Texture2D.h"

UQuickSlotViewModel::UQuickSlotViewModel()
{
	contents.SetNum(SlotCount);
}

void UQuickSlotViewModel::SetContent(EQuickSlot quickSlot, UTexture2D* icon, int32 count)
{
	const int32 index = GetSlotIndex(quickSlot);
	if (index == INDEX_NONE)
		return;

	FQuickSlotContent content;
	content.icon = icon;
	content.count = count;
	SetField(contents[index], content, MakeField(EQuickSlotFieldKind::Content, index));
}

void UQuickSlotViewModel::SetCooldownRatio(EQuickSlot quickSlot, float ratio)
{
	const int32 index = GetSlotIndex(quickSlot);
	if (index != INDEX_NONE)
		SetField(cooldownRatios[index], ratio, MakeField(EQuickSlotFieldKind::Cooldown, index));
}

void UQuickSlotViewModel::SetSelectedSlot(EQuickSlot quickSlot)
{
	const int32 selectedIndex = GetSlotIndex(quickSlot);
	for (int32 i = 0; i < SlotCount; ++i)
		SetField(selected[i], i == selectedIndex, MakeField(EQuickSlotFieldKind::Selected, i));
}

const FQuickSlotContent& UQuickSlotViewModel::GetContent(EQuickSlot quickSlot) const
{
	static const FQuickSlotContent emptyContent;

	const int32 index = GetSlotIndex(quickSlot);
	return contents.IsValidIndex(index) ? contents[index] : emptyContent;
}

float UQuickSlotViewModel::GetCooldownRatio(EQuickSlot quickSlot) const
{
	const int32 index = GetSlotIndex(quickSlot);
	return (index != INDEX_NONE) ? cooldownRatios[index] : 0.f;
}

bool UQuickSlotViewModel::IsSelected(EQuickSlot quickSlot) const
{
	const int32 index = GetSlotIndex(quickSlot);
	return index != INDEX_NONE && selected[index];
}

int32 UQuickSlotViewModel::GetSlotIndex(EQuickSlot quickSlot)
{
	const int32 index = static_cast<int32>(quickSlot) - static_cast<int32>(EQuickSlot::EQS_Recovery);
	return (index >= 0 && index < SlotCount) ? index : INDEX_NONE;
}

uint8 UQuickSlotViewModel::MakeField(EQuickSlotFieldKind kind, int32 slotIndex)
{
	return static_cast<uint8>(static_cast<int32>(kind) * SlotCount + slotIndex);
}

EQuickSlotFieldKind UQuickSlotViewModel::GetFieldKind(uint8 field)
{
	return static_cast<EQuickSlotFieldKind>(field / SlotCount);
}

EQuickSlot UQuickSlotViewModel::GetFieldSlot(uint8 field)
{
	return static_cast<EQuickSlot>(field % SlotCount + static_cast<int32>(EQuickSlot::EQS_Recovery));
}
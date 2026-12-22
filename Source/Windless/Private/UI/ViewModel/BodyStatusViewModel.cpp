#include "UI/ViewModel/BodyStatusViewModel.h"

void UBodyStatusViewModel::SetPart(EBodyPart part, const FBodyPartView& view)
{
	EBodyStatusField field = EBodyStatusField::Count;
	if (TryGetPartField(part, field))
		SetField(parts[static_cast<int32>(field)], view, field);
}

void UBodyStatusViewModel::SetPanelVisible(bool bVisible)
{
	SetField(bPanelVisible, bVisible, EBodyStatusField::PanelVisible);
}

const FBodyPartView& UBodyStatusViewModel::GetPart(EBodyPart part) const
{
	static const FBodyPartView emptyView;

	EBodyStatusField field = EBodyStatusField::Count;
	return TryGetPartField(part, field) ? parts[static_cast<int32>(field)] : emptyView;
}

bool UBodyStatusViewModel::TryGetPartField(EBodyPart part, EBodyStatusField& outField)
{
	const int32 index = static_cast<int32>(part) - static_cast<int32>(EBodyPart::EBP_Head);
	if (index < 0 || index >= PartCount)
		return false;

	outField = static_cast<EBodyStatusField>(index);
	return true;
}

EBodyPart UBodyStatusViewModel::GetFieldPart(EBodyStatusField field)
{
	const int32 index = static_cast<int32>(field);
	if (index >= PartCount)
		return EBodyPart::EBP_None;

	return static_cast<EBodyPart>(index + static_cast<int32>(EBodyPart::EBP_Head));
}

float UBodyStatusViewModel::GetHealthPercent(const FBodyPartView& view)
{
	return (view.maxHealth > 0.f) ? FMath::Clamp(view.health / view.maxHealth, 0.f, 1.f) : 0.f;
}

FLinearColor UBodyStatusViewModel::GetHealthBarColor(const FBodyPartView& view)
{
	if (view.bDisabled)
		return FLinearColor(0.25f, 0.f, 0.f, 1.f);

	if (view.bInjured)
		return FLinearColor(1.f, 0.85f, 0.1f, 1.f);

	return FLinearColor(0.f, 1.f, 0.f, 1.f);
}

FText UBodyStatusViewModel::GetHealthText(const FBodyPartView& view)
{
	return FText::FromString(FString::Printf(TEXT("%d / %d"), FMath::RoundToInt(view.health), FMath::RoundToInt(view.maxHealth)));
}
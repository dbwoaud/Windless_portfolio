#include "UI/BodyPartRadialWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/Image.h"
#include "UI/QuickSlot/BodyPartSectorWidget.h"
#include "UI/ViewModel/BodyStatusViewModel.h"

void UBodyPartRadialWidget::InitializeRadial(const TArray<EBodyPart>& usableParts)
{
	selectableParts.Reset();
	for (const EBodyPart part : usableParts)
		selectableParts.Add(part);

	static const EBodyPart allParts[] =
	{
		EBodyPart::EBP_Head,    EBodyPart::EBP_Chest,
		EBodyPart::EBP_LeftArm, EBodyPart::EBP_RightArm,
		EBodyPart::EBP_LeftLeg, EBodyPart::EBP_RightLeg
	};

	for (const EBodyPart part : allParts)
	{
		if (UBodyPartSectorWidget* sector = GetSectorWidget(part))
		{
			sector->SetSelectable(selectableParts.Contains(part));
			sector->SetHighlighted(false);
		}
	}
}

void UBodyPartRadialWidget::BindBodyStatusViewModel(UBodyStatusViewModel* viewModel)
{
	if (bodyStatusViewModel)
		bodyStatusViewModel->onFieldChanged.Remove(bodyStatusChangedHandle);

	bodyStatusViewModel = viewModel;
	bodyStatusChangedHandle.Reset();
	if (!bodyStatusViewModel)
		return;

	bodyStatusChangedHandle = bodyStatusViewModel->onFieldChanged.AddUObject(this, &UBodyPartRadialWidget::HandleBodyStatusChanged);
	bodyStatusViewModel->BroadcastAll();
}

void UBodyPartRadialWidget::UpdateSelection(const FVector2D& selectionVector, EBodyPart hoveredPart)
{
	if (selectionIndicator)
	{
		if (UCanvasPanelSlot* canvasSlot = UWidgetLayoutLibrary::SlotAsCanvasSlot(selectionIndicator))
			canvasSlot->SetPosition(FVector2D(selectionVector.X, -selectionVector.Y));
	}

	if (hoveredPart == lastHoveredPart)
		return;

	if (UBodyPartSectorWidget* prev = GetSectorWidget(lastHoveredPart))
		prev->SetHighlighted(false);

	if (UBodyPartSectorWidget* next = GetSectorWidget(hoveredPart))
		next->SetHighlighted(true);

	lastHoveredPart = hoveredPart;
}

bool UBodyPartRadialWidget::IsPartSelectable(EBodyPart part) const
{
	return selectableParts.Contains(part);
}

void UBodyPartRadialWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetIsFocusable(false);
}

void UBodyPartRadialWidget::NativeDestruct()
{
	BindBodyStatusViewModel(nullptr);
	Super::NativeDestruct();
}

void UBodyPartRadialWidget::HandleBodyStatusChanged(uint8 field)
{
	if (!bodyStatusViewModel)
		return;

	const EBodyPart part = UBodyStatusViewModel::GetFieldPart(static_cast<EBodyStatusField>(field));
	UBodyPartSectorWidget* sector = GetSectorWidget(part);
	if (!sector)
		return;

	const FBodyPartView& view = bodyStatusViewModel->GetPart(part);
	sector->SetPartStatus(UBodyStatusViewModel::GetHealthPercent(view), UBodyStatusViewModel::GetHealthText(view), view.bInjured);
}

UBodyPartSectorWidget* UBodyPartRadialWidget::GetSectorWidget(EBodyPart part) const
{
	switch (part)
	{
		case EBodyPart::EBP_Head:     return headSector;
		case EBodyPart::EBP_Chest:    return chestSector;
		case EBodyPart::EBP_LeftArm:  return leftArmSector;
		case EBodyPart::EBP_RightArm: return rightArmSector;
		case EBodyPart::EBP_LeftLeg:  return leftLegSector;
		case EBodyPart::EBP_RightLeg: return rightLegSector;
		default:                      return nullptr;
	}
}

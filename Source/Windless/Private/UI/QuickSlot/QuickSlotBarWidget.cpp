#include "UI/QuickSlot/QuickSlotBarWidget.h"
#include "Engine/Texture2D.h"
#include "UI/QuickSlot/QuickSlotWidget.h"
#include "UI/ViewModel/QuickSlotViewModel.h"

void UQuickSlotBarWidget::BindQuickSlotViewModel(UQuickSlotViewModel* viewModel)
{
	UWindlessViewModel::Rebind(quickSlotViewModel, viewModel, quickSlotChangedHandle, this, &UQuickSlotBarWidget::HandleQuickSlotFieldChanged);
}

void UQuickSlotBarWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (quickSlotViewModel)
		quickSlotViewModel->BroadcastAll();
}

void UQuickSlotBarWidget::HandleQuickSlotFieldChanged(uint8 field)
{
	if (!quickSlotViewModel)
		return;

	const EQuickSlot quickSlot = UQuickSlotViewModel::GetFieldSlot(field);
	UQuickSlotWidget* widget = GetSlotWidget(quickSlot);
	if (!widget)
		return;

	switch (UQuickSlotViewModel::GetFieldKind(field))
	{
	case EQuickSlotFieldKind::Content:
	{
		const FQuickSlotContent& content = quickSlotViewModel->GetContent(quickSlot);
		widget->SetSlotDisplay(content.icon, FText::GetEmpty(), content.count);
		break;
	}

	case EQuickSlotFieldKind::Cooldown:
		widget->SetCooldownRatio(quickSlotViewModel->GetCooldownRatio(quickSlot));
		break;

	case EQuickSlotFieldKind::Selected:
		widget->SetSelected(quickSlotViewModel->IsSelected(quickSlot));
		break;

	default:
		break;
	}
}

UQuickSlotWidget* UQuickSlotBarWidget::GetSlotWidget(EQuickSlot slot) const
{
	switch (slot)
	{
		case EQuickSlot::EQS_Recovery: return recoverySlot;
		case EQuickSlot::EQS_Consume1: return consumeSlot1;
		case EQuickSlot::EQS_Consume2: return consumeSlot2;
		case EQuickSlot::EQS_Consume3: return consumeSlot3;
		case EQuickSlot::EQS_Consume4: return consumeSlot4;
		default:                       return nullptr;
	}
}
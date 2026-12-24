#include "HUD/BossHealthBarWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "UI/ViewModel/BossStatusViewModel.h"

void UBossHealthBarWidget::BindBossStatusViewModel(UBossStatusViewModel* viewModel)
{
	UWindlessViewModel::Rebind(bossStatusViewModel, viewModel, bossStatusChangedHandle, this, &UBossHealthBarWidget::HandleBossStatusChanged);
}

void UBossHealthBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (bossStatusViewModel)
		bossStatusViewModel->BroadcastAll();
	else
		SetVisibility(ESlateVisibility::Collapsed);
}

void UBossHealthBarWidget::HandleBossStatusChanged(uint8 field)
{
	if (!bossStatusViewModel)
		return;

	switch (static_cast<EBossStatusField>(field))
	{
	case EBossStatusField::Name:
		if (bossNameText)
			bossNameText->SetText(bossStatusViewModel->GetBossName());
		break;

	case EBossStatusField::Health:
		if (bossHealthBar)
			bossHealthBar->SetPercent(bossStatusViewModel->GetHealthPercent());
		break;

	case EBossStatusField::Visible:
		SetVisibility(bossStatusViewModel->IsVisible() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		break;

	default:
		break;
	}
}

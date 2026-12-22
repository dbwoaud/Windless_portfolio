#include "HUD/WindlessOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "HUD/BossHealthBarWidget.h"
#include "UI/QuickSlot/QuickSlotBarWidget.h"
#include "UI/ViewModel/PlayerStatusViewModel.h"
#include "UI/ViewModel/BodyStatusViewModel.h"

void UWindlessOverlay::BindStatusViewModel(UPlayerStatusViewModel* viewModel)
{
	if (statusViewModel)
		statusViewModel->onFieldChanged.Remove(statusChangedHandle);

	statusViewModel = viewModel;
	statusChangedHandle.Reset();
	if (!statusViewModel)
		return;

	statusChangedHandle = statusViewModel->onFieldChanged.AddUObject(this, &UWindlessOverlay::HandleStatusChanged);
	statusViewModel->BroadcastAll();
}

void UWindlessOverlay::BindBodyStatusViewModel(UBodyStatusViewModel* viewModel)
{
	if (bodyStatusViewModel)
		bodyStatusViewModel->onFieldChanged.Remove(bodyStatusChangedHandle);

	bodyStatusViewModel = viewModel;
	bodyStatusChangedHandle.Reset();
	if (!bodyStatusViewModel)
		return;

	bodyStatusChangedHandle = bodyStatusViewModel->onFieldChanged.AddUObject(this, &UWindlessOverlay::HandleBodyStatusChanged);
	bodyStatusViewModel->BroadcastAll();
}

void UWindlessOverlay::ShowBossHealthBar(const FText& bossName, float percent)
{
	if (bossHealthBarWidget)
		bossHealthBarWidget->ShowBar(bossName, percent);
}

void UWindlessOverlay::HideBossHealthBar()
{
	if (bossHealthBarWidget)
		bossHealthBarWidget->HideBar();
}

void UWindlessOverlay::SetBossHealthPercent(float percent)
{
	if (bossHealthBarWidget)
		bossHealthBarWidget->SetHealthPercent(percent);
}

void UWindlessOverlay::UpdateQuickSlot(EQuickSlot quickSlot, UTexture2D* icon, int32 count)
{
	if (quickSlotBar)
		quickSlotBar->SetSlotDisplay(quickSlot, icon, FText::GetEmpty(), count);
}

void UWindlessOverlay::SetQuickSlotCooldown(EQuickSlot quickSlot, float ratio)
{
	if (quickSlotBar)
		quickSlotBar->SetSlotCooldown(quickSlot, ratio);
}

void UWindlessOverlay::SetSelectedQuickSlot(EQuickSlot quickSlot)
{
	if (quickSlotBar)
		quickSlotBar->SetSelectedSlot(quickSlot);
}

void UWindlessOverlay::ClearQuickSlots()
{
	if (quickSlotBar)
		quickSlotBar->ClearAllSlots();
}

void UWindlessOverlay::HandleStatusChanged(uint8 field)
{
	if (!statusViewModel)
		return;

	switch (static_cast<EPlayerStatusField>(field))
	{
	case EPlayerStatusField::Health:
		if (healthProgressBar)
			healthProgressBar->SetPercent(statusViewModel->GetHealthPercent());
		break;

	case EPlayerStatusField::Stamina:
		if (staminaProgressBar)
			staminaProgressBar->SetPercent(statusViewModel->GetStaminaPercent());
		break;

	case EPlayerStatusField::StaminaLock:
		if (staminaLockBar)
			staminaLockBar->SetPercent(statusViewModel->GetStaminaLockRatio());
		break;

	case EPlayerStatusField::Chaos:
		if (chaosProgressBar)
			chaosProgressBar->SetPercent(statusViewModel->GetChaosPercent());
		break;

	case EPlayerStatusField::ChaosState:
		if (chaosProgressBar)
			chaosProgressBar->SetFillColorAndOpacity(statusViewModel->GetChaosColor());
		break;

	case EPlayerStatusField::MoltStones:
		if (moltStoneCountText)
			moltStoneCountText->SetText(statusViewModel->GetMoltStonesText());
		break;

	default:
		break;
	}
}

void UWindlessOverlay::HandleBodyStatusChanged(uint8 field)
{
	if (!bodyStatusViewModel)
		return;

	// 가시성 변경
	const EBodyStatusField bodyField = static_cast<EBodyStatusField>(field);
	if (bodyField == EBodyStatusField::PanelVisible)
	{
		if (bodyStatusPanel)
			bodyStatusPanel->SetVisibility(bodyStatusViewModel->IsPanelVisible() ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
		return;
	}

	// 값, 색상, 불투명도 변경
	const EBodyPart part = UBodyStatusViewModel::GetFieldPart(bodyField);
	UProgressBar* bar = GetPartBar(part);
	if (!bar)
		return;

	const FBodyPartView& view = bodyStatusViewModel->GetPart(part);
	bar->SetPercent(UBodyStatusViewModel::GetHealthPercent(view));
	bar->SetFillColorAndOpacity(UBodyStatusViewModel::GetHealthBarColor(view));
}

UProgressBar* UWindlessOverlay::GetPartBar(EBodyPart part) const
{
	switch (part)
	{
	case EBodyPart::EBP_Head:     return headBar;
	case EBodyPart::EBP_Chest:    return chestBar;
	case EBodyPart::EBP_LeftArm:  return leftArmBar;
	case EBodyPart::EBP_RightArm: return rightArmBar;
	case EBodyPart::EBP_LeftLeg:  return leftLegBar;
	case EBodyPart::EBP_RightLeg: return rightLegBar;
	default:                      return nullptr;
	}
}
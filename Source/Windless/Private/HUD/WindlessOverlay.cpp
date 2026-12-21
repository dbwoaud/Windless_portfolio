#include "HUD/WindlessOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "HUD/BossHealthBarWidget.h"
#include "UI/QuickSlot/QuickSlotBarWidget.h"
#include "UI/ViewModel/PlayerStatusViewModel.h"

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

void UWindlessOverlay::UpdateBodyPart(EBodyPart part, float percent, bool bInjured, bool bDisabled)
{
	UProgressBar* bar = nullptr;
	switch (part)
	{
		case EBodyPart::EBP_Head:
			bar = headBar;
			break;
		case EBodyPart::EBP_Chest:
			bar = chestBar;
			break;
		case EBodyPart::EBP_LeftArm:
			bar = leftArmBar;
			break;
		case EBodyPart::EBP_RightArm:
			bar = rightArmBar;
			break;
		case EBodyPart::EBP_LeftLeg:
			bar = leftLegBar;
			break;
		case EBodyPart::EBP_RightLeg:
			bar = rightLegBar;
			break;
		default: 
			return;
	}

	if (!bar)
		return;

	bar->SetPercent(percent);
	SetHealthBarColor(bDisabled, bInjured, bar);
}

void UWindlessOverlay::ToggleBodyStatus()
{
	SetBodyStatusVisible(!IsBodyStatusVisible());
}

void UWindlessOverlay::SetBodyStatusVisible(bool bVisible)
{
	if (bodyStatusPanel)
		bodyStatusPanel->SetVisibility(bVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

bool UWindlessOverlay::IsBodyStatusVisible() const
{
	return bodyStatusPanel && bodyStatusPanel->GetVisibility() != ESlateVisibility::Collapsed;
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

void UWindlessOverlay::SetHealthBarColor(bool bDisabled, bool bInjured, UProgressBar* bar)
{
	FLinearColor color;
	if (bDisabled)
		color = FLinearColor(0.25f, 0.f, 0.f, 1.f); // 파괴: 빨강
	else if (bInjured)
		color = FLinearColor(1.f, 0.85f, 0.1f, 1.f); // 부상: 노랑
	else
		color = FLinearColor(0.f, 1.f, 0.f, 1.f); // 정상: 초록

	bar->SetFillColorAndOpacity(color);
}
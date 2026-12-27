#include "UI/ViewModel/PlayerStatusViewModel.h"

void UPlayerStatusViewModel::SetHealthPercent(float percent)
{
	SetField(healthPercent, percent, EPlayerStatusField::Health);
}

void UPlayerStatusViewModel::SetStamina(const FStatusGauge& gauge)
{
	SetField(stamina, gauge, EPlayerStatusField::Stamina);
}

void UPlayerStatusViewModel::SetStaminaLockRatio(float ratio)
{
	SetField(staminaLockRatio, ratio, EPlayerStatusField::StaminaLock);
}

void UPlayerStatusViewModel::SetChaos(const FStatusGauge& gauge)
{
	SetField(chaos, gauge, EPlayerStatusField::Chaos);
}

void UPlayerStatusViewModel::SetChaosState(EChaosState state)
{
	SetField(chaosState, state, EPlayerStatusField::ChaosState);
}

void UPlayerStatusViewModel::SetMoltStones(int32 count)
{
	SetField(moltStones, count, EPlayerStatusField::MoltStones);
}

void UPlayerStatusViewModel::SetHudVisible(bool bVisible)
{
	SetField(bHudVisible, bVisible, EPlayerStatusField::HudVisible);
}

FText UPlayerStatusViewModel::GetHealthText() const
{
	return FText::FromString(FString::Printf(TEXT("%.0f%%"), healthPercent * 100.f));
}

FLinearColor UPlayerStatusViewModel::GetChaosColor() const
{
	switch (chaosState)
	{
	case EChaosState::ECS_Collapse1:
		return FLinearColor(0.9f, 0.5f, 0.1f, 1.f);
	case EChaosState::ECS_Collapse2:
		return FLinearColor(0.9f, 0.2f, 0.1f, 1.f);
	case EChaosState::ECS_Collapse3:
		return FLinearColor(0.7f, 0.0f, 0.0f, 1.f);
	case EChaosState::ECS_Awakening1:
		return FLinearColor(0.2f, 0.6f, 0.9f, 1.f);
	case EChaosState::ECS_Awakening2:
		return FLinearColor(0.1f, 0.4f, 0.9f, 1.f);
	case EChaosState::ECS_Awakening3:
		return FLinearColor(0.2f, 0.1f, 0.8f, 1.f);
	default:
		return FLinearColor(0.6f, 0.6f, 0.6f, 1.f);
	}
}

FText UPlayerStatusViewModel::GetMoltStonesText() const
{
	return FText::FromString(FString::Printf(TEXT("%d"), moltStones));
}

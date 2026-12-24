#include "UI/ViewModel/BossStatusViewModel.h"

void UBossStatusViewModel::SetBossName(const FText& name)
{
	if (bossName.EqualTo(name))
		return;

	bossName = name;
	onFieldChanged.Broadcast(static_cast<uint8>(EBossStatusField::Name));
}

void UBossStatusViewModel::SetHealthPercent(float percent)
{
	SetField(healthPercent, FMath::Clamp(percent, 0.f, 1.f), EBossStatusField::Health);
}

void UBossStatusViewModel::SetVisible(bool bInVisible)
{
	SetField(bVisible, bInVisible, EBossStatusField::Visible);
}
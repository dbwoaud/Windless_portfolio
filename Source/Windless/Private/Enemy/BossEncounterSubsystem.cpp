#include "Enemy/BossEncounterSubsystem.h"
#include "Enemy/Boss.h"

bool UBossEncounterSubsystem::BeginEncounter(ABoss* boss)
{
	if (!boss || activeBoss == boss)
		return false;

	activeBoss = boss;
	onEncounterUpdated.Broadcast();
	return true;
}

void UBossEncounterSubsystem::EndEncounter(ABoss* boss)
{
	if (!boss || activeBoss != boss)
		return;

	activeBoss = nullptr;
	onEncounterUpdated.Broadcast();
}

void UBossEncounterSubsystem::NotifyHealthChanged(ABoss* boss)
{
	if (boss && activeBoss == boss)
		onEncounterUpdated.Broadcast();
}
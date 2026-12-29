#include "Enemy/AI/EnemyAttackRules.h"
#include "Enemy/AI/EnemyAttackRow.h"

EEnemyAttackMode EnemyAttackRules::ResolveAttackMode(bool bHasDataAttacks, bool bSelectorReady)
{
	if (!bHasDataAttacks)
		return EEnemyAttackMode::MontageCombo;

	return bSelectorReady ? EEnemyAttackMode::CardSelection : EEnemyAttackMode::DataAttack;
}

float EnemyAttackRules::ComputeEngageRange(bool bUsesDataAttacks, float maxAttackRange, float preferredRange, float fallbackRadius)
{
	if (!bUsesDataAttacks || maxAttackRange <= 0.f)
		return fallbackRadius;

	const float engageRange = (preferredRange > 0.f) ? FMath::Min(preferredRange, maxAttackRange) : maxAttackRange;
	return engageRange * 100.f;
}

int32 EnemyAttackRules::ResolveComboHits(bool bUsesDataAttacks, int32 minHits, int32 maxHits, float roll)
{
	if (bUsesDataAttacks)
		return 1;

	const int32 lowHits = FMath::Min(minHits, maxHits);
	const int32 choices = maxHits - lowHits + 1;
	const int32 offset = FMath::FloorToInt(FMath::Clamp(roll, 0.f, 1.f) * choices);
	return lowHits + FMath::Min(offset, choices - 1);
}

float EnemyAttackRules::ResolveRestTime(bool bUsesDataAttacks, bool bHasArchetype, float archetypeInterval, float defaultCooldown)
{
	return (bUsesDataAttacks && bHasArchetype) ? archetypeInterval : defaultCooldown;
}

TArray<FSoftObjectPath> EnemyAttackRules::CollectAssetPaths(const TArray<const FEnemyAttackRow*>& attacks)
{
	TArray<FSoftObjectPath> paths;
	for (const FEnemyAttackRow* attack : attacks)
	{
		if (!attack)
			continue;

		if (!attack->montage.IsNull())
			paths.AddUnique(attack->montage.ToSoftObjectPath());

		if (!attack->windupSound.IsNull())
			paths.AddUnique(attack->windupSound.ToSoftObjectPath());
	}
	return paths;
}

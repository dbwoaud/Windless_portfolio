#include "Enemy/AI/EnemyStateRules.h"

bool EnemyStateRules::IsCombatState(EEnemyState state, bool bHesitating)
{
	switch (state)
	{
	case EEnemyState::EES_Chasing:
	case EEnemyState::EES_Attacking:
	case EEnemyState::EES_Engaged:
	case EEnemyState::EES_Staggered:
		return true;

	case EEnemyState::EES_Searching:
		return bHesitating;

	default:
		return false;
	}
}

bool EnemyStateRules::ShouldAlwaysRefreshPose(EEnemyState state)
{
	switch (state)
	{
	case EEnemyState::EES_NoState:
	case EEnemyState::EES_Idle:
	case EEnemyState::EES_Patrolling:
	case EEnemyState::EES_Returning:
	case EEnemyState::EES_Dead:
		return false; // 비전투(몽타주 갱신)

	default:
		return true;  // 전투(뼈와 몽타주 갱신)
	}
}

bool EnemyStateRules::ShouldGiveUpChase(float distanceToTarget, float distanceFromHome, float giveUpDistance, float leashDistance, bool bForcedChase)
{
	if (bForcedChase)
		return false;

	return distanceToTarget > giveUpDistance || distanceFromHome > leashDistance;
}

bool EnemyStateRules::CanReengageWhileReturning(float distanceFromHome, float targetDistanceFromHome, float leashDistance)
{
	return distanceFromHome <= leashDistance && targetDistanceFromHome <= leashDistance;
}

int32 EnemyStateRules::NextPatrolIndex(int32 currentIndex, int32 pointCount)
{
	if (pointCount <= 0)
		return INDEX_NONE;

	return (FMath::Max(currentIndex, -1) + 1) % pointCount;
}

bool EnemyStateRules::ShouldHesitateOnEncounter(float roll, float immediateChance)
{
	return roll > immediateChance;
}
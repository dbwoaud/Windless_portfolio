#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterTypes.h"

/* 적 상태 판정 규칙 */
namespace EnemyStateRules
{
	WINDLESS_API bool IsCombatState(EEnemyState state, bool bHesitating); // 전투 상태인지 확인하는 함수
	WINDLESS_API bool ShouldAlwaysRefreshPose(EEnemyState state); // 화면 밖에서도 뼈를 갱신해야 하는 상태인지 확인하는 함수
	WINDLESS_API bool ShouldGiveUpChase(float distanceToTarget, float distanceFromHome,
		float giveUpDistance, float leashDistance, bool bForcedChase); // 추적을 포기해야 하는지 확인하는 함수
	WINDLESS_API bool CanReengageWhileReturning(float distanceFromHome, float targetDistanceFromHome, float leashDistance); // 복귀 중 다시 추적할 수 있는지 확인하는 함수
	WINDLESS_API int32 NextPatrolIndex(int32 currentIndex, int32 pointCount); // 다음 순찰 지점 인덱스를 반환하는 함수
	WINDLESS_API bool ShouldHesitateOnEncounter(float roll, float immediateChance); // 조우 시 관망할지 확인하는 함수
}
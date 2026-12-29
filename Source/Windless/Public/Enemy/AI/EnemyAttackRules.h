#pragma once

#include "CoreMinimal.h"

struct FEnemyAttackRow;

/* 적 공격 방식 */
enum class EEnemyAttackMode : uint8
{
	MontageCombo,  // 공격 데이터 없음(몽타주 콤보)
	DataAttack,    // 공격 데이터 있음, 카드 선택기 없음(데이터 공격 무작위)
	CardSelection  // 공격 데이터 있음, 카드 선택기 있음(카드 선택)
};

/* 적 공격 수치 규칙 */
namespace EnemyAttackRules
{
	WINDLESS_API EEnemyAttackMode ResolveAttackMode(bool bHasDataAttacks, bool bSelectorReady); // 공격 방식을 결정하는 함수
	WINDLESS_API float ComputeEngageRange(bool bUsesDataAttacks, float maxAttackRange, float preferredRange, float fallbackRadius); // 교전 사거리를 계산하는 함수
	WINDLESS_API int32 ResolveComboHits(bool bUsesDataAttacks, int32 minHits, int32 maxHits, float roll); // 공격의 콤보를 정하는 함수
	WINDLESS_API float ResolveRestTime(bool bUsesDataAttacks, bool bHasArchetype, float archetypeInterval, float defaultCooldown); // 공격 후 쉬는 시간을 정하는 함수
	WINDLESS_API TArray<FSoftObjectPath> CollectAssetPaths(const TArray<const FEnemyAttackRow*>& attacks); // 공격에 쓰이는 에셋 경로를 모으는 함수
}
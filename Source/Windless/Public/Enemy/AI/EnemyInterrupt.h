#pragma once

#include "CoreMinimal.h"
#include "Characters/CombatTypes.h"
#include "Enemy/AI/EnemyAITypes.h"

/* 경직 중 끼어들기 반응 */
enum class EInterruptHitAction : uint8
{
	EIHA_None, // 변화 없음
	EIHA_Begin, // 경직 시작
	EIHA_Restart, // 약한 경직 중 약한 결정
	EIHA_Promote, // 약한 경직 중 강한 결정
	EIHA_Relaunch, // 강한 경직 중 강한 결정
	EIHA_HpOnly // 강한 경직 중 약한 결정
};

/* 끼어들기 계산 */
namespace EnemyInterrupt
{
	EEnemyInterrupt ToInterrupt(EStaggerResult result); // 경직 결정 결과를 끼어들기 종류로 바꾸는 함수
	EInterruptHitAction ResolveRehit(EEnemyInterrupt current, EStaggerResult result); // 현재 끼어들기 중 다시 맞았을 때 할 일을 반환하는 함수
	const TCHAR* GetInterruptName(EEnemyInterrupt interrupt); // 끼어들기 이름을 반환하는 함수
	const TCHAR* GetHitActionName(EInterruptHitAction action); // 재피격 처리 이름을 반환하는 함수
}
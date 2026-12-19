#pragma once

#include "CoreMinimal.h"
#include "Enemy/AI/EnemyAITypes.h"
#include "Enemy/AI/EnemyCardModRows.h"

/* 카드 전투 진행 상태 */
struct FEnemyCardRuntime
{
	EEnemyCard card = EEnemyCard::EC_Rest; // 실행 중인 카드
	bool bRunning = false; // 공격이 아닌 카드 실행 여부
	bool bGlaring = false; // 노려보기 여부
	float glareRecheckTimer = 0.f; // 노려보기 중 경로 재확인 타이머
	int32 pendingAttackIndex = INDEX_NONE; // 선택기가 고른 공격 인덱스
	int32 seenSignalSerial = 0; // 마지막으로 확인한 플레이어 신호 번호
	TMap<uint8, float> signalReselectTime; // 신호별 마지막 즉시 다시 고르기 시각
};

/* 공격 1회의 결과 기록 */
struct FEnemyAttackOutcome
{
	bool bTouched = false; // 무기가 무언가에 닿았는지 여부
	bool bLanded = false; // 대미지를 입혔는지 여부
	bool bHeavy = false; // 강공격 여부

	void Begin(bool bHeavyAttack) // 새 공격 시작 시 기록을 초기화하는 함수
	{
		bTouched = false;
		bLanded = false;
		bHeavy = bHeavyAttack;
	}

	bool TryGetLastAct(EEnemyLastAct& outLastAct) const // 공격 결과를 행동 선택기의 직전 행동으로 바꾸는 함수
	{
		if (bLanded)
		{
			outLastAct = bHeavy ? EEnemyLastAct::ELA_HeavyHit : EEnemyLastAct::ELA_LightHit;
			return true;
		}

		if (!bTouched)
		{
			outLastAct = EEnemyLastAct::ELA_Whiff;
			return true;
		}

		return false;
	}
};
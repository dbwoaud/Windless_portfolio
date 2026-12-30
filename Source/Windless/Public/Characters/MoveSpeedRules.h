#pragma once

#include "CoreMinimal.h"
#include "Characters/CharacterTypes.h"

/* 현재 이동 속도 상태 */
struct FMoveSpeedState
{
	EActionState actionState = EActionState::EAS_Unoccupied; // 현재 행동 상태
	bool bMounted = false; // 탑승 여부
	bool bCrawling = false; // 양다리 골절 여부
	bool bSprinting = false; // 달리기 여부
	float castSpeedRate = 1.f; // 아이템 사용 중 이동 속도 배율
};

/* 상태별 이동 속도 설정 */
struct FMoveSpeedSettings
{
	float walk = 0.f; // 걷기 속도
	float sprint = 0.f; // 달리기 속도
	float guard = 0.f; // 가드 속도
	float aim = 0.f; // 활 조준 속도
	float crawl = 0.f; // 기어가기 속도
	float mount = 0.f; // 탑승 속도
};

namespace MoveSpeedRules
{
	WINDLESS_API float ResolveMaxSpeed(const FMoveSpeedState& state, const FMoveSpeedSettings& settings); // 현재 상태에 맞는 최대 이동 속도를 계산하는 함수
}
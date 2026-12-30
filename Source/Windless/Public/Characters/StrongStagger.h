#pragma once

#include "CoreMinimal.h"

class ABaseCharacter;

/* 강한 경직 구간 */
enum class EStrongStaggerPhase : uint8
{
	ESSP_Launch, // 날아감
	ESSP_Down, // 다운
	ESSP_GetUp, // 기상
	ESSP_Done // 끝
};

/* 강한 경직 구간 시간 */
struct FStrongStaggerTimes
{
	float launch = 0.5f; // 날아감 시간
	float down = 1.0f;   // 다운 시간
	float getUp = 0.8f;  // 기상 시간

	float GetTotal() const { return launch + down + getUp; } // 전체 강한 경직 구간 시간을 반환하는 함수
	float GetPhaseTime(EStrongStaggerPhase phase) const // 단계별 강한 경직 구간 시간을 반환하는 함수
	{
		switch (phase)
		{
		case EStrongStaggerPhase::ESSP_Launch: return launch;
		case EStrongStaggerPhase::ESSP_Down:   return down;
		case EStrongStaggerPhase::ESSP_GetUp:  return getUp;
		default:                               return 0.f;
		}
	}
};

/* 강한 경직 계산 */
namespace StrongStagger
{
	WINDLESS_API EStrongStaggerPhase GetPhase(const FStrongStaggerTimes& times, float elapsed); // 현재 강한 경직 단계를 반환하는 함수
	WINDLESS_API FVector ComputeLaunchDirection(const FVector& ownerLocation, const FVector& fromLocation, const FVector& ownerForward); // 날아감 방향을 계산하는 함수
	WINDLESS_API FVector ComputeLaunchVelocity(const FVector& direction, float distance, float time, float gravityZ); // 날아감 속도를 반환하는 함수
	WINDLESS_API FName GetSectionName(EStrongStaggerPhase phase); // 강한 경직 몽타주 섹션 이름을 반환하는 함수
	WINDLESS_API const TCHAR* GetPhaseName(EStrongStaggerPhase phase); // 강한 경직 구간 이름을 반환하는 함수
}

class FStrongStaggerMotion
{
public:
	/* 강한 경직 수행 */
	void Start(ABaseCharacter* character, const FVector& fromLocation); // 강한 경직을 시작하는 함수
	bool Advance(ABaseCharacter* character, float elapsed); // 강한 경직 구간을 진행하는 함수
	void Stop(const ABaseCharacter* character, float blendOut); // 강한 경직을 중지하는 함수


	/* 초기화 */
	void Reset() { phase = EStrongStaggerPhase::ESSP_Done; } // 강한 경직을 초기화하는 함수


	/* 조회 */
	bool IsActive() const { return phase != EStrongStaggerPhase::ESSP_Done; }


	/* 변수 Getter 함수 */
	EStrongStaggerPhase GetPhase() const { return phase; }
	const FStrongStaggerTimes& GetTimes() const { return times; }

private:
	/* 캐시 변수 */
	FStrongStaggerTimes times; // 구간 시간
	EStrongStaggerPhase phase = EStrongStaggerPhase::ESSP_Done; // 현재 구간
	bool bWarnedSection = false; // 섹션 경고 출력 여부
	bool bWarnedPlayRate = false; // 재생 속도 경고 출력 여부


	/* 강한 경직 수행 */
	void Launch(ABaseCharacter* character, const FVector& fromLocation, float distance) const; // 공격 반대 방향으로 캐릭터를 날리는 함수
	void EnterPhase(ABaseCharacter* character, EStrongStaggerPhase newPhase); // 구간에 들어갈 때 실행되는 함수
};

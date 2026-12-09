#pragma once

#include "CoreMinimal.h"
#include "Characters/CombatTypes.h"

/* 피격 단계의 판정 */
enum class EDamageStepResult : uint8
{
	Continue, // 다음 단계 진행
	Reject // 피격 무효
};

/* 피격 대미지 정보 */
struct FDamageContext
{
	explicit FDamageContext(const FCombatHitInfo& inHit)
		: hit(inHit), damage(FMath::Max(0.f, inHit.damage)) {
	}

	AActor* GetAttacker() const { return hit.attacker ? hit.attacker : hit.causer; } // 공격자를 반환하는 함수

	FCombatHitInfo hit; // 원본 피격 정보
	float damage = 0.f; // 대미지 양
	FName rejectedBy = NAME_None; // 피격 무효 원인
};

class WINDLESS_API FDamagePipeline
{
public:
	using FStep = TFunction<EDamageStepResult(FDamageContext&)>;


	/* 추가/삭제 */
	FDamagePipeline& Add(FName stepName, FStep step); // 피격 단계를 추가하는 함수
	void Reset() { steps.Reset(); } // 모든 피격 단계를 제거하는 함수


	/* 실행 */
	bool Run(FDamageContext& context) const; // 피격 단계를 실행하는 함수

	
	/* 조회 */
	int32 Num() const { return steps.Num(); } // 피격 단계 개수를 반환하는 함수

private:
	/* 피격 단계 */
	struct FNamedStep
	{
		FName name;
		FStep step;
	};

	TArray<FNamedStep> steps; // 피격 단계 목록
};
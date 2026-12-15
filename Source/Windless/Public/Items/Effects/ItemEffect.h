#pragma once

#include "CoreMinimal.h"
#include "Items/ItemTypes.h"

class AActor;
class UAttributeComponent;
class UBodyPartComponent;

struct FPartStatus
{
	bool bDisabled = false; // 부위 파괴 여부
	bool bHasItemInjury = false; // 아이템 부상 치료 여부
	float health = 0.f; // 현재 체력
	float maxHealth = 0.f; // 최대 체력
};

struct FItemEffectContext
{
	const FItemData& data; // 사용한 아이템 데이터
	EBodyPart targetPart = EBodyPart::EBP_None; // 아이템 지정 부위
	int64 instanceUID = 0; // 사용한 인스턴스 UID
	AActor* owner = nullptr; // 아이템을 사용한 액터
	UAttributeComponent* attributes = nullptr; // 사용자 속성 컴포넌트
	UBodyPartComponent* bodyParts = nullptr; // 사용자 부위 컴포넌트
};

class WINDLESS_API FItemEffect
{
public:
	virtual ~FItemEffect() = default;

	virtual bool Apply(const FItemEffectContext& context) = 0; // 아이템 효과를 적용하는 함수


	/* 부위 대상 판정 */
	virtual bool TargetsBodyPart() const { return false; } // 부위를 지정해서 쓰는 효과인지 확인하는 함수
	virtual bool CanApplyToPart(const FPartStatus& status) const { return false; } // 해당 상태의 부위에 쓸 수 있는지 확인하는 함수
	virtual bool PrefersMostDamagedPart() const { return false; } // 부위 미지정 시 가장 다친 부위를 고르는지 확인하는 함수
};